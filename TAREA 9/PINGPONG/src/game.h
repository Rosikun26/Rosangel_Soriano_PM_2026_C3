#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

/* Dimensiones mínimas de la cancha lógica. */
#define COURT_MIN_WIDTH  60
#define COURT_MIN_HEIGHT 20

/* Constantes de la partida. */
#define WIN_SCORE        7      /* puntos para ganar */
#define PADDLE_HEIGHT    4      /* altura de cada pala en celdas */
#define PADDLE_WIDTH     1      /* grosor de cada pala en celdas */
#define PADDLE_MARGIN    2      /* separación de la pala al borde */
#define PADDLE_SPEED     0.9    /* celdas por frame del jugador */
#define BALL_RADIUS      0.5    /* radio de colisión de la pelota */
#define BALL_SPEED_INIT  0.55   /* módulo de velocidad inicial */
#define BALL_SPEED_UP    1.05   /* factor de aceleración por golpe */
#define BALL_SPEED_MAX   2.0    /* tope del módulo de velocidad */

#define NAME_MAX_LEN     12     /* longitud máxima de un nombre */

/* Esquema de teclas del jugador 1 en modo de 1 jugador. */
typedef enum {
    KEYS_WASD,      /* w/s para moverse */
    KEYS_ARROWS     /* flechas arriba/abajo */
} KeyScheme;

/* Registro de cada punto anotado durante una partida. */
typedef struct {
    int number;         /* número de punto (1, 2, ...) */
    int scorer;         /* 1: jugador izquierdo, 2: derecho */
    int left_score;     /* marcador izquierdo tras el punto */
    int right_score;    /* marcador derecho tras el punto */
    char scorer_name[NAME_MAX_LEN + 1];
} PointLog;

/* Pala controlada por un jugador o por la computadora. */
typedef struct {
    double x;       /* columna de la pala */
    double y;       /* fila superior de la pala */
    double vy;      /* velocidad vertical acumulada */
    int score;      /* puntos anotados */
} Paddle;

/* Pelota del juego. */
typedef struct {
    double x;       /* posición horizontal (centro) */
    double y;       /* posición vertical (centro) */
    double vx;      /* velocidad horizontal */
    double vy;      /* velocidad vertical */
} Ball;

/* Modos de juego disponibles desde el menú. */
typedef enum {
    MODE_ONE_PLAYER,    /* jugador 1 contra la computadora */
    MODE_TWO_PLAYERS    /* dos jugadores en el mismo teclado */
} GameMode;

/* Fases de la máquina de estados. */
typedef enum {
    STATE_MENU,     /* menú de selección de modo */
    STATE_PLAYING,  /* partida en curso */
    STATE_PAUSED,   /* partida pausada */
    STATE_GAME_OVER /* fin de partida con pantalla de resultado */
} GameState;

/* Estado completo de una partida. */
typedef struct {
    int width;          /* ancho de la cancha lógica */
    int height;         /* alto de la cancha lógica */
    Paddle left;        /* pala izquierda (jugador 1) */
    Paddle right;       /* pala derecha (jugador 2 o computadora) */
    Ball ball;          /* pelota */
    GameMode mode;      /* modo de juego actual */
    GameState state;    /* fase actual de la máquina de estados */
    int winner;         /* 0: nadie, 1: izquierda, 2: derecha */
    char left_name[NAME_MAX_LEN + 1];   /* nombre del jugador izquierdo */
    char right_name[NAME_MAX_LEN + 1];  /* nombre del jugador derecho */
    KeyScheme p1_keys;  /* teclas del jugador 1 en modo 1 jugador */

    /* Registro de puntos de la partida actual. */
    PointLog points[128];
    int point_count;
} Game;

/* Inicializa una partida nueva con las dimensiones de la cancha. */
void game_init(Game *g, int width, int height, GameMode mode);

/* Asigna los nombres de los jugadores (truncados a NAME_MAX_LEN). */
void game_set_names(Game *g, const char *left, const char *right);

/* Devuelve el nombre del jugador que controla el esquema de teclas dado. */
const char *game_player_name(const Game *g, int player);

/* Reinicia marcador y posiciones conservando el modo. */
void game_reset(Game *g);

/* Avanza la simulación un frame (pelota, rebotes, puntos). */
void game_update(Game *g);

/* Lanza la pelota tras un punto o al iniciar. */
void game_serve(Game *g);

/* Mueve una pala hacia arriba/abajo (dir: -1 arriba, +1 abajo). */
void game_move_paddle(Paddle *p, int dir, int court_height);

#endif
