# Proposal

## Why

Se quiere un juego de ping pong jugable directamente en la terminal, ligero y sin dependencias gráficas, como proyecto de práctica en C. Una interfaz de texto con ncurses permite renderizar palas, pelota y marcador en tiempo real dentro de Ubuntu (incluido WSL), donde no siempre hay entorno gráfico disponible.

## What Changes

- Nuevo juego de ping pong en C con interfaz de texto sobre ncurses.
- Menú de inicio para elegir modo: 1 jugador contra la computadora o 2 jugadores en el mismo teclado.
- Dos palas controlables y una pelota que rebota en paredes superior/inferior y en las palas.
- Controles: jugador 1 con `w`/`s`, jugador 2 con flecha arriba/abajo, `p` para pausar y `q` para salir.
- Marcador visible en pantalla; gana el primero en llegar a 7 puntos.
- Pantalla de fin de partida que muestra al ganador y permite reiniciar o salir.
- La velocidad de la pelota aumenta ligeramente con cada golpe en una pala.
- Recordatorio de los controles visible en pantalla durante la partida.
- Pausa breve con la pelota detenida después de cada punto, antes del siguiente saque.
- Código organizado en varios archivos dentro de `src/`, con comentarios en español.
- `Makefile` que compila con `gcc` y enlaza `-lncurses`.

## Capabilities

### New Capabilities

- `pingpong-game`: comportamiento del juego ping pong en terminal: menú de modos, controles, física de rebote, marcador, condiciones de victoria, pausa y reinicio.

### Modified Capabilities

<!-- Ninguna: el proyecto no tiene capacidades existentes. -->

## Impact

- Código nuevo en `src/` (módulos de entrada, renderizado, lógica de juego, IA de la computadora y menús) y `Makefile` en la raíz.
- Dependencia de `ncurses` (paquete `libncurses-dev`) y de `gcc`/`make` en Ubuntu/WSL.
- Sin APIs externas ni cambios en sistemas existentes; es un proyecto nuevo.
