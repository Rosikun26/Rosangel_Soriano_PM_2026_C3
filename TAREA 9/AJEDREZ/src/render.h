#ifndef RENDER_H
#define RENDER_H

#include "game.h"

/* Inicializa colores y atributos de ncurses */
void render_init(void);

/* Dibuja el tablero, las piezas y la barra de estado */
void render_draw(const Game *game);

#endif
