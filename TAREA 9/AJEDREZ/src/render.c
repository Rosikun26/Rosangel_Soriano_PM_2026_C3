/* Necesario para las funciones de caracteres anchos de ncursesw (mvaddwstr) */
#define _XOPEN_SOURCE_EXTENDED 1

#include <curses.h>
#include <wchar.h>
#include "render.h"

/* Indices de la paleta de 256 colores usados para las casillas */
#define COLOR_LIGHT_SQ   180 /* arena / beige */
#define COLOR_DARK_SQ    94  /* marron oscuro */

/* Indices de la paleta para las piezas */
#define COLOR_WHITE_PIECE 231 /* blanco puro */
#define COLOR_BLACK_PIECE 16  /* negro puro */

/* Indices de la paleta para resaltados */
#define COLOR_CAPTURE    196 /* rojo vivo: pieza rival capturable */
#define COLOR_MOVE_LIGHT 107 /* verde claro: casilla alcanzable sobre clara */
#define COLOR_MOVE_DARK  22  /* verde oscuro: casilla alcanzable sobre oscura */

/* Indices basicos para terminales sin 256 colores */
#define COLOR_CAPTURE_BASIC COLOR_RED
#define COLOR_MOVE_BASIC    COLOR_GREEN

/* Pares de color: fondo de casilla x color de pieza */
#define PAIR_LIGHT        1 /* casilla clara, sin pieza */
#define PAIR_DARK         2 /* casilla oscura, sin pieza */
#define PAIR_LIGHT_WP     3 /* pieza blanca sobre casilla clara */
#define PAIR_DARK_WP      4 /* pieza blanca sobre casilla oscura */
#define PAIR_LIGHT_BP     5 /* pieza negra sobre casilla clara */
#define PAIR_DARK_BP      6 /* pieza negra sobre casilla oscura */
#define PAIR_LIGHT_CAP    7 /* pieza rival capturable sobre casilla clara */
#define PAIR_DARK_CAP     8 /* pieza rival capturable sobre casilla oscura */
#define PAIR_MOVE_LIGHT   9 /* casilla alcanzable vacia sobre clara */
#define PAIR_MOVE_DARK    10 /* casilla alcanzable vacia sobre oscura */

/* Inicializa colores y atributos de ncurses */
void render_init(void)
{
    int capture_fg, move_bg;

    if (!has_colors()) {
        return;
    }
    start_color();

    /* Si el terminal permite redefinir colores, ajustamos tonos exactos */
    if (can_change_color() && COLORS >= 256) {
        init_color(COLOR_LIGHT_SQ, 784, 663, 431); /* #C8A96E arena */
        init_color(COLOR_DARK_SQ,  306, 212, 125); /* #4E3620 marron */
    }

    init_pair(PAIR_LIGHT,    COLOR_BLACK_PIECE, COLOR_LIGHT_SQ);
    init_pair(PAIR_DARK,     COLOR_BLACK_PIECE, COLOR_DARK_SQ);
    init_pair(PAIR_LIGHT_WP, COLOR_WHITE_PIECE, COLOR_LIGHT_SQ);
    init_pair(PAIR_DARK_WP,  COLOR_WHITE_PIECE, COLOR_DARK_SQ);
    init_pair(PAIR_LIGHT_BP, COLOR_BLACK_PIECE, COLOR_LIGHT_SQ);
    init_pair(PAIR_DARK_BP,  COLOR_BLACK_PIECE, COLOR_DARK_SQ);

    /* Resaltados: rojo para capturas y verde para casillas alcanzables vacias.
       Con 256 colores usamos tonos vivos; si no, los colores basicos. */
    if (COLORS >= 256) {
        capture_fg = COLOR_CAPTURE;
        move_bg = COLOR_MOVE_DARK;
        init_pair(PAIR_LIGHT_CAP,  capture_fg, COLOR_LIGHT_SQ);
        init_pair(PAIR_DARK_CAP,   capture_fg, COLOR_DARK_SQ);
        init_pair(PAIR_MOVE_LIGHT, COLOR_BLACK_PIECE, COLOR_MOVE_LIGHT);
        init_pair(PAIR_MOVE_DARK,  COLOR_WHITE_PIECE, move_bg);
    } else {
        init_pair(PAIR_LIGHT_CAP,  COLOR_CAPTURE_BASIC, COLOR_LIGHT_SQ);
        init_pair(PAIR_DARK_CAP,   COLOR_CAPTURE_BASIC, COLOR_DARK_SQ);
        init_pair(PAIR_MOVE_LIGHT, COLOR_BLACK_PIECE, COLOR_MOVE_BASIC);
        init_pair(PAIR_MOVE_DARK,  COLOR_WHITE_PIECE, COLOR_MOVE_BASIC);
    }
}

/* Decide el atributo de una casilla segun color de casilla, pieza, cursor,
   seleccion, casilla alcanzable y si la alcanzable es una captura. */
static int cell_attr(int row, int col, Piece piece, int cursor, int selected,
                     int reachable, int capture)
{
    /* a1 (fila 7, columna 0) es oscura: suma par = clara */
    int light = ((row + col) % 2 == 0);
    int attr;
    Color pc = piece_color(piece);

    if (has_colors()) {
        if (pc == SIDE_WHITE) {
            attr = COLOR_PAIR(light ? PAIR_LIGHT_WP : PAIR_DARK_WP) | A_BOLD;
        } else if (pc == SIDE_BLACK) {
            attr = COLOR_PAIR(light ? PAIR_LIGHT_BP : PAIR_DARK_BP) | A_BOLD;
        } else {
            attr = COLOR_PAIR(light ? PAIR_LIGHT : PAIR_DARK);
        }
    } else {
        /* Sin color: casillas oscuras en video inverso y piezas blancas en negrita */
        attr = light ? 0 : A_REVERSE;
        if (pc == SIDE_WHITE) {
            attr |= A_BOLD;
        }
    }

    /* Casillas alcanzables: capturas en rojo, casillas vacias sombreadas */
    if (reachable) {
        if (capture) {
            /* Pieza rival capturable: se muestra en rojo */
            attr = has_colors()
                       ? COLOR_PAIR(light ? PAIR_LIGHT_CAP : PAIR_DARK_CAP) | A_BOLD
                       : attr | A_STANDOUT | A_BOLD;
        } else {
            /* Casilla vacia alcanzable: fondo sombreado */
            attr = has_colors()
                       ? COLOR_PAIR(light ? PAIR_MOVE_LIGHT : PAIR_MOVE_DARK)
                       : attr | A_DIM;
        }
    }
    if (selected) {
        attr |= A_UNDERLINE;
    }
    if (cursor) {
        attr |= A_REVERSE;
    }
    return attr;
}

/* Dibuja el tablero, las piezas y la barra de estado */
void render_draw(const Game *game)
{
    const int top = 1;   /* fila de pantalla donde empieza el marco superior */
    const int left = 2;  /* columna donde empieza la primera casilla */
    int maxy, maxx;
    int need_rows, need_cols;
    int r, c;

    getmaxyx(stdscr, maxy, maxx);
    erase();

    need_rows = top + 1 + BOARD_SIZE + 3 + 3;
    need_cols = left + BOARD_SIZE * 2 + 2;

    if (maxy < need_rows || maxx < need_cols) {
        mvprintw(0, 0,
                 "Terminal demasiado pequeno: necesita %d columnas x %d filas. Pulsa Q para salir.",
                 need_cols, need_rows);
        refresh();
        return;
    }

    /* Letras de columna (a-h) arriba */
    for (c = 0; c < BOARD_SIZE; c++) {
        mvaddch(top, left + 1 + c * 2, 'a' + c);
    }

    /* Filas del tablero */
    for (r = 0; r < BOARD_SIZE; r++) {
        int y = top + 1 + r;
        int rank = BOARD_SIZE - r;

        /* Numeros de fila (8-1) a ambos lados */
        mvprintw(y, left - 1, "%d", rank);
        mvprintw(y, left + BOARD_SIZE * 2 + 1, "%d", rank);

        for (c = 0; c < BOARD_SIZE; c++) {
            Piece piece = board_get(&game->board, r, c);
            int cursor = (r == game->cursor_row && c == game->cursor_col);
            int selected = (game->selected && r == game->sel_row && c == game->sel_col);
            int reachable = (game->selected && game->reachable[r][c]);
            int capture = (reachable && piece != EMPTY);
            int attr = cell_attr(r, c, piece, cursor, selected, reachable, capture);
            int x = left + c * 2;

            attron(attr);
            /* Glifo ancho seguido de un espacio para completar la celda */
            mvaddwstr(y, x, piece_symbol(piece));
            addstr(" ");
            attroff(attr);
        }
    }

    /* Letras de columna (a-h) abajo */
    for (c = 0; c < BOARD_SIZE; c++) {
        mvaddch(top + 1 + BOARD_SIZE, left + 1 + c * 2, 'a' + c);
    }

    /* Barra de estado */
    {
        int sy = top + 1 + BOARD_SIZE + 2;
        /* Turno destacado */
        attron(A_BOLD);
        if (has_colors()) {
            attron(COLOR_PAIR(game->turn == SIDE_WHITE ? PAIR_LIGHT_WP : PAIR_DARK_BP));
        }
        mvprintw(sy, left - 1, "Turno: %s",
                 game->turn == SIDE_WHITE ? "blancas" : "negras");
        if (has_colors()) {
            attroff(COLOR_PAIR(game->turn == SIDE_WHITE ? PAIR_LIGHT_WP : PAIR_DARK_BP));
        }
        attroff(A_BOLD);
        mvprintw(sy + 1, left - 1,
                 "Flechas: mover  Enter: seleccionar/mover  Esc: cancelar  Q: salir");
        mvprintw(sy + 2, left - 1, "%.*s", maxx - (left - 1) - 1, game->message);
    }

    refresh();
}
