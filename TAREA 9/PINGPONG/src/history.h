#ifndef HISTORY_H
#define HISTORY_H

#include "game.h"

/* Ruta por defecto del archivo de historial (relativa al proyecto). */
#define HISTORY_FILE "historial.txt"

/* Un punto dentro de una partida guardada. */
typedef struct {
    int number;         /* número de punto */
    char scorer[NAME_MAX_LEN + 1];   /* quién anotó */
    int left_score;     /* marcador izquierdo tras el punto */
    int right_score;    /* marcador derecho tras el punto */
} HistoryPoint;

/* Una partida guardada con su identificación y puntos. */
typedef struct {
    char datetime[20];  /* fecha y hora "YYYY-MM-DD HH:MM:SS" */
    int mode;           /* 1 o 2 jugadores */
    char left_name[NAME_MAX_LEN + 1];
    char right_name[NAME_MAX_LEN + 1];
    int final_left;     /* marcador final izquierdo */
    int final_right;    /* marcador final derecho */

    HistoryPoint *points;   /* lista dinámica de puntos */
    int point_count;
    int point_cap;
} HistoryMatch;

/* Lista cargada desde el archivo. */
typedef struct {
    HistoryMatch *matches;
    int count;
    int cap;
} HistoryList;

/* Inicializa un registro de partida en curso con fecha/hora actuales. */
void history_match_start(HistoryMatch *m, const Game *g);

/* Añade un punto al registro de la partida en curso. */
void history_match_add_point(HistoryMatch *m, const PointLog *p);

/* Marca el marcador final desde el estado del juego. */
void history_match_finish(HistoryMatch *m, const Game *g);

/* Guarda la partida al final del archivo sin borrar las anteriores.
 * Devuelve 0 si tuvo éxito. */
int history_save(const HistoryMatch *m, const char *path);

/* Carga todas las partidas del archivo. Devuelve 0 si tuvo éxito
 * (un archivo inexistente se considera una lista vacía). */
int history_load(HistoryList *list, const char *path);

/* Libera la memoria de una lista cargada. */
void history_free(HistoryList *list);

/* Libera la memoria de una partida en curso. */
void history_match_free(HistoryMatch *m);

#endif
