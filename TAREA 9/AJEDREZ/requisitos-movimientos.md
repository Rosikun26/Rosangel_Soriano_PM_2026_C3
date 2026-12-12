Juego de ajedrez en C con ncurses - Cambio 2: movimientos de las piezas y cambio de turno

Reglas de movimiento (sin considerar todavia el jaque, que es otro cambio):
- Peon: avanza una casilla hacia adelante si esta vacia; desde su casilla inicial puede avanzar dos si ambas estan vacias; captura una pieza rival en diagonal hacia adelante. No captura hacia adelante ni retrocede.
- Torre: se mueve en linea recta por filas y columnas cualquier cantidad de casillas, sin saltar piezas.
- Alfil: se mueve en diagonal cualquier cantidad de casillas, sin saltar piezas.
- Dama: combina los movimientos de torre y alfil, sin saltar piezas.
- Rey: se mueve una casilla en cualquier direccion.
- Caballo: se mueve en L (dos casillas en una direccion y una en perpendicular) y es la unica pieza que puede saltar sobre otras.
- Ninguna pieza puede caer en una casilla ocupada por una pieza propia. Puede capturar una pieza rival si esa casilla esta en su alcance.

Mostrar y limitar movimientos:
- Al seleccionar una pieza propia con Enter, se resaltan visualmente todas las casillas a las que puede moverse; las casillas con una pieza rival capturable se resaltan de forma distinta a las vacias.
- El jugador solo puede mover la pieza a una de las casillas resaltadas. Si presiona Enter en otra casilla, no ocurre nada y se muestra un aviso breve.
- Si la pieza seleccionada no tiene ningun movimiento posible, se avisa y se puede elegir otra pieza. Esc cancela la seleccion.

Cambio de turno y foco:
- Cuando un jugador termina su movimiento, el turno pasa de inmediato al otro jugador.
- El cursor salta automaticamente al lado del tablero del jugador al que le toca: a la casilla e2 cuando juegan las blancas y a la casilla e7 cuando juegan las negras, para que no tenga que mover el cursor desde el otro extremo.
- Se muestra de quien es el turno en pantalla, destacado.

Otros requisitos:
- Mantener los colores, los simbolos Unicode y los controles del cambio anterior.
- Codigo organizado en varios archivos dentro de src/ y compilacion con make. Comentarios en espanol.
