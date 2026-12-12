#ifndef INPUT_H
#define INPUT_H

/* Acciones que el juego entiende */
typedef enum {
    ACTION_NONE = 0,
    ACTION_UP,
    ACTION_DOWN,
    ACTION_LEFT,
    ACTION_RIGHT,
    ACTION_CONFIRM,
    ACTION_CANCEL,
    ACTION_QUIT
} Action;

/* Lee una tecla y la traduce a una accion */
Action input_read(void);

#endif
