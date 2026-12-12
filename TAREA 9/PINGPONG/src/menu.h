#ifndef MENU_H
#define MENU_H

#include "game.h"

/* Resultado del menú de inicio. */
typedef enum {
    MENU_ONE_PLAYER,    /* empezar partida de 1 jugador */
    MENU_TWO_PLAYERS,   /* empezar partida de 2 jugadores */
    MENU_HISTORY,       /* ver historial */
    MENU_QUIT           /* salir del juego */
} MenuChoice;

/* Ejecuta el menú de inicio y devuelve la elección. */
MenuChoice menu_run(void);

/* Pide un nombre (máx. 12 caracteres, no vacío). Devuelve 0 si se
 * canceló con q/ESC, 1 si se confirmó. */
int menu_ask_name(const char *title, char *out, int max_len);

/* Pide el esquema de teclas del jugador 1 en modo 1 jugador.
 * Devuelve 0 si se canceló. */
int menu_ask_keys(KeyScheme *scheme);

/* Ejecuta la pantalla de fin de partida.
 * Devuelve 1 para reiniciar o 0 para salir. */
int menu_game_over(const Game *g);

/* Muestra el historial de partidas guardadas. */
void menu_show_history(void);

#endif
