# Design

## Context

El cambio 1 entregó el tablero, el dibujo con ncursesw (Unicode + 256 colores), el cursor, la selección y un movimiento "básico" que solo comprobaba casilla vacía o rival (`board_can_move_basic`). El estado de la partida vive en `struct Game` (turno, cursor, selección, mensaje) y el dibujo completo se redibuja cada acción. Ver `proposal.md` para la motivación y `specs/ajedrez-tablero/spec.md` para los requisitos.

## Goals / Non-Goals

**Goals:**
- Generar, por pieza, el conjunto de casillas alcanzables según las reglas (sin jaque).
- Reutilizar ese conjunto tanto para validar el movimiento como para el resaltado.
- Diferenciar visualmente capturas de casillas vacías.
- Reposicionar el cursor en `e2`/`e7` al cambiar de turno y destacar el turno.

**Non-Goals:**
- Detección de jaque, jaque mate, ahogado o movimientos que dejen al rey en jaque (otro cambio).
- Enroque, captura al paso, promoción.
- Historial, deshacer o notación.

## Decisions

### Generación de movimientos legales en `board`
Se añade en `board.c/.h` una función que llena una matriz de "alcanzables" para una pieza dada, por ejemplo:

```c
void board_moves(const Board *board, int row, int col, int reachable[BOARD_SIZE][BOARD_SIZE]);
```

Cada tipo de pieza calcula sus destinos: el peón según color y casilla inicial (con avance simple, doble inicial y captura diagonal), las piezas deslizantes (torre, alfil, dama) recorriendo rayos hasta toparse con borde, pieza propia (bloquea) o rival (incluye y se detiene), el rey en las 8 vecinas y el caballo en sus 8 saltos en L.

- *Rationale*: una sola fuente de verdad para validación y resaltado; aislar las reglas en `board` deja `game` como máquina de estados.
- *Alternativa considerada*: validar origen→destino caso por caso. Se descarta porque duplicaría la lógica entre validación y resaltado.

### Dirección del peón según el color
El tablero tiene la fila 0 en el rango 8 (negras) y la fila 7 en el rango 1 (blancas). El peón blanco avanza hacia filas menores (hacia arriba visualmente, hacia el lado negro) y el negro hacia filas mayores. La casilla inicial blanca es la fila 6 y la negra la fila 1.

- *Rationale*: deja explícita la convención de filas y evita errores de signo.
- *Alternativa*: normalizar con un factor de dirección `+1/-1` por color. Se adopta como implementación de la misma idea.

### Estado de la selección con lista de alcanzables
`struct Game` incorpora la matriz de alcanzables de la pieza seleccionada, recalculada al seleccionar. `game_confirm` solo mueve si la casilla destino está marcada.

- *Rationale*: el resaltado y la restricción leen la misma matriz; `Esc` la limpia.
- *Alternativa*: recalcular en cada pulsación de Enter. Innecesario: la pieza no cambia mientras está seleccionada.

### Resaltado diferenciado en `render`
`render` consulta la matriz de alcanzables: las casillas vacías alcanzables usan un atributo (p. ej. fondo/realce tenue) y las capturas otro distinto (p. ej. color/intensidad más fuerte). Se mantiene el resaltado del cursor y de la casilla seleccionada.

- *Rationale*: tres señales visuales distintas (cursor, seleccionada, alcanzable/captura) requieren atributos diferenciables; el fallback sin color usa `A_UNDIM`/`A_BOLD`/`A_REVERSE`.

### Reposición del cursor al cambiar de turno
Tras un movimiento válido, se fija el cursor en la fila/columna de `e2` (fila 6, col 4) si el turno pasa a blancas o `e7` (fila 1, col 4) si pasa a negras. `e2`/`e7` corresponden a la columna `e` (índice 4).

- *Rationale*: cumple el requisito de foco sin que el jugador navegue desde el otro extremo.
- *Alternativa*: dejar el cursor donde estaba. Se descarta por el requisito explícito.

## Risks / Trade-offs

- [Errores de dirección del peón] → factor de dirección por color y pruebas con capturas diagonales y avance doble inicial.
- [Bloqueo de piezas deslizantes mal manejado] → recorrido por rayos con parada en primera pieza; casos de prueba con pieza intermedia.
- [Ambigüedad de resaltado sin color] → atributos alternativos cuando `has_colors()` es falso.
- [Rendimiento] → recalcular 8x8 al seleccionar es trivial; no hay problema.

## Migration Plan

No aplica: el cambio modifica código existente; se sustituye `board_can_move_basic` por la generación de movimientos legales y se actualiza `game_confirm`/`render`. Sin migración de datos.
