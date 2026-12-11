# Tasks

## 1. Entrada WinMain y ventana principal

- [x] 1.1 Registrar la huella (hashes) de `vehiculo.c/h`, `combustible.c/h` y `calculo.c/h` antes de tocar nada, para verificar al final que no cambian; verificar anotando los hashes de los 9 archivos en la salida de la sesion.
- [x] 1.2 Crear `gui.h` con `gui_ejecutar(HINSTANCE, int)` y el comando de compilacion en comentario, y reescribir `main.c` como `WinMain` que fija el directorio de trabajo a la carpeta del `.exe` (`GetModuleFileNameA` + `SetCurrentDirectoryA`) antes de `combustible_cargar()`/`vehiculo_cargar()` y delega en `gui_ejecutar()`; verificar que `main.c` ya no referencia a `menu.h` ni a `main(` de consola.
- [ ] 1.3 Implementar el marco de `gui.c`: registro de clase ANSI, `InitCommonControlsEx`, ventana unica de tamano fijo sin `WS_THICKFRAME` ni `WS_MAXIMIZEBOX` (~980x660) con bucle de mensajes, `WM_CREATE` con los tres botones de seccion y contenedores, y `WM_DESTROY` saliendo del bucle; verificar compilando con `-mwindows` sin advertencias y lanzando una copia en carpeta temporal: proceso vivo con ventana visible y ninguna ventana de consola asociada.

## 2. Ayudantes de captura y seccion de combustibles

- [ ] 2.1 Implementar en `gui.c` la captura desde controles: lectura de texto con `GetWindowTextA` y analisis estricto de enteros/decimales (consumo completo, coma decimal aceptada) mas el mapeo de codigos `COMB_*`/`VEH_*`/`CALC_*` a mensajes `MessageBoxA`; verificar con campos de texto no numerico en una prueba manual de la ventana en carpeta temporal: mensaje de error visible y ventana abierta.
- [ ] 2.2 Construir la seccion de combustibles: `ListView` con codigo, nombre y precio/gal, formulario nombre/precio y botones Nuevo/Guardar/Borrar con estado `codigoOriginal`; poblar y refrescar la lista desde el modulo (copias, sin retener punteros) y rellenar el formulario al seleccionar una fila; verificar que la lista refleja los `.dat` de la carpeta temporal de prueba y que seleccionar una fila carga sus datos.
- [ ] 2.3 Implementar Guardar de combustible (crear si `codigoOriginal` es 0, editar si no, con errores del dominio en mensaje y sin perder lo capturado) y Borrar (bloqueo con `vehiculo_usa_combustible()` antes de la confirmacion `MB_YESNO`); verificar en la ventana con datos de prueba: duplicado y precio cero muestran error conservando el campo, el borrado en uso se bloquea y el de un tipo sin uso elimina la fila.

## 3. Seccion de vehiculos

- [ ] 3.1 Construir la seccion de vehiculos: `ListView` (placa, marca, modelo, anio, combustible), formulario completo de 18 campos agrupados (generales con combo de combustible usando `CB_SETITEMDATA`, rendimiento y km anuales, costos fijos, costos variables) y botones Nuevo/Guardar/Borrar con estado `editandoVehiculo` y `placaOriginal`; verificar que seleccionar una fila rellena todos los campos y posiciona el combo en el combustible del vehiculo, y que Nuevo limpia el formulario.
- [ ] 3.2 Implementar Guardar de vehiculo: parseo estricto de los campos numericos, chequeo de combustible seleccionado existente, y llamada a `vehiculo_crear()` o `vehiculo_editar(placaOriginal, ...)` segun el modo, con refresco de lista, combo de combustibles y combo del calculo tras el exito; verificar en la ventana con datos de prueba: alta correcta, edicion cambiando la placa a una libre, y edicion hacia placa ocupada rechazada conservando el listado original.
- [ ] 3.3 Implementar Borrar de vehiculo sobre `placaOriginal` con confirmacion previa y vuelta a modo nuevo tras el exito; verificar que cancelar deja la fila intacta y que confirmar la elimina de la lista y de los `.dat` de la carpeta de prueba.

## 4. Seccion de calculo de viaje

- [ ] 4.1 Construir la seccion de calculo: combo de vehiculos por placa con el indice como dato del item, campos de km totales y porcentajes de ciudad/carreteras, boton Calcular, `ListView` de resultados (Rubro, $/km, Viaje) y etiquetas para costo por km y costo total; verificar que el combo sigue a los vehiculos registrados tras crear o borrar uno en la seccion de vehiculos.
- [ ] 4.2 Implementar el calculo: resolver copias locales de vehiculo y combustible, llamar a `calculo_calcular()`, mapear errores a mensajes y rellenar las 10 filas del desglose mas totales con 2 decimales, sin guardar el viaje; verificar en la ventana con datos de prueba el ejemplo de la spec (150 km al 60/40: 20.95 por km y 3,142.50 total), el rechazo de porcentajes que suman 90 y el aviso sin vehiculo seleccionado.

## 5. Verificacion integral y retiro de la consola

- [ ] 5.1 Recompilar el harness de dominio de 31 comprobaciones del cambio `costos-vehiculo` contra `vehiculo.c`, `combustible.c` y `calculo.c` sin modificarlos, ejecutarlo en carpeta temporal y verificar `fallos=0` (31/31) y que los hashes de la tarea 1.1 coinciden con los actuales.
- [ ] 5.2 Prueba de humo extremo a extremo con una copia del nuevo `costos.exe` en carpeta temporal con `.dat` de prueba: arranque, flujo combustible → vehiculo → calculo del ejemplo, reinicio del programa con persistencia, y cierre; verificar proceso y titulo de ventana durante la ejecucion y ausencia de ventana de consola en todo momento (si la politica de la organizacion bloquea el ejecutable sin firmar, reportarlo en vez de darlo por fallido).
- [ ] 5.3 Solo si 5.1 y 5.2 pasan: eliminar `menu.c` y `menu.h`, recompilar `costos.exe` en la raiz del proyecto con `-mwindows -Wall -Wextra -pedantic` sin advertencias y repetir una comprobacion de arranque no destructiva sobre el ejecutable final; verificar que `menu.c`/`menu.h` ya no existen y que `costos.exe` esta presente y abre su ventana.

## Workflow follow-up

- La implementacion se ejecuta con `/opsx-apply` cuando el usuario lo pida; este documento es solo planificacion.
- Archivar el cambio con `/opsx-archive` (y antes decidir la sincronizacion de specs del cambio `costos-vehiculo`, aun pendiente) cuando la implementacion este verificada y revisada.
