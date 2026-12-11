# Costo de viaje

Programa en C para calcular el costo de un viaje en vehiculo.

## Compilacion

Con gcc, desde esta carpeta:

```text
gcc -std=c99 -Wall -Wextra -pedantic -o costos.exe gui.c vehiculo.c combustible.c calculo.c -lcomctl32 -Wl,--subsystem,windows
```

La version grafica usa `gui.c` (Win32). `menu.c` y `menu.h` se conservan como la version de consola y no forman parte de esta compilacion.

## Modulos

- `main.c` / `menu.c` / `menu.h`: version de consola (conservada).
- `gui.c`: interfaz grafica Win32 con secciones Viaje, Vehiculos y Combustibles. Escribe el diagnostico de creacion de controles en `gui_log.txt` junto al ejecutable.
- `vehiculo.c` / `vehiculo.h`: datos, validaciones y archivo de vehiculos.
- `combustible.c` / `combustible.h`: datos, validaciones y archivo de combustibles.
- `calculo.c` / `calculo.h`: calculo puro del viaje, sin consola ni archivos.

## Archivos de datos

- `vehiculos.dat`: vehiculos guardados con escritura y lectura binaria.
- `combustibles.dat`: combustibles guardados con escritura y lectura binaria.

Los archivos se crean al primer guardado. Los viajes no se guardan.

## Calculo

- Depreciacion anual: (precio de compra - valor residual) / anios de vida util.
- Costos fijos por km: cada costo fijo anual dividido entre los km anuales esperados. La limpieza mensual se multiplica por 12.
- Combustible por km ponderado: precio por galon multiplicado por la suma de (% ciudad / rendimiento en ciudad) y (% carretera / rendimiento en carretera).
- Mantenimiento pesado por km: costo cada 100000 km dividido entre 100000.
- El desglose muestra cada rubro en $/km y en $ del viaje, ademas del costo por kilometro y el costo total.
