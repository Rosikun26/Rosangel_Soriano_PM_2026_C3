#include "input.h"

#include <curses.h>

void input_init(void)
{
    /* Sin eco, modo cbreak y lectura no bloqueante con timeout corto. */
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    timeout(0);
}

InputAction input_read(void)
{
    int ch = getch();
    switch (ch) {
    case 'w': case 'W':
        return ACTION_P1_UP;
    case 's': case 'S':
        return ACTION_P1_DOWN;
    case KEY_UP:
        return ACTION_P2_UP;
    case KEY_DOWN:
        return ACTION_P2_DOWN;
    case 'p': case 'P':
        return ACTION_PAUSE;
    case 'q': case 'Q':
        return ACTION_QUIT;
    case '\n': case '\r': case KEY_ENTER:
        return ACTION_CONFIRM;
    case 'r': case 'R':
        return ACTION_RESTART;
    default:
        return ACTION_NONE;
    }
}

int input_raw(void)
{
    return getch();
}
