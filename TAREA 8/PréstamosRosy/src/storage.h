#ifndef STORAGE_H
#define STORAGE_H

#include "model.h"

/* Carga vehículos, clientes y préstamos desde la carpeta data/.
   Devuelve 1 si cargó datos, 0 si es una base nueva y -1 si hubo error. */
int storage_load(App *app);

/* Guarda todo en data/. Devuelve 0 si todo salió bien. */
int storage_save(const App *app);

#endif
