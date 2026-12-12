# Proposal

## Why

Se quiere construir un juego de ajedrez de terminal en C con ncurses, jugable por dos personas en el mismo teclado. Este primer cambio establece la base visual y la mecánica mínima: un tablero 8x8, las 32 piezas en su posición inicial, un cursor navegable y el movimiento básico de piezas alternando turnos. Las reglas de movimiento de cada pieza se abordarán en cambios posteriores.

## What Changes

- Se dibuja un tablero 8x8 en la terminal con coordenadas `a-h` (columnas) y `1-8` (filas) en los bordes. Las casillas claras son arena/beige y las oscuras marrón oscuro, usando la paleta de 256 colores de ncurses, con buen contraste respecto a las piezas.
- Se colocan las 32 piezas en su posición inicial usando los símbolos Unicode reales del ajedrez (rey, dama, torre, alfil, caballo y peón). Se usan los glifos rellenos para ambos bandos: las piezas blancas se muestran en color blanco y las negras en color negro.
- Dos jugadores comparten el teclado; empiezan las blancas y los turnos se alternan tras cada movimiento.
- Un cursor se desplaza por el tablero con las flechas.
- `Enter` selecciona una pieza propia (la casilla seleccionada se resalta) y, tras moverse a una casilla destino, otro `Enter` la mueve. `Esc` cancela la selección.
- Se muestra en pantalla de quién es el turno y los controles disponibles.
- Por ahora cualquier pieza puede moverse a cualquier casilla vacía o con pieza rival; no se puede mover una pieza del rival ni capturar una propia. **No** se implementan todavía las reglas de movimiento por tipo de pieza.
- `Q` sale del juego y restaura la terminal.
- Soporte de caracteres anchos: se llama a `setlocale` y se usa la biblioteca `ncursesw`.
- El código se organiza en varios archivos dentro de `src/` y se construye con un `Makefile` usando `gcc` y `-lncursesw`. Comentarios en español. Debe funcionar en Ubuntu (WSL).

## Capabilities

### New Capabilities

- `ajedrez-tablero`: dibujo del tablero 8x8 con coordenadas y paleta de 256 colores, colocación de las piezas iniciales con símbolos Unicode, cursor navegable, selección y movimiento básico de piezas alternando turnos entre dos jugadores locales, y salida limpia restaurando la terminal.

### Modified Capabilities

<!-- Ninguna: no existen capacidades previas en el proyecto. -->

## Impact

- Código nuevo en `src/` (por ejemplo: tablero, piezas, cursor/entrada, bucle del juego, main) y un `Makefile` nuevo.
- Dependencias: `ncursesw` (`gcc -lncursesw`) y soporte de configuración regional (`setlocale`), disponibles en Ubuntu/WSL.
- No afecta APIs ni sistemas existentes; es un proyecto nuevo.
