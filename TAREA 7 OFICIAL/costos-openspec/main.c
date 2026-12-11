#include <windows.h>
#include <string.h>

#include "combustible.h"
#include "gui.h"
#include "vehiculo.h"

/* Fija el directorio de trabajo a la carpeta del .exe para que los .dat
   se carguen junto al ejecutable aunque se abra desde un acceso directo. */
static void fijarDirectorioEjecutable(void)
{
    char ruta[MAX_PATH];
    DWORD longitud;
    char *separador;

    longitud = GetModuleFileNameA(NULL, ruta, MAX_PATH);
    if (longitud == 0 || longitud >= MAX_PATH) {
        return;
    }
    separador = strrchr(ruta, '\\');
    if (separador != NULL) {
        *separador = '\0';
        SetCurrentDirectoryA(ruta);
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    (void)hPrevInstance;
    (void)lpCmdLine;

    fijarDirectorioEjecutable();
    combustible_cargar();
    vehiculo_cargar();
    return gui_ejecutar(hInstance, nCmdShow);
}
