#ifndef RENDER_H
#define RENDER_H

#include "game.h"
#include "history.h"

/* Dibuja la cancha, las palas, la pelota, el marcador y los controles. */
void render_game(const Game *g);

/* Dibuja el menú de inicio resaltando la opción seleccionada. */
void render_menu(int selected, int option_count);

/* Dibuja el mensaje de pausa sobre la cancha. */
void render_pause(const Game *g);

/* Dibuja la pantalla de fin de partida con opciones. */
void render_game_over(const Game *g, int selected);

/* Dibuja la pantalla de entrada de nombre. */
void render_name_entry(const char *title, const char *name, int cursor_on);

/* Dibuja el historial de partidas desplazado desde offset. */
void render_history(const HistoryList *list, int offset);

/* Muestra un aviso cuando la terminal es demasiado pequeña. */
void render_too_small(int need_w, int need_h);

/* Comprueba el tamaño mínimo de la terminal. */
int render_fits(int need_w, int need_h);

#endif
