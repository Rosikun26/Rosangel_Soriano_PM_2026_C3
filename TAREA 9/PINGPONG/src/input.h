#ifndef INPUT_H
#define INPUT_H

/* Acciones abstractas que produce la entrada del teclado. */
typedef enum {
    ACTION_NONE,          /* sin pulsación */
    ACTION_P1_UP,         /* jugador 1: w */
    ACTION_P1_DOWN,       /* jugador 1: s */
    ACTION_P2_UP,         /* jugador 2: flecha arriba */
    ACTION_P2_DOWN,       /* jugador 2: flecha abajo */
    ACTION_PAUSE,         /* p: pausar/reanudar */
    ACTION_QUIT,          /* q: salir */
    ACTION_CONFIRM,       /* enter: confirmar en menús */
    ACTION_RESTART        /* r: reiniciar en pantalla de fin */
} InputAction;

/* Configura la lectura no bloqueante del teclado. */
void input_init(void);

/* Lee una tecla (sin bloquear) y la traduce a una acción. */
InputAction input_read(void);

/* Lee una tecla cruda sin bloquear. Devuelve ERR si no hay ninguna. */
int input_raw(void);

#endif
