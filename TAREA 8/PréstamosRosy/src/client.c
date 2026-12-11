#include "client.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

Client *client_find(App *app, int id)
{
    Client *current;

    if (app == NULL) {
        return NULL;
    }
    current = app->clients;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int client_referenced(const App *app, int clientId)
{
    const Loan *loan = app->loans;

    while (loan != NULL) {
        if (loan->clientId == clientId) {
            return 1;
        }
        loan = loan->next;
    }
    return 0;
}

static void client_append(App *app, Client *client)
{
    Client **link = &app->clients;

    while (*link != NULL) {
        link = &(*link)->next;
    }
    client->next = NULL;
    *link = client;
}

void client_add(App *app)
{
    Client *client;
    char buffer[40];

    printf("\n--- NUEVO CLIENTE ---\n");
    client = (Client *)calloc(1, sizeof(Client));
    if (client == NULL) {
        printf("No hay memoria suficiente.\n");
        return;
    }

    read_required("Nombre completo: ", client->name, TEXT_LEN);
    read_required("Cédula: ", client->cedula, (int)sizeof(client->cedula));

    printf("Teléfono (opcional): ");
    fflush(stdout);
    read_line(buffer, (int)sizeof(buffer));
    snprintf(client->phone, sizeof(client->phone), "%s", buffer);

    client->id = app->nextClientId++;
    client_append(app, client);
    printf("Cliente #%d registrado correctamente.\n", client->id);
}

static void print_header(void)
{
    printf("\n%-5s %-32s %-18s %-16s\n", "ID", "NOMBRE", "CÉDULA", "TELÉFONO");
    printf("----------------------------------------------------------------------------------\n");
}

static void print_row(const Client *client)
{
    printf("%-5d %-32.32s %-18.18s %-16.16s\n",
           client->id, client->name, client->cedula, client->phone);
}

void client_list(const App *app)
{
    const Client *client = app->clients;

    if (client == NULL) {
        printf("\nNo hay clientes registrados.\n");
        return;
    }

    print_header();
    while (client != NULL) {
        print_row(client);
        client = client->next;
    }
}

void client_search(const App *app)
{
    const Client *client = app->clients;
    char text[TEXT_LEN];
    int found = 0;

    printf("\n--- BUSCAR CLIENTE ---\n");
    read_required("Texto a buscar (nombre, cédula o teléfono): ", text, TEXT_LEN);

    print_header();
    while (client != NULL) {
        if (str_icontains(client->name, text) ||
            str_icontains(client->cedula, text) ||
            str_icontains(client->phone, text)) {
            print_row(client);
            found++;
        }
        client = client->next;
    }
    if (!found) {
        printf("No se encontraron coincidencias.\n");
    }
}

void client_delete(App *app)
{
    Client *client;
    Client *previous = NULL;
    Client *current = app->clients;
    int id;

    printf("\n--- ELIMINAR CLIENTE ---\n");
    if (app->clients == NULL) {
        printf("No hay clientes registrados.\n");
        return;
    }

    client_list(app);
    id = read_int("ID del cliente a eliminar (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }

    client = client_find(app, id);
    if (client == NULL) {
        printf("No existe un cliente con ese ID.\n");
        return;
    }
    if (client_referenced(app, id)) {
        printf("No se puede eliminar: el cliente tiene préstamos asociados.\n");
        return;
    }

    while (current != NULL && current != client) {
        previous = current;
        current = current->next;
    }
    if (previous == NULL) {
        app->clients = client->next;
    } else {
        previous->next = client->next;
    }
    free(client);
    printf("Cliente eliminado.\n");
}

void clients_free_all(Client *client)
{
    while (client != NULL) {
        Client *next = client->next;
        free(client);
        client = next;
    }
}
