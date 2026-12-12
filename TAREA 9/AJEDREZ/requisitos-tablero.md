Juego de ajedrez en C con ncurses - Cambio 1: tablero, piezas y turnos

- Tablero de 8x8 dibujado en la terminal, con coordenadas (a-h y 1-8) en los bordes.
- Casillas claras de color arena o beige y casillas oscuras de color marron oscuro, usando colores de 256 colores de ncurses. Los colores deben contrastar bien con las piezas.
- Piezas con los simbolos Unicode reales del ajedrez (rey, dama, torre, alfil, caballo y peon). Se usan los simbolos rellenos para ambos bandos: las piezas blancas se muestran de color blanco y las negras de color negro.
- Las 32 piezas en su posicion inicial.
- Dos jugadores en el mismo teclado. Empiezan las blancas y los turnos se alternan.
- Un cursor visible que se mueve con las flechas. Enter selecciona una pieza propia (la casilla seleccionada se resalta) y Enter en otra casilla la mueve. Esc cancela la seleccion.
- Por ahora cualquier pieza propia puede ir a cualquier casilla vacia o con pieza rival. Las reglas de movimiento de cada pieza son otro cambio. No se puede mover una pieza del rival ni capturar una propia.
- Se muestra de quien es el turno y los controles en pantalla.
- Q para salir y dejar la terminal en buen estado.
- Soporte de caracteres anchos: usar setlocale y la libreria ncursesw (-lncursesw).
- Codigo en varios archivos dentro de src/ y un Makefile con gcc. Comentarios en espanol. Debe funcionar en Ubuntu (WSL).
