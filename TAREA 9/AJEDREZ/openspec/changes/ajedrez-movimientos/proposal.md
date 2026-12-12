# Proposal

## Why

Tras el cambio 1 el juego ya muestra el tablero y permite mover cualquier pieza propia a cualquier casilla libre o rival, pero no aplica las reglas del ajedrez. Este cambio introduce las reglas de movimiento de cada pieza (sin jaque, que será otro cambio), resalta las casillas alcanzables al seleccionar, restringe el movimiento a esas casillas y mejora el cambio de turno colocando el cursor junto al jugador que juega.

## What Changes

- Reglas de movimiento por tipo de pieza, sin considerar jaque:
  - Peón: avanza una casilla si está vacía; desde su casilla inicial puede avanzar dos si ambas están vacías; captura en diagonal hacia adelante. No captura hacia adelante ni retrocede.
  - Torre: en línea recta por filas y columnas, cualquier distancia, sin saltar piezas.
  - Alfil: en diagonal, cualquier distancia, sin saltar piezas.
  - Dama: combina torre y alfil, sin saltar piezas.
  - Rey: una casilla en cualquier dirección.
  - Caballo: en L (dos en una dirección y una perpendicular); única pieza que salta.
- Ninguna pieza puede caer en una casilla ocupada por una pieza propia; puede capturar una rival si está a su alcance.
- Al seleccionar con `Enter`, se resaltan todas las casillas alcanzables; las capturas se resaltan distinto de las casillas vacías.
- Solo se permite mover a una casilla resaltada; `Enter` en otra casilla no hace nada y muestra un aviso breve.
- Si la pieza seleccionada no tiene movimientos, se avisa y se puede elegir otra; `Esc` cancela.
- Al terminar un movimiento el turno pasa de inmediato al otro jugador, y el cursor salta a `e2` (turno de blancas) o `e7` (turno de negras).
- El turno se muestra en pantalla destacado.
- Se conservan colores, símbolos Unicode y controles del cambio anterior; código en varios archivos de `src/` y compilación con `make`.

## Capabilities

### New Capabilities

<!-- Ninguna: se extiende una capability existente. -->

### Modified Capabilities

- `ajedrez-tablero`: se sustituye el movimiento básico "cualquier casilla libre o rival" por las reglas de movimiento de cada pieza, con resaltado y restricción a las casillas alcanzables, y se añade el reposicionamiento del cursor y el turno destacado al cambiar de jugador.

## Impact

- `src/board.c/.h`: nuevas funciones de generación/validación de movimientos legales por pieza (sin jaque).
- `src/game.c/.h`: selección, lista de casillas alcanzables de la pieza seleccionada, restricción del movimiento, avisos, cambio de turno y reposición del cursor.
- `src/render.c/.h`: resaltado diferenciado de casillas alcanzables vacías vs. capturas, y turno destacado.
- `src/main.c`, `src/input.c`: sin cambios de interfaz salvo los ya existentes (Enter/Esc/flechas).
- Reutiliza la capability `ajedrez-tablero` ya definida; no hay dependencias nuevas.
