# Design

## Context

Proyecto nuevo de ajedrez de terminal en C con ncurses, sin código previo. Este cambio establece la base visual y la mecánica mínima de tablero, piezas, cursor, selección/movimiento y turnos. Ver `proposal.md` para la motivación. El objetivo es que la estructura quede preparada para añadir después las reglas de movimiento por tipo de pieza, jaque, enroque, etc., sin reescribir la base.

## Goals / Non-Goals

**Goals:**
- Representar el estado del tablero con una estructura de datos simple y clara, independiente del dibujo.
- Separar responsabilidades en módulos dentro de `src/` para que los futuros cambios de reglas se concentren en un módulo.
- Dibujo con ncurses (casillas alternadas, coordenadas, piezas, cursor resaltado, barra de estado).
- Entrada por teclado con flechas, `Enter`, `Esc` y `Q`.
- Salida limpia restaurando la terminal incluso ante terminación normal.

**Non-Goals:**
- Reglas de movimiento por pieza, jaque/jaque mate, enroque, al paso, promoción (otro cambio).
- Historial de jugadas, deshacer, notación algebraica, guardado de partidas.
- IA o juego en red.

## Decisions

### Representación del tablero con `enum` de piezas y matriz 8x8
Se usa una matriz `Board[SIZE][SIZE]` donde cada casilla es un `enum Piece { EMPTY, W_PAWN, ..., B_KING }`. Filas indexadas `0..7` correspondiendo a rangos `8..1` en pantalla (o `1..8`, según la convención elegida y documentada en comentarios), y columnas `0..7` a `a..h`.

- *Rationale*: un `enum` distingue color y tipo sin ambigüedad y evita errores del manejo de caracteres; la conversión a símbolo se hace solo al dibujar.
- *Alternativa considerada*: matriz de `char`. Se descarta por fragilidad: mezcla presentación con estado.

### Módulos separados en `src/`
- `main.c`: inicializa/cierra ncurses, bucle principal.
- `board.c/.h`: estado del tablero, inicialización de piezas, acceso/validación básica de movimientos permitidos (vacía o rival).
- `render.c/.h`: dibujo del tablero, piezas, cursor y barra de estado.
- `input.c/.h`: lectura de teclas y traducción a acciones.
- `game.c/.h`: estado de la partida (turno, cursor, pieza seleccionada) y transición de turnos.

- *Rationale*: cumple el requisito de varios archivos en `src/` y aísla reglas futuras en `board`/`game`.
- *Alternativa*: un solo archivo. Se descarta por el requisito explícito de múltiples archivos y por mantenibilidad.

### Cursor y selección como estado de la partida
El cursor es `(fila, col)` acotado al tablero; la pieza seleccionada se guarda opcionalmente con sus coordenadas. `Enter` alterna entre seleccionar y mover según haya o no selección. La casilla de la pieza seleccionada se resalta (p. ej. con `A_REVERSE` o un par de color propio) para distinguirla del cursor.

- *Rationale*: máquina de estados simple y predecible; `Esc` limpia la selección.
- *Alternativa*: selección implícita por la casilla bajo el cursor. Se descarta porque el cursor debe poder moverse libremente tras seleccionar.

### Turno por color
El turno se representa con un `enum Color` (`WHITE`/`BLACK`) que empieza en `WHITE` y alterna solo tras un movimiento efectivo.

- *Rationale*: permite filtrar piezas seleccionables por dueño del turno.

### Dibujo con ncursesw, símbolos Unicode y paleta de 256 colores
Se usa `ncursesw` con `setlocale(LC_ALL, "")` al arrancar para que los caracteres anchos (los glifos Unicode de ajedrez) se dibujen correctamente. Las piezas se representan con los símbolos Unicode rellenos de ajedrez (U+265A..U+265F): el mismo glifo relleno para blancas y negras, diferenciando el bando por el color del texto (blanco para blancas, negro para negras). Las casillas claras usan un tono arena/beige y las oscuras marrón oscuro, tomados de la paleta de 256 colores (`init_pair` con índices extendidos), eligiendo tonos con buen contraste respecto a las piezas. El tablero se redibuja completo tras cada acción.

- *Rationale*: los colores de 256 permiten tonos arena y marrón realistas que no existen en los 8 colores básicos; el glifo relleno más color de texto distingue el bando de forma legible sobre ambos fondos.
- *Alternativa considerada*: glifos huecos para blancas y rellenos para negras. Se descarta porque el requisito pide los rellenos para ambos bandos y diferenciar por color. Se mantiene el fallback sin color (`has_colors()`) con atributos (`A_REVERSE`, `A_BOLD`).

## Risks / Trade-offs

- [Terminales sin soporte de color] → uso de fallback con atributos (`A_REVERSE`/`A_BOLD`) y comprobación de `has_colors()`.
- [Terminal sin configuración regional UTF-8] → `setlocale(LC_ALL, "")` y, si los símbolos anchos no se ven, el fallback sin color mantiene el tablero usable.
- [Ancho de los glifos Unicode] → tratar cada pieza como un carácter ancho de una celda y ajustar el ancho de casilla en consecuencia.
- [Tamaño de ventana demasiado pequeño] → dibujar con comprobación de dimensiones y mensaje si no cabe, evitando escrituras fuera de rango.
- [Convención de filas confusa (índice interno vs. coordenada mostrada)] → mantener una única función de conversión índice↔coordenada documentada en español.
- [Estado global vs. paso por parámetros] → se pasa un `struct Game` para evitar variables globales y facilitar pruebas futuras.

## Migration Plan

No aplica: proyecto nuevo. Entrega inicial con `make` compilando `src/*.c` con `gcc -lncursesw`.
