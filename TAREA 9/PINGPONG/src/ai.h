#ifndef AI_H
#define AI_H

#include "game.h"

/* Mueve la pala de la computadora persiguiendo la pelota con
 * velocidad limitada (solo se usa en modo de 1 jugador). */
void ai_update(Paddle *ai, const Ball *ball, int court_height);

#endif
