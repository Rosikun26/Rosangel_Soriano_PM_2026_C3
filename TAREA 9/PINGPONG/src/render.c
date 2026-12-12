#include "render.h"

#include <curses.h>
#include <stdio.h>
#include <string.h>

/* Escribe texto centrado horizontalmente en la fila indicada. */
static void draw_centered(int row, const char *text)
{
    int col = (COLS - (int)strlen(text)) / 2;
    if (col < 0) {
        col = 0;
    }
    mvaddstr(row, col, text);
}

/* Dibuja una caja rectangular con bordes simples. */
static void draw_box(int top, int left, int height, int width)
{
    mvaddch(top, left, ACS_ULCORNER);
    mvaddch(top, left + width - 1, ACS_URCORNER);
    mvaddch(top + height - 1, left, ACS_LLCORNER);
    mvaddch(top + height - 1, left + width - 1, ACS_LRCORNER);

    for (int c = left + 1; c < left + width - 1; c++) {
        mvaddch(top, c, ACS_HLINE);
        mvaddch(top + height - 1, c, ACS_HLINE);
    }
    for (int r = top + 1; r < top + height - 1; r++) {
        mvaddch(r, left, ACS_VLINE);
        mvaddch(r, left + width - 1, ACS_VLINE);
    }
}

int render_fits(int need_w, int need_h)
{
    return LINES >= need_h && COLS >= need_w;
}

void render_too_small(int need_w, int need_h)
{
    erase();
    draw_centered(LINES / 2 - 1, "Terminal demasiado pequena");
    char msg[80];
    snprintf(msg, sizeof(msg), "Necesita al menos %dx%d. Actual: %dx%d",
             need_w, need_h, COLS, LINES);
    draw_centered(LINES / 2 + 1, msg);
    refresh();
}

void render_game(const Game *g)
{
    erase();

    /* Marco de la cancha: deja una fila para el marcador arriba. */
    int top = 2;
    int box_h = g->height + 2;   /* interior = g->height */
    int box_w = g->width + 2;    /* interior = g->width */
    int left = (COLS - box_w) / 2;
    if (left < 0) {
        left = 0;
    }

    draw_box(top, left, box_h, box_w);

    /* Marcador con los nombres de ambos jugadores encima de la cancha. */
    char score[64];
    snprintf(score, sizeof(score), "%s %d  -  %d %s",
             g->left_name, g->left.score, g->right.score, g->right_name);
    draw_centered(0, score);

    /* Palas. */
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        int ly = top + 1 + (int)(g->left.y + i);
        int ry = top + 1 + (int)(g->right.y + i);
        mvaddch(ly, left + 1 + (int)g->left.x, ACS_CKBOARD);
        mvaddch(ry, left + 1 + (int)g->right.x, ACS_CKBOARD);
    }

    /* Pelota. */
    int bx = left + 1 + (int)g->ball.x;
    int by = top + 1 + (int)g->ball.y;
    mvaddch(by, bx, 'o');

    /* Recordatorio de controles bajo la cancha. */
    char ctrl[96];
    int ctrl_row = top + box_h + 1;
    if (g->mode == MODE_ONE_PLAYER) {
        const char *p1 = (g->p1_keys == KEYS_ARROWS) ? "flechas" : "w/s";
        snprintf(ctrl, sizeof(ctrl),
                 "%s: %s   p: pausa   q: salir", g->left_name, p1);
    } else {
        snprintf(ctrl, sizeof(ctrl),
                 "%s: w/s   %s: flechas   p: pausa   q: salir",
                 g->left_name, g->right_name);
    }
    draw_centered(ctrl_row, ctrl);

    refresh();
}

void render_menu(int selected, int option_count)
{
    erase();

    draw_centered(2, "PING PONG");
    draw_centered(3, "=========");

    const char *opts[] = {
        "1 jugador  (vs computadora)",
        "2 jugadores (mismo teclado)",
        "Ver historial"
    };

    for (int i = 0; i < option_count; i++) {
        if (i == selected) {
            attron(A_REVERSE);
        }
        draw_centered(6 + i * 2, opts[i]);
        if (i == selected) {
            attroff(A_REVERSE);
        }
    }

    draw_centered(14, "Flechas para elegir, Enter para comenzar");
    draw_centered(15, "q para salir");
    refresh();
}

void render_name_entry(const char *title, const char *name, int cursor_on)
{
    erase();
    draw_centered(4, title);

    char field[64];
    snprintf(field, sizeof(field), "[ %.12s%c ]", name,
             cursor_on ? '_' : ' ');
    draw_centered(8, field);

    char hint[80];
    snprintf(hint, sizeof(hint), "Maximo %d caracteres. Enter para confirmar.",
             NAME_MAX_LEN);
    draw_centered(12, hint);
    refresh();
}

void render_history(const HistoryList *list, int offset)
{
    erase();

    draw_centered(1, "HISTORIAL DE PARTIDAS");

    if (list->count == 0) {
        draw_centered(5, "Todavia no hay partidas registradas.");
    } else {
        int row = 3;
        int visible = LINES - 6 < 1 ? 1 : LINES - 6;
        for (int i = offset; i < list->count && row < 3 + visible; i++) {
            const HistoryMatch *m = &list->matches[i];
            char head[120];
            snprintf(head, sizeof(head), "%s  -  %d jugador%s",
                     m->datetime, m->mode, m->mode == 1 ? "" : "es");
            mvaddstr(row++, 1, head);
            if (row < 3 + visible) {
                char nm[120];
                snprintf(nm, sizeof(nm), "   %s %d - %d %s",
                         m->left_name, m->final_left,
                         m->final_right, m->right_name);
                mvaddstr(row++, 1, nm);
            }
            /* Detalle de puntos de la partida. */
            for (int p = 0; p < m->point_count && row < 3 + visible; p++) {
                const HistoryPoint *hp = &m->points[p];
                char pl[120];
                snprintf(pl, sizeof(pl), "     #%d %s -> %d-%d",
                         hp->number, hp->scorer,
                         hp->left_score, hp->right_score);
                mvaddstr(row++, 3, pl);
            }
            row++;
        }
    }

    draw_centered(LINES - 2, "Flechas: desplazar   q: volver");
    refresh();
}

void render_pause(const Game *g)
{
    render_game(g);

    int row = LINES / 2;
    attron(A_BOLD);
    draw_centered(row, "  PAUSA  ");
    attroff(A_BOLD);
    draw_centered(row + 2, "p para continuar, q para salir");
    refresh();
}

void render_game_over(const Game *g, int selected)
{
    erase();

    const char *winner_name = game_player_name(g, g->winner);

    draw_centered(4, "FIN DE LA PARTIDA");

    char win[80];
    snprintf(win, sizeof(win), "Gano %s", winner_name);
    draw_centered(6, win);

    char score[96];
    snprintf(score, sizeof(score), "Marcador final: %s %d - %d %s",
             g->left_name, g->left.score, g->right.score, g->right_name);
    draw_centered(8, score);

    const char *opts[2] = { "Reiniciar", "Salir" };
    for (int i = 0; i < 2; i++) {
        if (i == selected) {
            attron(A_REVERSE);
        }
        draw_centered(11 + i * 2, opts[i]);
        if (i == selected) {
            attroff(A_REVERSE);
        }
    }

    draw_centered(16, "Flechas para elegir, Enter para confirmar");
    refresh();
}
