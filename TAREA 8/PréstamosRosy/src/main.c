#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "client.h"
#include "loan.h"
#include "model.h"
#include "storage.h"
#include "util.h"
#include "vehicle.h"

static App *g_app = NULL;
static int g_save_on_exit = 0;

static void save_at_exit(void)
{
    if (g_save_on_exit && g_app != NULL) {
        storage_save(g_app);
    }
}

static void menu_vehiculos(App *app)
{
    for (;;) {
        int option;

        printf("\n--- VEHÍCULOS ---\n");
        printf("1. Agregar vehículo\n");
        printf("2. Listar vehículos\n");
        printf("3. Buscar vehículo\n");
        printf("4. Eliminar vehículo\n");
        printf("0. Volver\n");
        option = read_int("Opción: ", 0, 4);

        switch (option) {
        case 0:
            return;
        case 1:
            vehicle_add(app);
            break;
        case 2:
            vehicle_list(app);
            break;
        case 3:
            vehicle_search(app);
            break;
        case 4:
            vehicle_delete(app);
            break;
        }
        if (storage_save(app) != 0) {
            printf("Advertencia: no se pudieron guardar los datos.\n");
        }
    }
}

static void menu_clientes(App *app)
{
    for (;;) {
        int option;

        printf("\n--- CLIENTES ---\n");
        printf("1. Agregar cliente\n");
        printf("2. Listar clientes\n");
        printf("3. Buscar cliente\n");
        printf("4. Eliminar cliente\n");
        printf("0. Volver\n");
        option = read_int("Opción: ", 0, 4);

        switch (option) {
        case 0:
            return;
        case 1:
            client_add(app);
            break;
        case 2:
            client_list(app);
            break;
        case 3:
            client_search(app);
            break;
        case 4:
            client_delete(app);
            break;
        }
        if (storage_save(app) != 0) {
            printf("Advertencia: no se pudieron guardar los datos.\n");
        }
    }
}

static void menu_prestamos(App *app)
{
    for (;;) {
        int option;

        printf("\n--- PRÉSTAMOS ---\n");
        printf("1. Nuevo préstamo\n");
        printf("2. Listar préstamos\n");
        printf("3. Ver detalle de un préstamo\n");
        printf("4. Registrar abono a capital\n");
        printf("5. Eliminar préstamo\n");
        printf("0. Volver\n");
        option = read_int("Opción: ", 0, 5);

        switch (option) {
        case 0:
            return;
        case 1:
            loan_create(app);
            break;
        case 2:
            loan_list(app);
            break;
        case 3:
            loan_detail(app);
            break;
        case 4:
            loan_register_abono(app);
            break;
        case 5:
            loan_delete(app);
            break;
        }
        if (storage_save(app) != 0) {
            printf("Advertencia: no se pudieron guardar los datos.\n");
        }
    }
}

static void menu_pagos(App *app)
{
    for (;;) {
        int option;

        printf("\n--- PAGOS ---\n");
        printf("1. Registrar pago mensual (marcar cuota pagada)\n");
        printf("2. Anular último pago\n");
        printf("0. Volver\n");
        option = read_int("Opción: ", 0, 2);

        switch (option) {
        case 0:
            return;
        case 1:
            loan_mark_payment(app);
            break;
        case 2:
            loan_unmark_payment(app);
            break;
        }
        if (storage_save(app) != 0) {
            printf("Advertencia: no se pudieron guardar los datos.\n");
        }
    }
}

static void menu_reportes(App *app)
{
    for (;;) {
        int option;

        printf("\n--- REPORTES ---\n");
        printf("1. Estado de pago de un préstamo\n");
        printf("2. Cartera general\n");
        printf("0. Volver\n");
        option = read_int("Opción: ", 0, 2);

        switch (option) {
        case 0:
            return;
        case 1:
            loan_report(app);
            break;
        case 2:
            loan_portfolio(app);
            break;
        }
        if (storage_save(app) != 0) {
            printf("Advertencia: no se pudieron guardar los datos.\n");
        }
    }
}

int main(void)
{
    App app;
    int loaded;
    int option;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    app_init(&app);
    g_app = &app;
    loaded = storage_load(&app);
    if (loaded < 0) {
        printf("Error: no se pudieron leer los archivos de data/.\n");
        printf("Revise que los JSON sean válidos antes de continuar.\n");
        app_free(&app);
        return 1;
    }
    g_save_on_exit = 1;
    atexit(save_at_exit);

    printf("============================================\n");
    printf("            PRÉSTAMOS ROSY\n");
    printf("============================================\n");
    if (loaded == 0) {
        printf("Base de datos nueva. Comience registrando vehículos y clientes.\n");
    } else {
        printf("Datos cargados correctamente.\n");
    }

    for (;;) {
        printf("\n============ MENÚ PRINCIPAL ============\n");
        printf("1. Vehículos\n");
        printf("2. Clientes\n");
        printf("3. Préstamos\n");
        printf("4. Pagos\n");
        printf("5. Reportes\n");
        printf("0. Guardar y salir\n");
        printf("========================================\n");

        option = read_int("Opción: ", 0, 5);
        switch (option) {
        case 0:
            if (storage_save(&app) != 0) {
                printf("Error: no se pudieron guardar los datos.\n");
                g_save_on_exit = 0;
                app_free(&app);
                return 1;
            }
            printf("Datos guardados. ¡Hasta luego!\n");
            g_save_on_exit = 0;
            app_free(&app);
            return 0;
        case 1:
            menu_vehiculos(&app);
            break;
        case 2:
            menu_clientes(&app);
            break;
        case 3:
            menu_prestamos(&app);
            break;
        case 4:
            menu_pagos(&app);
            break;
        case 5:
            menu_reportes(&app);
            break;
        }

        if (storage_save(&app) != 0) {
            printf("Advertencia: no se pudieron guardar los datos.\n");
        }
    }
}
