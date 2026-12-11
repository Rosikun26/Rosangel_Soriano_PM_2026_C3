#ifndef GUI_H
#define GUI_H

#include <windows.h>

/*
 * Interfaz grafica WinAPI del programa de costos de vehiculo.
 * Compilacion (desde la raiz del proyecto, con zig cc o gcc/MinGW):
 *   gcc -std=c11 -Wall -Wextra -pedantic -mwindows -o costos.exe ^
 *     main.c gui.c vehiculo.c combustible.c calculo.c ^
 *     -luser32 -lgdi32 -lcomctl32
 * (con zig cc, -mwindows no surte efecto: usar en su lugar
 *  '-Wl,--subsystem,windows', verificado en el PE resultante).
 */

/* Abre la ventana principal y corre el bucle de mensajes. Devuelve el codigo de salida. */
int gui_ejecutar(HINSTANCE hInstance, int nCmdShow);

#endif
