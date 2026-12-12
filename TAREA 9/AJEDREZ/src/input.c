#include <curses.h>
#include "input.h"

/* Lee una tecla y la traduce a una accion */
Action input_read(void)
{
    int key = getch();

    switch (key) {
        case KEY_UP:    return ACTION_UP;
        case KEY_DOWN:  return ACTION_DOWN;
        case KEY_LEFT:  return ACTION_LEFT;
        case KEY_RIGHT: return ACTION_RIGHT;
        case '\n':
        case '\r':
        case KEY_ENTER: return ACTION_CONFIRM;
        case 27:        return ACTION_CANCEL; /* Esc */
        case 'q':
        case 'Q':       return ACTION_QUIT;
        default:        return ACTION_NONE;
    }
}
