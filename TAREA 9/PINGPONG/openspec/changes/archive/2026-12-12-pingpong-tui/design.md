# Design

## Context

Proyecto nuevo en C sin código existente (véase `proposal.md`). El entorno objetivo es Ubuntu/WSL con `gcc`, `make` y ncurses disponibles. La interfaz es de terminal, por lo que el "mundo" del juego se representa sobre una cuadrícula de caracteres y el bucle debe ser no bloqueante para leer el teclado sin detener la animación.

## Goals / Non-Goals

**Goals:**

- Estructura modular en `src/` que separe inicialización de terminal, lógica del juego, entrada, IA, renderizado y menús.
- Bucle determinista y fluido en terminales de WSL, con velocidad de juego independiente de la velocidad del hardware.
- Código legible, con comentarios en español, compilable con `make` sin configuración extra.

**Non-Goals:**

- Multijugador en red, guardado de partidas, sonido o efectos avanzados.
- Redimensionado perfecto de la cancha en cualquier tamaño de terminal (solo se exige un mínimo).
- IA avanzada o niveles de dificultad configurables.

## Decisions

### Bucle de juego con pasos de tiempo fijos por iteración

El bucle principal usa `timeout()`/`nodelay()` de ncurses para leer entrada sin bloquear y avanza la simulación un delta pequeño por frame (p. ej. `napms` para limitar los FPS). La posición de la pelota y las palas se maneja en `double` (coordenadas lógicas de la cancha) y se redondea solo al dibujar.

Alternativas consideradas:

- Movimiento por frames con `usleep`: simple pero la velocidad depende del rendimiento de la terminal.
- Hilos o `select()`: innecesario para un juego de una sola pantalla; ncurses ya provee lectura no bloqueante.

### Cancha lógica separada del tamaño físico de la terminal

La cancha se calcula a partir de `LINES`/`COLS` con un tamaño mínimo (p. ej. 60×20). Si la terminal es menor, se muestra un aviso y se pide ampliarla. Las posiciones del juego se expresan en la cancha lógica y el renderizado las traslada a la pantalla, lo que desacopla la física del tamaño de la ventana.

### Colisiones AABB y rebote por inversión de componente

La pelota se trata como un punto con radio de 1 celda. Se comprueba colisión con las paredes superior/inferior invirtiendo la componente vertical, y con las palas invirtiendo la componente horizontal y ajustando la posición para evitar re-colisiones múltiples. El ángulo vertical del rebote puede variar según el punto de impacto en la pala para dar más control.

### Velocidad creciente con tope

Cada golpe en una pala multiplica el módulo de velocidad por un factor pequeño (p. ej. 1.05) con un máximo (p. ej. 2.5× la inicial), garantizando que el juego siga siendo jugable.

### Controles visibles y pausa de saque

Los controles se dibujan en una línea fija bajo la cancha en cada frame, de modo que siempre estén a la vista sin ocupar el área de juego. Tras anotarse un punto, el estado guarda un contador de pausa de saque (`serve_delay`, en frames): mientras sea mayor que cero la pelota permanece detenida en el centro y el marcador actualizado se sigue dibujando; al agotarse el contador la pelota entra en movimiento. Esto evita reanudaciones bruscas y da tiempo a ver el marcador.

### IA de la computadora con seguimiento limitado

La pala de la computadora persigue la coordenada vertical de la pelota con una velocidad máxima menor o igual a la del jugador, de modo que sea competitiva pero vencible. No "predice" el rebote: solo sigue la pelota.

### Entrada con `keypad` y teclas de ncurses

Se habilita `keypad(stdscr, TRUE)` para que las flechas lleguen como `KEY_UP`/`KEY_DOWN`, y se usan `w`/`s` en minúscula para el jugador 1. Los estados del juego (menú, partida, pausa, fin) se modelan con un `enum` y controlan qué entrada se procesa.

### Organización de archivos

- `src/main.c`: inicialización de ncurses, bucle principal y máquina de estados.
- `src/game.c` / `game.h`: estado de la partida, física, colisiones, puntuación y fin de partida.
- `src/input.c` / `input.h`: lectura y traducción de teclas a acciones.
- `src/ai.c` / `ai.h`: movimiento de la pala de la computadora.
- `src/render.c` / `render.h`: dibujo de cancha, palas, pelota, marcador y pantallas (menú, pausa, resultado).
- `src/menu.c` / `menu.h`: menú de inicio y selección de modo.
- `Makefile`: `gcc -Wall -Wextra -lncurses` sobre los objetos de `src/`.

## Risks / Trade-offs

- [Parpadeo en la terminal WSL] → Dibujar en un `WINDOW`/buffer y usar `wnoutrefresh` + `doupdate`, o borrar y redibujar una sola vez por frame.
- [Terminal demasiado pequeña o redimensionada] → Comprobar tamaño mínimo en cada frame de menús y partida; mostrar aviso en lugar de dibujar fuera de límites.
- [`libncurses-dev` no instalado] → El `Makefile` falla al enlazar; se documentará el paquete requerido en un mensaje o README breve.
- [Teclas de flecha no reconocidas] → `keypad(stdscr, TRUE)` y manejo explícito de `KEY_UP`/`KEY_DOWN`.
- [La pelota puede atravesar la pala a alta velocidad] → Paso de simulación pequeño y comprobación de solapamiento en el eje horizontal antes de invertir la dirección.
- [Diferencia de rendimiento entre terminales] → Paso de tiempo fijo por frame, no dependiente de la duración real del frame.
