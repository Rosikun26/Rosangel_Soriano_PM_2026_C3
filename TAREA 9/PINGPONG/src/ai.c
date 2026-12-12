#include "ai.h"

/* Velocidad máxima de la pala de la computadora (algo menor que la
 * del jugador para que sea competitiva pero vencible). */
#define AI_MAX_SPEED 0.75

void ai_update(Paddle *ai, const Ball *ball, int court_height)
{
    /* Centro vertical deseado de la pala: el de la pelota. */
    double target = ball->y - PADDLE_HEIGHT / 2.0;
    double diff = target - ai->y;

    /* Ajusta el movimiento limitándolo a AI_MAX_SPEED por frame. */
    double step = diff;
    if (step > AI_MAX_SPEED) {
        step = AI_MAX_SPEED;
    } else if (step < -AI_MAX_SPEED) {
        step = -AI_MAX_SPEED;
    }

    ai->y += step;

    /* Mantiene la pala dentro de la cancha. */
    if (ai->y < 0) {
        ai->y = 0;
    } else if (ai->y > court_height - PADDLE_HEIGHT) {
        ai->y = court_height - PADDLE_HEIGHT;
    }
}
