#ifndef CLIENT_H
#define CLIENT_H

#include "model.h"

Client *client_find(App *app, int id);
void client_add(App *app);
void client_list(const App *app);
void client_search(const App *app);
void client_delete(App *app);
int client_referenced(const App *app, int clientId);
void clients_free_all(Client *client);

#endif
