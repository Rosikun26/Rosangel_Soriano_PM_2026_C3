#ifndef GAME_H
#define GAME_H

#include "board.h"

/* Estado completo de la partida */
typedef struct {
    Board board;         /* Tablero con las piezas */
    Color turn;          /* Color al que le toca mover */
    int cursor_row;      /* Fila del cursor */
    int cursor_col;      /* Columna del cursor */
    int selected;        /* 1 si hay una pieza seleccionada */
    int sel_row;         /* Fila de la pieza seleccionada */
    int sel_col;         /* Columna de la pieza seleccionada */
    int reachable[BOARD_SIZE][BOARD_SIZE]; /* Casillas alcanzables de la pieza seleccionada */
    int running;         /* 0 cuando el jugador pide salir */
    const char *message; /* Mensaje de estado para la barra inferior */
} Game;

/* Prepara una partida nueva */
void game_init(Game *game);

/* Mueve el cursor intentando desplazarse delta_row/delta_col */
void game_move_cursor(Game *game, int delta_row, int delta_col);

/* Tecla Enter: selecciona una pieza o mueve la pieza seleccionada */
void game_confirm(Game *game);

/* Tecla Esc: cancela la seleccion actual */
void game_cancel(Game *game);

#endif
