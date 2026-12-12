#include "game.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/* Devuelve un número aleatorio real en [min, max). */
static double rand_range(double min, double max)
{
    return min + ((double)rand() / RAND_MAX) * (max - min);
}

/* Limita un valor al rango [lo, hi]. */
static double clampd(double v, double lo, double hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

void game_move_paddle(Paddle *p, int dir, int court_height)
{
    p->y += dir * PADDLE_SPEED;
    /* Nunca deja que la pala salga de la cancha. */
    p->y = clampd(p->y, 0, court_height - PADDLE_HEIGHT);
}

void game_serve(Game *g)
{
    /* Centra la pelota y la lanza hacia el lado del que perdió el punto
     * con un ángulo suave y aleatorio. */
    g->ball.x = g->width / 2.0;
    g->ball.y = g->height / 2.0;

    double angle = rand_range(-0.6, 0.6);
    double speed = BALL_SPEED_INIT;
    double dirx = (rand() % 2 == 0) ? 1.0 : -1.0;

    g->ball.vx = dirx * speed;
    g->ball.vy = angle * speed;
}

void game_init(Game *g, int width, int height, GameMode mode)
{
    g->width = width;
    g->height = height;
    g->mode = mode;
    g->state = STATE_PLAYING;
    g->winner = 0;
    g->p1_keys = KEYS_WASD;

    /* Nombres por defecto; el menú los sobrescribe. */
    snprintf(g->left_name, sizeof(g->left_name), "Jugador 1");
    snprintf(g->right_name, sizeof(g->right_name), "%s",
             mode == MODE_ONE_PLAYER ? "Computadora" : "Jugador 2");

    g->left.x = PADDLE_MARGIN;
    g->right.x = width - PADDLE_MARGIN - PADDLE_WIDTH;

    g->left.score = 0;
    g->right.score = 0;

    g->left.y = (height - PADDLE_HEIGHT) / 2.0;
    g->right.y = (height - PADDLE_HEIGHT) / 2.0;
    g->point_count = 0;

    game_serve(g);
}

void game_set_names(Game *g, const char *left, const char *right)
{
    snprintf(g->left_name, sizeof(g->left_name), "%.*s",
             NAME_MAX_LEN, left);
    snprintf(g->right_name, sizeof(g->right_name), "%.*s",
             NAME_MAX_LEN, right);
}

const char *game_player_name(const Game *g, int player)
{
    return player == 1 ? g->left_name : g->right_name;
}

void game_reset(Game *g)
{
    g->left.score = 0;
    g->right.score = 0;
    g->winner = 0;
    g->state = STATE_PLAYING;
    g->point_count = 0;
    g->left.y = (g->height - PADDLE_HEIGHT) / 2.0;
    g->right.y = (g->height - PADDLE_HEIGHT) / 2.0;
    game_serve(g);
}

/* Suma un punto al jugador indicado y comprueba la victoria. */
static void score_point(Game *g, int player)
{
    if (player == 1) {
        g->left.score++;
    } else {
        g->right.score++;
    }

    /* Registra el punto con el marcador resultante. */
    if (g->point_count < (int)(sizeof(g->points) / sizeof(g->points[0]))) {
        PointLog *pl = &g->points[g->point_count];
        pl->number = g->point_count + 1;
        pl->scorer = player;
        pl->left_score = g->left.score;
        pl->right_score = g->right.score;
        snprintf(pl->scorer_name, sizeof(pl->scorer_name), "%s",
                 game_player_name(g, player));
        g->point_count++;
    }

    if (g->left.score >= WIN_SCORE) {
        g->winner = 1;
        g->state = STATE_GAME_OVER;
    } else if (g->right.score >= WIN_SCORE) {
        g->winner = 2;
        g->state = STATE_GAME_OVER;
    } else {
        game_serve(g);
    }
}

/* Procesa el rebote de la pelota contra una pala. */
static void bounce_paddle(Game *g, Paddle *p, bool is_left)
{
    /* Invierte la componente horizontal según el lado. */
    g->ball.vx = is_left ? fabs(g->ball.vx) : -fabs(g->ball.vx);

    /* Reposiciona la pelota fuera de la pala para evitar re-colisiones. */
    g->ball.x = is_left
        ? p->x + PADDLE_WIDTH + BALL_RADIUS
        : p->x - BALL_RADIUS;

    /* Ajusta el ángulo vertical según el punto de impacto:
     * el centro de la pala devuelve la pelota más recta. */
    double impact = (g->ball.y - (p->y + PADDLE_HEIGHT / 2.0))
                    / (PADDLE_HEIGHT / 2.0);
    impact = clampd(impact, -1.0, 1.0);

    /* Aumenta ligeramente la velocidad respetando el tope máximo. */
    double speed = sqrt(g->ball.vx * g->ball.vx + g->ball.vy * g->ball.vy);
    speed = clampd(speed * BALL_SPEED_UP, BALL_SPEED_INIT, BALL_SPEED_MAX);

    /* Dirección de salida: horizontal dominante y vertical según impacto. */
    double dx = (is_left ? 1.0 : -1.0) * 0.9;
    double dy = impact * 0.5;
    double norm = sqrt(dx * dx + dy * dy);

    g->ball.vx = speed * dx / norm;
    g->ball.vy = speed * dy / norm;
}

/* Comprueba si la pelota cruza una pala en este frame. */
static void check_paddle_collision(Game *g, Paddle *p, bool is_left)
{
    bool in_x = g->ball.x + BALL_RADIUS >= p->x &&
                g->ball.x - BALL_RADIUS <= p->x + PADDLE_WIDTH;
    bool in_y = g->ball.y >= p->y - BALL_RADIUS &&
                g->ball.y <= p->y + PADDLE_HEIGHT + BALL_RADIUS;

    if (!in_x || !in_y) {
        return;
    }

    /* Solo rebota si se acerca a la pala desde dentro de la cancha. */
    if (is_left && g->ball.vx < 0) {
        bounce_paddle(g, p, true);
    } else if (!is_left && g->ball.vx > 0) {
        bounce_paddle(g, p, false);
    }
}

void game_update(Game *g)
{
    if (g->state != STATE_PLAYING) {
        return;
    }

    /* Movimiento de la pelota. */
    g->ball.x += g->ball.vx;
    g->ball.y += g->ball.vy;

    /* Rebote en paredes superior e inferior: invierte la componente Y. */
    if (g->ball.y <= 0) {
        g->ball.y = 0;
        g->ball.vy = fabs(g->ball.vy);
    } else if (g->ball.y >= g->height - 1) {
        g->ball.y = g->height - 1;
        g->ball.vy = -fabs(g->ball.vy);
    }

    /* Colisión con ambas palas. */
    check_paddle_collision(g, &g->left, true);
    check_paddle_collision(g, &g->right, false);

    /* Punto: la pelota sale por un lateral. */
    if (g->ball.x < -1) {
        score_point(g, 2);
    } else if (g->ball.x > g->width) {
        score_point(g, 1);
    }
}
