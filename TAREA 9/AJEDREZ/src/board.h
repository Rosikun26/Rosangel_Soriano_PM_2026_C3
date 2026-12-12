#ifndef BOARD_H
#define BOARD_H

#include <wchar.h>

/* Tamano del tablero: 8x8 */
#define BOARD_SIZE 8

/* Colores posibles de una pieza (SIDE_NONE si la casilla esta vacia) */
typedef enum {
    SIDE_NONE = 0,
    SIDE_WHITE,
    SIDE_BLACK
} Color;

/* Tipos de pieza con su color. EMPTY representa una casilla vacia. */
typedef enum {
    EMPTY = 0,
    W_PAWN, W_ROOK, W_KNIGHT, W_BISHOP, W_QUEEN, W_KING,
    B_PAWN, B_ROOK, B_KNIGHT, B_BISHOP, B_QUEEN, B_KING
} Piece;

/* Tablero 8x8.
   La fila 0 corresponde al rango 8 (arriba) y la fila 7 al rango 1 (abajo).
   La columna 0 corresponde a la columna 'a' y la 7 a la 'h'. */
typedef struct {
    Piece squares[BOARD_SIZE][BOARD_SIZE];
} Board;

/* Devuelve 1 si la coordenada esta dentro del tablero */
int board_inside(int row, int col);

/* Coloca las 32 piezas en su posicion inicial estandar */
void board_init(Board *board);

/* Devuelve la pieza de una casilla (EMPTY si esta fuera del tablero) */
Piece board_get(const Board *board, int row, int col);

/* Coloca una pieza en una casilla */
void board_set(Board *board, int row, int col, Piece piece);

/* Color de una pieza */
Color piece_color(Piece piece);

/* Simbolo Unicode relleno de una pieza (glifo de ajedrez).
   Ambos bandos usan el mismo glifo; el color del texto distingue el bando. */
const wchar_t *piece_symbol(Piece piece);

/* Rellena reachable con las casillas a las que puede moverse la pieza de
   (row, col) segun las reglas de su tipo (sin considerar jaque).
   reachable[r][c] = 1 si la casilla es alcanzable, 0 si no.
   No marca casillas con pieza propia. */
void board_moves(const Board *board, int row, int col,
                 int reachable[BOARD_SIZE][BOARD_SIZE]);

#endif
