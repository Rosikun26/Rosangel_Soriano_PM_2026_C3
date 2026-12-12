#include "game.h"

/* Casillas de foco al cambiar de turno: e2 para blancas, e7 para negras */
#define FOCUS_ROW_WHITE 6 /* fila del rango 2 */
#define FOCUS_ROW_BLACK 1 /* fila del rango 7 */
#define FOCUS_COL       4 /* columna 'e' */

/* Cuenta cuantas casillas alcanzables tiene la matriz actual */
static int count_reachable(const Game *game)
{
    int r, c, n = 0;

    for (r = 0; r < BOARD_SIZE; r++) {
        for (c = 0; c < BOARD_SIZE; c++) {
            n += game->reachable[r][c];
        }
    }
    return n;
}

/* Limpia la seleccion y la matriz de alcanzables */
static void clear_selection(Game *game)
{
    int r, c;

    game->selected = 0;
    for (r = 0; r < BOARD_SIZE; r++) {
        for (c = 0; c < BOARD_SIZE; c++) {
            game->reachable[r][c] = 0;
        }
    }
}

/* Coloca el cursor junto al jugador que tiene el turno */
static void focus_cursor(Game *game)
{
    game->cursor_row = (game->turn == SIDE_WHITE) ? FOCUS_ROW_WHITE : FOCUS_ROW_BLACK;
    game->cursor_col = FOCUS_COL;
}

/* Prepara una partida nueva */
void game_init(Game *game)
{
    board_init(&game->board);
    game->turn = SIDE_WHITE;
    game->selected = 0;
    game->sel_row = 0;
    game->sel_col = 0;
    clear_selection(game);
    game->running = 1;
    game->message = "Turno de las blancas. Enter: seleccionar/mover.";
    focus_cursor(game);
}

/* Mueve el cursor intentando desplazarse delta_row/delta_col */
void game_move_cursor(Game *game, int delta_row, int delta_col)
{
    int row = game->cursor_row + delta_row;
    int col = game->cursor_col + delta_col;

    if (board_inside(row, col)) {
        game->cursor_row = row;
        game->cursor_col = col;
    }
}

/* Tecla Enter: selecciona una pieza o mueve la pieza seleccionada */
void game_confirm(Game *game)
{
    Piece under_cursor;

    if (!game->selected) {
        /* Intentamos seleccionar: solo piezas del turno actual */
        under_cursor = board_get(&game->board, game->cursor_row, game->cursor_col);
        if (under_cursor == EMPTY) {
            game->message = "Casilla vacia: no hay pieza que seleccionar.";
            return;
        }
        if (piece_color(under_cursor) != game->turn) {
            game->message = "Esa pieza no es tuya. Selecciona una de tu color.";
            return;
        }

        /* Calculamos las casillas alcanzables de la pieza */
        board_moves(&game->board, game->cursor_row, game->cursor_col, game->reachable);
        if (count_reachable(game) == 0) {
            clear_selection(game);
            game->message = "Esa pieza no tiene movimientos posibles. Elige otra.";
            return;
        }

        game->selected = 1;
        game->sel_row = game->cursor_row;
        game->sel_col = game->cursor_col;
        game->message = "Pieza seleccionada. Mueve el cursor y pulsa Enter. Esc cancela.";
        return;
    }

    /* Ya hay seleccion: solo se mueve a una casilla alcanzable */
    if (game->reachable[game->cursor_row][game->cursor_col]) {
        Piece moving = board_get(&game->board, game->sel_row, game->sel_col);
        board_set(&game->board, game->cursor_row, game->cursor_col, moving);
        board_set(&game->board, game->sel_row, game->sel_col, EMPTY);

        clear_selection(game);
        game->turn = (game->turn == SIDE_WHITE) ? SIDE_BLACK : SIDE_WHITE;
        focus_cursor(game);
        game->message = (game->turn == SIDE_WHITE)
                            ? "Turno de las blancas."
                            : "Turno de las negras.";
    } else {
        game->message = "Movimiento no permitido: elige una casilla resaltada.";
    }
}

/* Tecla Esc: cancela la seleccion actual */
void game_cancel(Game *game)
{
    if (game->selected) {
        clear_selection(game);
        game->message = "Seleccion cancelada.";
    }
}
