/* Programa principal del juego Ping Pong en terminal.
 * Inicializa ncurses, ejecuta la máquina de estados y restaura
 * la terminal al salir. */

#include <curses.h>
#include <stdlib.h>

#include "ai.h"
#include "game.h"
#include "history.h"
#include "input.h"
#include "menu.h"
#include "render.h"

/* Dimensiones lógicas de la cancha (caben en la terminal mínima). */
#define COURT_W 56
#define COURT_H 18

/* Ancho/alto mínimo requerido en la terminal para dibujar la cancha. */
#define MIN_COLS (COURT_W + 2)
#define MIN_LINES (COURT_H + 6)

/* Procesa la entrada durante la partida. Devuelve 0 si hay que salir. */
static int handle_play_input(Game *g, InputAction a)
{
    /* En modo 1 jugador las teclas elegidas controlan la pala izquierda. */
    int p1_keys_arrows = (g->mode == MODE_ONE_PLAYER &&
                          g->p1_keys == KEYS_ARROWS);

    int up = 0;
    int down = 0;
    if (a == ACTION_P1_UP || (p1_keys_arrows && a == ACTION_P2_UP)) {
        up = 1;
    } else if (a == ACTION_P1_DOWN ||
               (p1_keys_arrows && a == ACTION_P2_DOWN)) {
        down = 1;
    }

    if (up) {
        game_move_paddle(&g->left, -1, g->height);
    } else if (down) {
        game_move_paddle(&g->left, 1, g->height);
    } else if (g->mode == MODE_TWO_PLAYERS &&
               (a == ACTION_P2_UP || a == ACTION_P2_DOWN)) {
        game_move_paddle(&g->right, a == ACTION_P2_UP ? -1 : 1, g->height);
    } else if (a == ACTION_PAUSE) {
        g->state = STATE_PAUSED;
    } else if (a == ACTION_QUIT) {
        return 0;
    }
    return 1;
}

/* Guarda la partida terminada en el historial. */
static void save_match(const Game *g)
{
    HistoryMatch m;
    history_match_start(&m, g);
    for (int i = 0; i < g->point_count; i++) {
        history_match_add_point(&m, &g->points[i]);
    }
    history_match_finish(&m, g);
    history_save(&m, HISTORY_FILE);
    history_match_free(&m);
}

/* Pide nombres y teclas antes de empezar y lanza la partida. */
static void start_match(GameMode mode)
{
    char left[NAME_MAX_LEN + 1];
    char right[NAME_MAX_LEN + 1];
    KeyScheme scheme = KEYS_WASD;

    if (!menu_ask_name("Nombre del jugador 1:", left, NAME_MAX_LEN)) {
        return;
    }
    if (mode == MODE_TWO_PLAYERS) {
        if (!menu_ask_name("Nombre del jugador 2:", right, NAME_MAX_LEN)) {
            return;
        }
    } else {
        snprintf(right, sizeof(right), "Computadora");
        if (!menu_ask_keys(&scheme)) {
            return;
        }
    }

    Game g;
    game_init(&g, COURT_W, COURT_H, mode);
    game_set_names(&g, left, right);
    g.p1_keys = scheme;

    while (1) {
        if (!render_fits(MIN_COLS, MIN_LINES)) {
            render_too_small(MIN_COLS, MIN_LINES);
            int ch = input_raw();
            if (ch == 'q' || ch == 'Q') {
                return;
            }
            napms(16);
            continue;
        }

        InputAction a = input_read();

        switch (g.state) {
        case STATE_PLAYING:
            if (!handle_play_input(&g, a)) {
                return;
            }
            if (g.state == STATE_PLAYING) {
                /* La IA solo actúa en modo de 1 jugador. */
                if (g.mode == MODE_ONE_PLAYER) {
                    ai_update(&g.right, &g.ball, g.height);
                }
                game_update(&g);
            }
            render_game(&g);
            break;

        case STATE_PAUSED:
            render_pause(&g);
            if (a == ACTION_PAUSE) {
                g.state = STATE_PLAYING;
            } else if (a == ACTION_QUIT) {
                return;
            }
            break;

        case STATE_GAME_OVER:
            save_match(&g);
            if (menu_game_over(&g)) {
                game_reset(&g);
            } else {
                return;
            }
            break;

        default:
            break;
        }

        /* Limita los FPS para no saturar la CPU. */
        napms(16);
    }
}

int main(void)
{
    initscr();
    input_init();
    curs_set(0);

    int keep_running = 1;
    while (keep_running) {
        MenuChoice choice = menu_run();
        switch (choice) {
        case MENU_ONE_PLAYER:
            start_match(MODE_ONE_PLAYER);
            break;
        case MENU_TWO_PLAYERS:
            start_match(MODE_TWO_PLAYERS);
            break;
        case MENU_HISTORY:
            menu_show_history();
            break;
        case MENU_QUIT:
            keep_running = 0;
            break;
        }
    }

    /* Restaura la terminal a su estado normal. */
    endwin();
    return 0;
}
