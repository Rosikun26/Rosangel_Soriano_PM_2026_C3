#include "menu.h"

#include <curses.h>
#include <stdio.h>
#include <string.h>

#include "history.h"
#include "input.h"
#include "render.h"

/* Espera brevemente para no saturar la CPU en los menús. */
static void menu_tick(void)
{
    napms(16);
}

MenuChoice menu_run(void)
{
    int selected = 0;
    int options = 3;

    while (1) {
        render_menu(selected, options);
        InputAction a = input_read();

        switch (a) {
        case ACTION_P2_UP:
        case ACTION_P1_UP:
            selected = (selected + options - 1) % options;
            break;
        case ACTION_P2_DOWN:
        case ACTION_P1_DOWN:
            selected = (selected + 1) % options;
            break;
        case ACTION_CONFIRM:
            if (selected == 0) return MENU_ONE_PLAYER;
            if (selected == 1) return MENU_TWO_PLAYERS;
            return MENU_HISTORY;
        case ACTION_QUIT:
            return MENU_QUIT;
        default:
            break;
        }
        menu_tick();
    }
}

int menu_ask_name(const char *title, char *out, int max_len)
{
    int len = 0;
    int cursor_on = 0;
    out[0] = '\0';

    while (1) {
        render_name_entry(title, out, cursor_on);
        cursor_on = !cursor_on;

        int ch = input_raw();

        if (ch == ERR || ch == KEY_RESIZE) {
            menu_tick();
            continue;
        }
        if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) {
            if (len > 0) {
                return 1;
            }
            continue;
        }
        if (ch == 27 || ch == 'q' || ch == 'Q') {
            /* q solo cancela si el campo está vacío; si no, es texto. */
            if (ch == 27 || len == 0) {
                return 0;
            }
        }
        if ((ch == KEY_BACKSPACE || ch == 127 || ch == 8) && len > 0) {
            out[--len] = '\0';
        } else if (ch >= 32 && ch <= 126 && len < max_len) {
            out[len++] = (char)ch;
            out[len] = '\0';
        }
        menu_tick();
    }
}

int menu_ask_keys(KeyScheme *scheme)
{
    int selected = 0;

    while (1) {
        erase();
        char line[80];
        snprintf(line, sizeof(line), "PING PONG");
        mvaddstr(2, (COLS - (int)strlen(line)) / 2, line);
        mvaddstr(4, 2, "Elige tus teclas:");
        const char *opts[2] = { "w / s", "flechas arriba / abajo" };
        for (int i = 0; i < 2; i++) {
            if (i == selected) attron(A_REVERSE);
            mvaddstr(6 + i * 2, 4, opts[i]);
            if (i == selected) attroff(A_REVERSE);
        }
        mvaddstr(11, 2, "Flechas para elegir, Enter para confirmar, q para salir");
        refresh();

        InputAction a = input_read();
        switch (a) {
        case ACTION_P1_UP:
        case ACTION_P2_UP:
            selected = (selected + 1) % 2;
            break;
        case ACTION_P1_DOWN:
        case ACTION_P2_DOWN:
            selected = (selected + 1) % 2;
            break;
        case ACTION_CONFIRM:
            *scheme = (selected == 0) ? KEYS_WASD : KEYS_ARROWS;
            return 1;
        case ACTION_QUIT:
            return 0;
        default:
            break;
        }
        menu_tick();
    }
}

int menu_game_over(const Game *g)
{
    int selected = 0;
    int options = 2;

    while (1) {
        render_game_over(g, selected);
        InputAction a = input_read();

        switch (a) {
        case ACTION_P2_UP:
        case ACTION_P1_UP:
            selected = (selected + options - 1) % options;
            break;
        case ACTION_P2_DOWN:
        case ACTION_P1_DOWN:
            selected = (selected + 1) % options;
            break;
        case ACTION_RESTART:
            return 1;
        case ACTION_CONFIRM:
            return selected == 0 ? 1 : 0;
        case ACTION_QUIT:
            return 0;
        default:
            break;
        }
        menu_tick();
    }
}

void menu_show_history(void)
{
    HistoryList list;
    if (history_load(&list, HISTORY_FILE) != 0) {
        list.count = 0;
    }

    int offset = 0;
    while (1) {
        render_history(&list, offset);
        InputAction a = input_read();

        if (a == ACTION_QUIT) {
            break;
        }
        if (a == ACTION_P2_DOWN || a == ACTION_P1_DOWN) {
            if (offset + 1 < list.count) offset++;
        } else if (a == ACTION_P2_UP || a == ACTION_P1_UP) {
            if (offset > 0) offset--;
        }
        menu_tick();
    }

    history_free(&list);
}
