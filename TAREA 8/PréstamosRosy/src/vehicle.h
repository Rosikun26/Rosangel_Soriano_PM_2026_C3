#ifndef VEHICLE_H
#define VEHICLE_H

#include "model.h"

Vehicle *vehicle_find(App *app, int id);
void vehicle_add(App *app);
void vehicle_list(const App *app);
void vehicle_search(const App *app);
void vehicle_delete(App *app);
int vehicle_referenced(const App *app, int vehicleId);
void vehicles_free_all(Vehicle *vehicle);

#endif
