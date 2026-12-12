#include <curses.h>
#include <locale.h>
#include "game.h"
#include "input.h"
#include "render.h"

int main(void)
{
    Game game;
    Action action;

    /* Habilita la configuracion regional para los caracteres anchos (Unicode) */
    setlocale(LC_ALL, "");

    /* Inicializacion de ncurses */
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    render_init();

    game_init(&game);

    /* Bucle principal: dibujar -> leer entrada -> actualizar estado */
    while (game.running) {
        render_draw(&game);
        action = input_read();

        switch (action) {
            case ACTION_UP:      game_move_cursor(&game, -1, 0); break;
            case ACTION_DOWN:    game_move_cursor(&game, 1, 0);  break;
            case ACTION_LEFT:    game_move_cursor(&game, 0, -1); break;
            case ACTION_RIGHT:   game_move_cursor(&game, 0, 1);  break;
            case ACTION_CONFIRM: game_confirm(&game);            break;
            case ACTION_CANCEL:  game_cancel(&game);             break;
            case ACTION_QUIT:    game.running = 0;                break;
            default:                                               break;
        }
    }

    /* Restaura la terminal */
    endwin();
    return 0;
}
