# Tasks

## 1. Estructura del proyecto y compilación

- [x] 1.1 Crear la estructura `src/` con `main.c`, `board.c/.h`, `render.c/.h`, `input.c/.h`, `game.c/.h` y verificar que todos los archivos existen.
- [x] 1.2 Escribir el `Makefile` con `gcc`, incluyendo `-lncurses`, y verificar que `make` compila un ejecutable con un `main` mínimo que inicializa y cierra ncurses.

## 2. Modelo del tablero

- [x] 2.1 Definir `enum Piece`, `enum Color`, constantes de tamaño y la estructura del tablero en `board.h`, y verificar que compila sin advertencias.
- [x] 2.2 Implementar la inicialización con las 32 piezas en posición estándar y verificar (por impresión temporal o prueba) que filas 1-2 y 7-8 quedan correctas y 3-6 vacías.
- [x] 2.3 Implementar helpers de acceso: obtener pieza, color de una pieza, y validación básica de movimiento (casilla vacía o rival, nunca pieza propia), y verificar con casos de prueba simples.

## 3. Dibujo con ncurses

- [x] 3.1 Implementar el dibujo del tablero 8x8 con casillas alternadas y coordenadas `a-h`/`1-8` en los bordes, y verificar visualmente en la terminal.
- [x] 3.2 Implementar el dibujo de las piezas con letras (`K Q R B N P`, mayúsculas blancas, minúsculas negras) y verificar que coincide con la posición inicial.
- [x] 3.3 Implementar el resaltado del cursor y de la casilla de la pieza seleccionada, y verificar que se distinguen visualmente al navegar.
- [x] 3.4 Implementar la barra de estado con turno actual y controles, y verificar que se muestran siempre durante la partida.
- [x] 3.5 Añadir manejo de terminal pequeño y fallback sin color (`has_colors()`), y verificar en una ventana reducida que no se escriben caracteres fuera de rango.

## 4. Entrada y lógica del juego

- [x] 4.1 Implementar la lectura de teclas (flechas, `Enter`, `Esc`, `Q`) traduciéndolas a acciones en `input.c`, y verificar que cada tecla produce la acción esperada.
- [x] 4.2 Implementar el movimiento del cursor acotado al tablero con las flechas, y verificar que no sale de los límites en los bordes.
- [x] 4.3 Implementar la selección con `Enter` (solo piezas del turno actual), el movimiento a destino válido con `Enter` y la cancelación con `Esc`, y verificar cada caso.
- [x] 4.4 Implementar la captura de pieza rival (la pieza destino se elimina) y el rechazo de capturar pieza propia, y verificar ambos comportamientos.
- [x] 4.5 Implementar la alternancia de turno tras un movimiento efectivo y verificar que el turno solo cambia cuando el movimiento se realiza.
- [x] 4.6 Implementar la salida con `Q` restaurando la terminal (`endwin`) y verificar que la terminal queda en estado normal al salir.

## 5. Integración

- [x] 5.1 Integrar el bucle principal (entrada → actualizar estado → dibujar) y verificar una partida completa moviendo piezas de ambos colores.
- [x] 5.2 Verificar la compilación limpia con `make` en Ubuntu (WSL) y que el ejecutable arranca, juega y sale correctamente.

## 6. Símbolos Unicode, 256 colores y ncursesw

- [x] 6.1 Cambiar el `Makefile` a `-lncursesw` y verificar que `make` compila y enlaza correctamente.
- [x] 6.2 Llamar a `setlocale(LC_ALL, "")` al inicio de `main` antes de inicializar ncurses, y verificar que los caracteres anchos se muestran en el terminal.
- [x] 6.3 Reemplazar los símbolos de letra por los glifos Unicode rellenos de ajedrez (U+265A..U+265F) en la función que mapea pieza a símbolo, y verificar que cada tipo muestra su glifo correcto.
- [x] 6.4 Dibujar las piezas como caracteres anchos (p. ej. `mvaddwstr`) diferenciando el bando por color de texto: blanco para blancas y negro para negras, y verificar que ambos bandos son legibles.
- [x] 6.5 Configurar la paleta de 256 colores para casillas claras (arena/beige) y oscuras (marrón oscuro), con pares de color que mantengan contraste con las piezas, y verificar visualmente en un terminal con 256 colores.
- [x] 6.6 Ajustar el ancho de casilla y la barra de estado (turno/controles) al usar glifos anchos, y verificar que el tablero queda alineado y sin desbordes.
- [x] 6.7 Verificar la compilación limpia y una partida completa en Ubuntu (WSL) con ncursesw, símbolos Unicode y colores.
