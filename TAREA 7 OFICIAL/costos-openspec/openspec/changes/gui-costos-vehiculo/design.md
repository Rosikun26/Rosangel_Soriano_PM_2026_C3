# Design

## Context

Ver `proposal.md` para el porqué y la spec `interfaz-grafica` para el comportamiento. Estado actual verificado en el código: `main.c` tiene 11 líneas (carga ambos módulos y llama a `menu_ejecutar()`); `vehiculo`, `combustible` y `calculo` exponen CRUD/cálculo con códigos de error y sin E/S ni archivos fuera de sus propios `.dat`; la lógica de presentación (parseo de entrada, mensajes, validaciones cruzadas) vive hoy en `menu.c` y es lo único que se reemplaza. No hay repositorio git: borrar un archivo es irreversible, lo que ordena el plan de migración. El compilador disponible en esta máquina es `zig cc` vía `python -m ziglang cc` (el mismo usado para la versión de consola); Visual Studio está instalado sin cargas de trabajo C++ y no hay gcc en el PATH.

## Goals / Non-Goals

**Goals:**

- Que el cambio de presentación sea demostrablemente quirúrgico: `vehiculo.c`, `combustible.c` y `calculo.c` no se modifican, y el harness de dominio de 31 comprobaciones del cambio anterior sigue pasando 31/31 contra ellos.
- Que la GUI cubra exactamente las operaciones actuales (crear/editar/borrar/listar vehículos y combustibles, calcular viaje con desglose) con las mismas validaciones y mensajes equivalentes, sin acceso directo a archivos.
- Que el `.exe` resultante se compile y quede en la raíz del proyecto, sin consola visible y leyendo los `.dat` existentes junto al ejecutable.

**Non-Goals:**

- Redimensionado de ventana, manifest DPI, temas, iconos o archivo de recursos `.rc`.
- Conservar la interfaz de consola como modo alternativo (se reemplaza, no convive).
- Tocar formatos `.dat`, estructuras de dominio, límites (100/20) ni fórmulas.

## Decisions

### 1. `WinMain` + subsistema Windows (`-mwindows`), solo `main.c` cambia

`main.c` pasa a `WinMain(HINSTANCE, HINSTANCE, LPSTR, int)`: fija el directorio de trabajo (decisión 2), carga combustible y vehículo igual que hoy, y llama a `gui_ejecutar(hInstance, nCmdShow)`, que registra la clase, crea la ventana y corre el bucle de mensajes devolviendo el código de salida. La compilación usa `-mwindows`, que selecciona la entrada `WinMain` y el subsistema gráfico (sin consola negra), enlazando `user32`, `gdi32` y `comctl32`.

Alternativa descartada: mantener `int main()` y abrir la ventana desde el bucle de consola. Funciona, pero deja una consola visible o exige trucos de enlazador para cambiar el subsistema conservando la entrada `main`.

### 2. Directorio de trabajo = carpeta del ejecutable, antes de cargar los `.dat`

En `WinMain`, antes de `combustible_cargar()`/`vehiculo_cargar()`, se obtiene la ruta del módulo con `GetModuleFileNameA`, se recorta el nombre del ejecutable y se hace `SetCurrentDirectoryA` a su carpeta. Así los `.dat` relativos de cada módulo se resuelven junto al `.exe` aunque el programa se lance desde un acceso directo con otro directorio de trabajo.

Alternativa descartada: dejar el comportamiento actual (directorio de trabajo del proceso). Al ejecutarse con doble clic en la carpeta funciona, pero desde Inicio/acceso directo puede abrirse "vacío" apuntando a otro lado.

### 3. ANSI, sin Unicode

No se define `UNICODE` ni `_UNICODE`: se usan las variantes `A` de WinAPI y buffers `char[]`, que coinciden directamente con las estructuras de dominio (`placa`, `marca`, `nombre`...) sin capa de conversión. Los rótulos pueden llevar tildes (CP1252 los cubre en controles de edición), pero el intercambio con el dominio es byte a byte como hoy.

Alternativa descartada: Unicode (`CreateWindowW`, `wchar_t`). Es lo moderno, pero obligaría a convertir `WideCharToMultiByte`/`MultiByteToWideChar` en cada campo leído y mostrado, con puntos de error nuevos y sin datos Unicode que lo justifiquen: los `.dat` guardan bytes ANSI.

### 4. Una ventana principal de tamaño fijo, tres secciones, cero recursos `.rc`

Una sola ventana (estilos sin `WS_THICKFRAME` ni `WS_MAXIMIZEBOX`: no redimensionable) con tres botones superiores —Vehículos, Combustibles, Calcular viaje— que muestran/ocultan el grupo de controles de su sección (`ShowWindow`). Todos los controles se crean por código con `CreateWindowExA` en `WM_CREATE` con coordenadas absolutas dentro de un área de cliente aproximada de 980×660; no hay archivo `.rc` ni compilador de recursos en la cadena. Cada control lleva un ID numérico (`IDC_*`) despachado en `WM_COMMAND`; las listas son `ListView` de `comctl32` (registrado con `InitCommonControlsEx`) y la fuente de los controles es la de la GUI por defecto (`DEFAULT_GUI_FONT`).

Alternativas descartadas: diálogos modales por operación (más procedimientos y estado, y con `.rc` sería lo natural) y ventana redimensionable con anclajes en `WM_SIZE` (código extra sin valor para el alcance). El diseño de pantalla es el de la propuesta: lista a la izquierda y formulario a la derecha en Vehículos; formulario simple en Combustibles; entradas arriba y lista de resultados con totales abajo en Calcular viaje.

### 5. Estado del formulario en `gui.c`: modo nuevo/edición y placa original

`gui.c` mantiene un estado mínimo por sección, equivalente al `placaActual` local que hoy usa `menu.c` al editar:

- **Vehículos:** `editandoVehiculo` (0 = alta nueva) y `placaOriginal[LARGO_PLACA]`. Al pulsar Nuevo se limpia el formulario y `editandoVehiculo = 0`. Al seleccionar una fila de la lista se copian vehículo y combo de combustible al formulario, se guarda su placa en `placaOriginal` y `editandoVehiculo = 1`. Guardar llama a `vehiculo_crear()` o a `vehiculo_editar(placaOriginal, ...)` según el modo — nunca a la placa escrita en el campo, que puede estar editándose. Borrar opera sobre `placaOriginal` tras confirmación. Tras guardar/borrar con éxito se refrescan lista y combo y se vuelve a modo nuevo.
- **Combustibles:** simétrico, con `codigoOriginal` (0 = alta nueva) en lugar de la placa; la unicidad y el código inmutable los sigue garantizando el módulo.
- **Combos con código:** el combo de combustible del formulario y el de vehículo del cálculo guardan el identificador con `CB_SETITEMDATA` (código de combustible; índice de vehículo), de modo que lo seleccionado se traduce sin buscar por texto.

Alternativa descartada: inferir el modo comparando la placa del campo contra la lista. Falla justo en el caso que importa: editar la placa de un vehículo existente.

### 6. Copias defensivas y refresco total tras cada mutación

`vehiculo_obtener()` y `combustible_obtener()` devuelven punteros al arreglo estático de cada módulo, y borrar desplaza ese arreglo. Por eso `gui.c` no retiene punteros entre operaciones: copia los valores a la lista/formulario al mostrarlos, copia el vehículo y el combustible a variables locales antes de `calculo_calcular()`, y tras cada crear/editar/borrar reconstruye por completo listas y combos desde `cantidad()`/`obtener(i)`. La GUI jamás abre los `.dat`: toda persistencia sigue pasando por los módulos, que guardan tras cada cambio como hoy.

### 7. Parseo y errores en la capa GUI, dominio como árbitro final

Se recrean en `gui.c` los ayudantes hoy privados de `menu.c` (que desaparece): lectura de texto de un control con `GetWindowTextA` limitada al campo destino, y análisis estricto de enteros/decimales con `strtol`/`strtod` verificando consumo completo y aceptando coma decimal. Campo vacío o no numérico en alta = mensaje de error y foco al control, sin llamar al dominio y sin cerrar nada. Lo demás se delega: los códigos `VEH_*`/`COMB_*`/`CALC_*` se mapean a mensajes `MessageBoxA` (error) o de confirmación (borrados, `MB_YESNO`), y las validaciones cruzadas que hoy hace el menú quedan en la GUI: combustible obligatorio y existente para guardar un vehículo, `vehiculo_usa_combustible()` antes de borrar un combustible, y resolución del combustible por código antes de calcular. En edición el formulario viene precargado, así que un campo vaciado por el usuario es error, no "conservar el valor" como en la consola. Los montos se formatean a 2 decimales con `sprintf` sobre `char[]`, igual que la presentación actual.

### 8. Compilación con `zig cc` y `.exe` en la raíz

Comando de construcción (equivalente al de la consola, más el subsistema y las bibliotecas Win32):

```
python -m ziglang cc -std=c11 -Wall -Wextra -pedantic -mwindows ^
  -o costos.exe main.c gui.c vehiculo.c combustible.c calculo.c ^
  -luser32 -lgdi32 -lcomctl32
```

`costos.exe` se sobrescribe en la raíz del proyecto (mismo nombre que la versión de consola: el producto final es el ejecutable gráfico). Sin `-mwindows` el enlazador esperaría `main` y aparecería la consola; con `-mwindows` espera `WinMain`. No se compila `menu.c` en ningún momento de este cambio.

Nota de implementación (verificado compilando): el `zig cc` de esta máquina **ignora** `-mwindows` (genera un PE de subsistema consola pese a advertir que el argumento va sin usar al compilar). El equivalente exacto con zig es enlazar con `-Wl,--subsystem,windows`, que produce un PE de subsistema `WINDOWS_GUI` (2) sin advertencias; el comando de arriba queda para gcc/MinGW, donde `-mwindows` sí aplica. La verificación de la tarea 5.3 debe comprobar el subsistema del PE resultante, no solo que el enlazador aceptó el flag.

## Risks / Trade-offs

- [Cancelar la consola pierde portabilidad] → El programa queda solo-Windows. Aceptado explícitamente: WinAPI es el requisito.
- [Borrado irreversible de `menu.c` sin git] → Si algo falla a mitad, la consola no se puede recuperar de un historial. Mitigación: la migración construye y verifica la GUI **antes** de borrar `menu.c`/`menu.h`, y el rollback previo al borrado es volver a llamar a `menu_ejecutar()` desde `main.c`.
- [`zig cc` no está en el PATH del usuario] → La línea de compilación depende del módulo pip `ziglang` instalado en esta máquina. Mitigación: el mismo comando funciona con cualquier MinGW/gcc de Windows (`gcc` en vez de `python -m ziglang cc`); se documenta en las tareas.
- [Política de ejecución de la organización (Device Guard/App Control)] → En esta máquina, un ejecutable de prueba sin firmar compilado en una carpeta temporal fue bloqueado una vez, mientras `costos.exe` compilado en la carpeta del proyecto sí ejecutó. Mitigación: compilar y probar el `.exe` en la raíz del proyecto; si la política lo bloquea al verificar, se reporta como bloqueo del entorno y no como fallo del programa.
- [DPI y escalado sin manifest] → Coordenadas absolutas pueden verse pequeñas en pantallas de alta resolución. Mitigación: fuera de alcance; tamaño fijo y holgado (980×660) lo hace tolerable.
- [Punteros a los arreglos de dominio invalidados por borrados] → Mitigado en la decisión 6 (copias y refresco total; ningún puntero retenido entre mensajes).
- [ANSI y tildes en rutas] → La carpeta del proyecto contiene espacios y caracteres no ASCII ("PROGRAMACIÓN"). `GetModuleFileNameA`/`SetCurrentDirectoryA` y los `.dat` relativos lo manejan igual que la consola actual, que ya operó desde esta carpeta; se verifica en la prueba de arranque.

## Migration Plan

1. Crear `gui.h`/`gui.c` y reescribir `main.c` (`WinMain` + directorio del ejecutable + carga + `gui_ejecutar()`), **sin borrar todavía** `menu.c`/`menu.h` (quedan fuera de la compilación).
2. Compilar con `-mwindows` (decisión 8) verificando cero advertencias con `-Wall -Wextra -pedantic`; corregir hasta lograrlo.
3. Verificar que `vehiculo.c`, `combustible.c` y `calculo.c` no cambiaron (sin diffs de contenido) y recompilar contra ellos el harness de dominio del cambio anterior: debe seguir 31/31.
4. Prueba de humo: ejecutar `costos.exe` en la raíz del proyecto, comprobar que abre la ventana sin consola, que las listas muestran los `.dat` existentes y que el flujo crear combustible → crear vehículo → calcular el ejemplo 20.95/3,142.50 funciona desde la ventana; cerrar el proceso.
5. Solo tras la prueba de humo: eliminar `menu.c` y `menu.h`, y recompilar una vez más para confirmar que la construcción no dependía de ellos. El `.exe` final queda en la raíz del proyecto.
6. Rollback: antes del paso 5, basta restaurar en `main.c` la llamada a `menu_ejecutar()` y recompilar sin `-mwindows`. Después del paso 5 no hay rollback: `menu.c` debe reescribirse.
