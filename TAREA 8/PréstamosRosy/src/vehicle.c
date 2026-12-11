#include "vehicle.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

Vehicle *vehicle_find(App *app, int id)
{
    Vehicle *current;

    if (app == NULL) {
        return NULL;
    }
    current = app->vehicles;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int vehicle_referenced(const App *app, int vehicleId)
{
    const Loan *loan = app->loans;

    while (loan != NULL) {
        if (loan->vehicleId == vehicleId) {
            return 1;
        }
        loan = loan->next;
    }
    return 0;
}

static void vehicle_append(App *app, Vehicle *vehicle)
{
    Vehicle **link = &app->vehicles;

    while (*link != NULL) {
        link = &(*link)->next;
    }
    vehicle->next = NULL;
    *link = vehicle;
}

void vehicle_add(App *app)
{
    Vehicle *vehicle;
    int currentYear;
    char dateToday[DATE_LEN];

    printf("\n--- NUEVO VEHÍCULO ---\n");
    vehicle = (Vehicle *)calloc(1, sizeof(Vehicle));
    if (vehicle == NULL) {
        printf("No hay memoria suficiente.\n");
        return;
    }

    read_required("Marca: ", vehicle->brand, TEXT_LEN);
    read_required("Modelo: ", vehicle->model, TEXT_LEN);

    today(dateToday);
    currentYear = atoi(dateToday) + 1;
    vehicle->year = read_int("Año: ", 1950, currentYear);
    vehicle->price = read_double("Precio (RD$): ", 1.0, 1000000000.0);
    vehicle->id = app->nextVehicleId++;

    vehicle_append(app, vehicle);
    printf("Vehículo #%d registrado correctamente.\n", vehicle->id);
}

static void print_header(void)
{
    printf("\n%-5s %-18s %-24s %-6s %18s\n", "ID", "MARCA", "MODELO", "AÑO", "PRECIO");
    printf("----------------------------------------------------------------------------------\n");
}

static void print_row(const Vehicle *vehicle)
{
    char price[64];
    format_money(vehicle->price, price, sizeof(price));
    printf("%-5d %-18.18s %-24.24s %-6d %18s\n",
           vehicle->id, vehicle->brand, vehicle->model, vehicle->year, price);
}

void vehicle_list(const App *app)
{
    const Vehicle *vehicle = app->vehicles;

    if (vehicle == NULL) {
        printf("\nNo hay vehículos registrados.\n");
        return;
    }

    print_header();
    while (vehicle != NULL) {
        print_row(vehicle);
        vehicle = vehicle->next;
    }
}

void vehicle_search(const App *app)
{
    const Vehicle *vehicle = app->vehicles;
    char text[TEXT_LEN];
    int found = 0;

    printf("\n--- BUSCAR VEHÍCULO ---\n");
    read_required("Texto a buscar (marca o modelo): ", text, TEXT_LEN);

    print_header();
    while (vehicle != NULL) {
        if (str_icontains(vehicle->brand, text) || str_icontains(vehicle->model, text)) {
            print_row(vehicle);
            found++;
        }
        vehicle = vehicle->next;
    }
    if (!found) {
        printf("No se encontraron coincidencias.\n");
    }
}

void vehicle_delete(App *app)
{
    Vehicle *vehicle;
    Vehicle *previous = NULL;
    Vehicle *current = app->vehicles;
    int id;

    printf("\n--- ELIMINAR VEHÍCULO ---\n");
    if (app->vehicles == NULL) {
        printf("No hay vehículos registrados.\n");
        return;
    }

    vehicle_list(app);
    id = read_int("ID del vehículo a eliminar (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }

    vehicle = vehicle_find(app, id);
    if (vehicle == NULL) {
        printf("No existe un vehículo con ese ID.\n");
        return;
    }
    if (vehicle_referenced(app, id)) {
        printf("No se puede eliminar: el vehículo tiene préstamos asociados.\n");
        return;
    }

    while (current != NULL && current != vehicle) {
        previous = current;
        current = current->next;
    }
    if (previous == NULL) {
        app->vehicles = vehicle->next;
    } else {
        previous->next = vehicle->next;
    }
    free(vehicle);
    printf("Vehículo eliminado.\n");
}

void vehicles_free_all(Vehicle *vehicle)
{
    while (vehicle != NULL) {
        Vehicle *next = vehicle->next;
        free(vehicle);
        vehicle = next;
    }
}
