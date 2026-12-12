# Tasks

## 1. Estructura del proyecto y compilación

- [x] 1.1 Crear la carpeta `src/` con los archivos `main.c`, `game.c`, `game.h`, `input.c`, `input.h`, `ai.c`, `ai.h`, `render.c`, `render.h`, `menu.c` y `menu.h` vacíos o con esqueletos, y verificar que `ls src/` muestra todos los archivos
- [x] 1.2 Escribir el `Makefile` con reglas `all`, `clean` y compilación por objetos usando `gcc -Wall -Wextra` y enlace `-lncurses`, y verificar que `make` compila un esqueleto mínimo sin errores

## 2. Núcleo del juego (estado, física y puntuación)

- [x] 2.1 Definir en `game.h` las estructuras de pala, pelota, estado de partida y marcador (en flotantes), y verificar que compila con los headers incluidos desde `main.c`
- [x] 2.2 Implementar en `game.c` el movimiento de la pelota y el rebote en paredes superior/inferior invirtiendo la componente vertical, y verificarlo con una prueba manual: la pelota nunca sale de la cancha por arriba/abajo
- [x] 2.3 Implementar la colisión con las palas invirtiendo la componente horizontal y reposicionando la pelota, y verificar jugando que la pelota rebota y no se atraviesa a velocidad normal
- [x] 2.4 Implementar el incremento de velocidad por golpe con factor y tope máximo, y verificar observando que tras varios golpes la pelota acelera pero se mantiene jugable
- [x] 2.5 Implementar la detección de punto (pelota fuera por un lateral), la actualización del marcador y la condición de victoria a 7 puntos, y verificar que al forzar puntos el marcador cambia y la partida termina

## 3. Entrada y controles

- [x] 3.1 Implementar en `input.c` la lectura no bloqueante con `nodelay`/`timeout`, habilitando `keypad(stdscr, TRUE)`, y verificar que el bucle no se bloquea esperando teclas
- [x] 3.2 Traducir las teclas a acciones: `w`/`s` (jugador 1), `KEY_UP`/`KEY_DOWN` (jugador 2), `p` (pausa) y `q` (salir), y verificar cada tecla durante la partida
- [x] 3.3 Limitar el movimiento de las palas dentro de los bordes de la cancha, y verificar que ninguna pala se sale de la pantalla al mantener pulsada una tecla

## 4. Renderizado con ncurses

- [x] 4.1 Implementar en `render.c` el dibujo de la cancha (bordes), las dos palas y la pelota, y verificar visualmente en la terminal
- [x] 4.2 Dibujar el marcador visible con los puntos de ambos jugadores, y verificar que se actualiza en pantalla al anotar
- [x] 4.3 Dibujar las pantallas de pausa y de fin de partida (ganador y opciones de reiniciar/salir), y verificar que se muestran y desaparecen correctamente
- [x] 4.4 Evitar el parpadeo dibujando una vez por frame (borrado + `refresh`/`doupdate`), y verificar visualmente que no hay parpadeo apreciable

## 5. Menús y flujo de estados

- [x] 5.1 Implementar en `menu.c` el menú de inicio con las opciones de 1 jugador y 2 jugadores, y verificar que la opción elegida determina el modo
- [x] 5.2 Modelar la máquina de estados (menú, partida, pausa, fin) y el reinicio tras la victoria, y verificar el ciclo completo: menú → partida → pausa → fin → reiniciar → partida
- [x] 5.3 Manejar la salida con `q` y al terminar la partida restaurando la terminal correctamente, y verificar que tras salir la terminal queda normal

## 6. IA de la computadora

- [x] 6.1 Implementar en `ai.c` el seguimiento de la pelota con velocidad máxima limitada, y verificar en modo 1 jugador que la computadora juega pero es vencible
- [x] 6.2 Integrar la IA solo en el modo de 1 jugador, y verificar que en modo 2 jugadores la pala derecha responde a las flechas

## 7. Integración y verificación final

- [x] 7.1 Comprobar que la terminal pequeña muestra un aviso en lugar de dibujar fuera de límites, redimensionando la ventana por debajo del mínimo
- [x] 7.2 Compilar con `make` sin advertencias (`-Wall -Wextra`) y verificar que el ejecutable funciona en Ubuntu/WSL
- [x] 7.3 Jugar una partida completa en cada modo y verificar todos los criterios de la spec `pingpong-game` (controles, rebotes, aceleración, marcador, victoria, reinicio y salida)
- [x] 7.4 Añadir comentarios en español en el código y verificar que cada módulo tiene comentarios explicativos

## 8. Mejoras de interfaz y jugabilidad

- [ ] 8.1 Mostrar un recordatorio de los controles en pantalla durante la partida, y verificar que se ve con la cancha en el tamaño mínimo
- [ ] 8.2 Implementar una pausa breve con la pelota detenida tras cada punto antes del siguiente saque, y verificar que el marcador se ve actualizado durante la pausa
- [ ] 8.3 Corregir la pantalla de fin de partida para que aparezca automáticamente al ganar, sin necesidad de pulsar una tecla, y verificar forzando la victoria

## Workflow follow-up

- Archivar el cambio cuando la implementación esté revisada y verificada.
- Verificar el resultado archivado en `openspec/specs/pingpong-game/spec.md`.
