# Tasks

## 1. Generación de movimientos legales

- [x] 1.1 Añadir en `board.h/.c` la firma `board_moves(const Board *, int row, int col, int reachable[BOARD_SIZE][BOARD_SIZE])` que marca las casillas alcanzables de una pieza, y verificar que compila sin advertencias.
- [x] 1.2 Implementar el peón (avance simple, avance doble desde casilla inicial, captura diagonal; sin captura frontal ni retroceso) con factor de dirección por color, y verificar con casos de prueba: avance libre, doble inicial bloqueado, captura diagonal y rechazo frontal/retroceso.
- [x] 1.3 Implementar las piezas deslizantes torre, alfil y dama recorriendo rayos con parada en borde, pieza propia (bloquea) o rival (incluye y se detiene), y verificar con pruebas de pieza intermedia y captura en el extremo del rayo.
- [x] 1.4 Implementar rey (una casilla en las 8 direcciones) y caballo (8 saltos en L ignorando bloqueos), y verificar que el caballo salta y el rey no va más de una casilla.
- [x] 1.5 Verificar que ninguna pieza alcanza casillas con pieza propia y que sí puede capturar rival dentro del alcance, con pruebas para cada tipo.

## 2. Selección, restricción y turno

- [x] 2.1 Añadir a `struct Game` la matriz de casillas alcanzables de la pieza seleccionada y recalcularla al seleccionar con `Enter`, y verificar que se llena correctamente.
- [x] 2.2 Restringir `game_confirm` para mover solo a casillas marcadas como alcanzables; en otra casilla no mover y mostrar aviso breve, y verificar ambos casos.
- [x] 2.3 Avisar cuando la pieza seleccionada no tiene movimientos posibles y permitir elegir otra; `Esc` cancela y limpia resaltados, y verificar cada caso.
- [x] 2.4 Tras un movimiento válido, alternar el turno, reposicionar el cursor en `e2` (blancas, fila 6 col 4) o `e7` (negras, fila 1 col 4) y limpiar la selección, y verificar la posición del cursor tras cada tipo de turno.
- [x] 2.5 Sustituir el uso de `board_can_move_basic` por la nueva generación de movimientos (eliminarla si queda sin uso), y verificar que el proyecto compila sin referencias huérfanas.

## 3. Resaltado y presentación

- [x] 3.1 Resaltar en `render` las casillas alcanzables vacías y, de forma distinta, las capturas, leyendo la matriz de alcanzables, y verificar visualmente que se distinguen entre sí, del cursor y de la casilla seleccionada.
- [x] 3.2 Añadir fallback sin color para los resaltados (atributos alternativos) y verificar en un terminal sin color que siguen siendo distinguibles.
- [x] 3.3 Mostrar el turno actual destacado en la barra de estado, y verificar que se actualiza al cambiar de jugador.

## 4. Integración y verificación

- [x] 4.1 Jugar una partida completa en PTY (UTF-8, 256 colores) moviendo peón doble inicial, captura diagonal, torre/alfil/dama bloqueadas, rey y caballo, y verificar que los movimientos ilegales se rechazan.
- [x] 4.2 Verificar la compilación limpia con `make` y que el ejecutable arranca, juega y sale con `Q` restaurando la terminal en Ubuntu (WSL).
