#include <wchar.h>
#include "board.h"

/* Devuelve 1 si la coordenada esta dentro del tablero */
int board_inside(int row, int col)
{
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

/* Coloca una pieza en una casilla (ignora coordenadas fuera del tablero) */
void board_set(Board *board, int row, int col, Piece piece)
{
    if (board_inside(row, col)) {
        board->squares[row][col] = piece;
    }
}

/* Devuelve la pieza de una casilla (EMPTY si esta fuera del tablero) */
Piece board_get(const Board *board, int row, int col)
{
    if (!board_inside(row, col)) {
        return EMPTY;
    }
    return board->squares[row][col];
}

/* Coloca las 32 piezas en su posicion inicial estandar.
   Fila 0 = rango 8 (negras), fila 7 = rango 1 (blancas). */
void board_init(Board *board)
{
    static const Piece back_rank[BOARD_SIZE] = {
        W_ROOK, W_KNIGHT, W_BISHOP, W_QUEEN, W_KING, W_BISHOP, W_KNIGHT, W_ROOK
    };
    int row, col;

    /* Primero vaciamos todo el tablero */
    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            board->squares[row][col] = EMPTY;
        }
    }

    /* Piezas negras arriba: fila 0 piezas mayores, fila 1 peones */
    for (col = 0; col < BOARD_SIZE; col++) {
        /* La fila negra es la misma que la blanca pero con piezas negras */
        switch (back_rank[col]) {
            case W_ROOK:   board->squares[0][col] = B_ROOK;   break;
            case W_KNIGHT: board->squares[0][col] = B_KNIGHT; break;
            case W_BISHOP: board->squares[0][col] = B_BISHOP; break;
            case W_QUEEN:  board->squares[0][col] = B_QUEEN;  break;
            case W_KING:   board->squares[0][col] = B_KING;   break;
            default:       board->squares[0][col] = EMPTY;    break;
        }
        board->squares[1][col] = B_PAWN;
    }

    /* Piezas blancas abajo: fila 6 peones, fila 7 piezas mayores */
    for (col = 0; col < BOARD_SIZE; col++) {
        board->squares[6][col] = W_PAWN;
        board->squares[7][col] = back_rank[col];
    }
}

/* Color de una pieza */
Color piece_color(Piece piece)
{
    if (piece >= W_PAWN && piece <= W_KING) {
        return SIDE_WHITE;
    }
    if (piece >= B_PAWN && piece <= B_KING) {
        return SIDE_BLACK;
    }
    return SIDE_NONE;
}

/* Simbolo Unicode relleno de una pieza (glifo de ajedrez).
   Ambos bandos usan el mismo glifo; el color del texto distingue el bando.
   Codigos: U+265A rey, U+265B dama, U+265C torre, U+265D alfil,
   U+265E caballo, U+265F peon. */
const wchar_t *piece_symbol(Piece piece)
{
    switch (piece) {
        case W_KING:
        case B_KING:   return L"\u265A";
        case W_QUEEN:
        case B_QUEEN:  return L"\u265B";
        case W_ROOK:
        case B_ROOK:   return L"\u265C";
        case W_BISHOP:
        case B_BISHOP: return L"\u265D";
        case W_KNIGHT:
        case B_KNIGHT: return L"\u265E";
        case W_PAWN:
        case B_PAWN:   return L"\u265F";
        default:       return L" ";
    }
}

/* Marca reachable[r][c] si la casilla esta dentro y no tiene pieza propia.
   Devuelve 1 si la casilla esta vacia (el rayo puede continuar) y 0 si
   esta ocupada (por pieza rival capturable o propia que bloquea). */
static int mark_step(const Board *board, int r, int c, Color side,
                     int reachable[BOARD_SIZE][BOARD_SIZE])
{
    Piece target;

    if (!board_inside(r, c)) {
        return 0;
    }
    target = board->squares[r][c];
    if (target == EMPTY) {
        reachable[r][c] = 1;
        return 1;
    }
    if (piece_color(target) != side) {
        reachable[r][c] = 1; /* captura posible */
    }
    return 0; /* ocupada: el rayo se detiene */
}

/* Recorre un rayo desde (row, col) en la direccion (dr, dc) */
static void cast_ray(const Board *board, int row, int col, Color side,
                     int dr, int dc, int reachable[BOARD_SIZE][BOARD_SIZE])
{
    int r = row + dr;
    int c = col + dc;

    while (mark_step(board, r, c, side, reachable)) {
        r += dr;
        c += dc;
    }
}

/* Movimientos del peon: avance simple, avance doble inicial y captura diagonal */
static void pawn_moves(const Board *board, int row, int col, Color side,
                       int reachable[BOARD_SIZE][BOARD_SIZE])
{
    /* Las blancas avanzan hacia filas menores (hacia el lado negro) */
    int dir = (side == SIDE_WHITE) ? -1 : 1;
    int start_row = (side == SIDE_WHITE) ? 6 : 1;
    int next = row + dir;

    /* Avance de una casilla si esta vacia */
    if (board_inside(next, col) && board->squares[next][col] == EMPTY) {
        reachable[next][col] = 1;
        /* Avance doble desde la casilla inicial si ambas estan vacias */
        if (row == start_row) {
            int two = row + 2 * dir;
            if (board_inside(two, col) && board->squares[two][col] == EMPTY) {
                reachable[two][col] = 1;
            }
        }
    }

    /* Captura en diagonal hacia adelante solo si hay pieza rival */
    if (board_inside(next, col - 1)) {
        Piece t = board->squares[next][col - 1];
        if (t != EMPTY && piece_color(t) != side) {
            reachable[next][col - 1] = 1;
        }
    }
    if (board_inside(next, col + 1)) {
        Piece t = board->squares[next][col + 1];
        if (t != EMPTY && piece_color(t) != side) {
            reachable[next][col + 1] = 1;
        }
    }
}

/* Movimientos del caballo: 8 saltos en L, ignorando lo que haya en medio */
static void knight_moves(const Board *board, int row, int col, Color side,
                         int reachable[BOARD_SIZE][BOARD_SIZE])
{
    static const int jumps[8][2] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        {1, -2},  {1, 2},  {2, -1},  {2, 1}
    };
    int i;

    for (i = 0; i < 8; i++) {
        int r = row + jumps[i][0];
        int c = col + jumps[i][1];
        if (!board_inside(r, c)) {
            continue;
        }
        if (board->squares[r][c] == EMPTY || piece_color(board->squares[r][c]) != side) {
            reachable[r][c] = 1;
        }
    }
}

/* Movimientos del rey: una casilla en las 8 direcciones */
static void king_moves(const Board *board, int row, int col, Color side,
                       int reachable[BOARD_SIZE][BOARD_SIZE])
{
    int dr, dc;

    for (dr = -1; dr <= 1; dr++) {
        for (dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            mark_step(board, row + dr, col + dc, side, reachable);
        }
    }
}

/* Rellena reachable con las casillas alcanzables por la pieza de (row, col) */
void board_moves(const Board *board, int row, int col,
                 int reachable[BOARD_SIZE][BOARD_SIZE])
{
    Piece piece;
    Color side;
    int r, c;

    /* Limpia la matriz de resultados */
    for (r = 0; r < BOARD_SIZE; r++) {
        for (c = 0; c < BOARD_SIZE; c++) {
            reachable[r][c] = 0;
        }
    }

    if (!board_inside(row, col)) {
        return;
    }
    piece = board->squares[row][col];
    if (piece == EMPTY) {
        return;
    }
    side = piece_color(piece);

    switch (piece) {
        case W_PAWN:
        case B_PAWN:
            pawn_moves(board, row, col, side, reachable);
            break;
        case W_ROOK:
        case B_ROOK:
            cast_ray(board, row, col, side, -1, 0, reachable);
            cast_ray(board, row, col, side, 1, 0, reachable);
            cast_ray(board, row, col, side, 0, -1, reachable);
            cast_ray(board, row, col, side, 0, 1, reachable);
            break;
        case W_BISHOP:
        case B_BISHOP:
            cast_ray(board, row, col, side, -1, -1, reachable);
            cast_ray(board, row, col, side, -1, 1, reachable);
            cast_ray(board, row, col, side, 1, -1, reachable);
            cast_ray(board, row, col, side, 1, 1, reachable);
            break;
        case W_QUEEN:
        case B_QUEEN:
            cast_ray(board, row, col, side, -1, 0, reachable);
            cast_ray(board, row, col, side, 1, 0, reachable);
            cast_ray(board, row, col, side, 0, -1, reachable);
            cast_ray(board, row, col, side, 0, 1, reachable);
            cast_ray(board, row, col, side, -1, -1, reachable);
            cast_ray(board, row, col, side, -1, 1, reachable);
            cast_ray(board, row, col, side, 1, -1, reachable);
            cast_ray(board, row, col, side, 1, 1, reachable);
            break;
        case W_KNIGHT:
        case B_KNIGHT:
            knight_moves(board, row, col, side, reachable);
            break;
        case W_KING:
        case B_KING:
            king_moves(board, row, col, side, reachable);
            break;
        default:
            break;
    }
}
