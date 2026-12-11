# Proposal

## Why

La lógica del programa (vehículos, combustibles, cálculo y persistencia `.dat`) ya está completa y verificada, pero la única forma de usarla es un menú de consola de texto. Se quiere una interfaz gráfica WinAPI que aproveche esa misma arquitectura modular: reemplazar el módulo de presentación sin tocar el dominio, compilando con el mismo `zig cc` y dejando el ejecutable en esta carpeta.

## What Changes

- **BREAKING**: la interfaz pasa de consola a ventana WinAPI de tamaño fijo. El menú de texto (`menu.c`/`menu.h`) desaparece del programa; ya no se operará por comandos de consola.
- Nuevo módulo `gui.c`/`gui.h`: única ventana principal con tres secciones (Vehículos, Combustibles, Calcular viaje), controles creados por código con `CreateWindowEx` (sin archivo `.rc`), API en variante ANSI (sin Unicode).
- Ventanas/secciones para gestionar vehículos (crear, editar —incluida la placa—, borrar) y combustibles (crear, editar, borrar), listados en `ListView` con selección que rellena el formulario, patrón Nuevo/Guardar/Borrar, y combos de selección con el código de combustible guardado como dato del ítem (`CB_SETITEMDATA`).
- Sección de cálculo de viaje: selección de vehículo, km totales y porcentajes ciudad/carretera, con el desglose por rubro ($/km y $ del viaje), el costo por km y el costo total en la propia ventana.
- `main.c` es el único archivo existente que cambia: punto de entrada `WinMain`, compilación con `-mwindows` (sin ventana de consola), fijar el directorio de trabajo a la carpeta del `.exe` antes de cargar los `.dat`, y abrir la ventana en lugar del menú.
- `vehiculo.c`, `combustible.c` y `calculo.c` quedan **sin cambios** (mismas APIs, mismos códigos de error, misma persistencia en `vehiculos.dat`/`combustibles.dat`); las validaciones cruzadas actuales del menú (combustible existente, borrado bloqueado en uso, placa original al editar) pasan a responsabilidad de `gui.c`.
- Compilación con el mismo `zig cc` usado para la consola, enlazando las bibliotecas Win32 necesarias (`user32`, `gdi32`, `kernel32`) y dejando el ejecutable resultante en la raíz del proyecto.

## Capabilities

### New Capabilities

- `interfaz-grafica`: presentación WinAPI del programa — ventana principal con secciones para gestionar vehículos y combustibles y para calcular viajes mostrando el desglose por rubro, el costo por km y el costo total — reutilizando sin cambios los módulos de dominio y persistencia.

### Modified Capabilities

- Ninguna. Los requisitos de `gestion-vehiculos`, `gestion-combustibles` y `calculo-viajes` (definidos por el cambio `costos-vehiculo`, aún sin archivar) no cambian: mismas operaciones, validaciones, resultados y archivos `.dat`; solo cambia el canal de presentación, que cubre `interfaz-grafica`.

## Impact

- Archivos nuevos: `gui.c`, `gui.h`. Archivos eliminados: `menu.c`, `menu.h`. Único archivo existente modificado: `main.c`.
- Sin tocar: `vehiculo.c/h`, `combustible.c/h`, `calculo.c/h` y los formatos `vehiculos.dat`/`combustibles.dat` (compatibilidad total con los datos ya creados).
- El programa pasa a ser **solo Windows** (WinAPI); se pierde la portabilidad de la consola. A cambio no requiere ninguna dependencia externa: encabezados y bibliotecas Win32 del propio entorno MinGW de `zig cc`.
- Fuera de alcance: redimensionado de ventana, temas/estilos visuales avanzados, archivo `.rc` de recursos, Unicode, múltiples ventanas, e impresión/exportación de resultados.
