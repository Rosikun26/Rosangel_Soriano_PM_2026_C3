#include "model.h"

#include <stdlib.h>
#include <string.h>

#include "client.h"
#include "loan.h"
#include "vehicle.h"

void app_init(App *app)
{
    memset(app, 0, sizeof(*app));
    app->nextVehicleId = 1;
    app->nextClientId = 1;
    app->nextLoanId = 1;
    app->nextAbonoId = 1;
}

void app_free(App *app)
{
    vehicles_free_all(app->vehicles);
    clients_free_all(app->clients);
    loans_free_all(app->loans);
    app->vehicles = NULL;
    app->clients = NULL;
    app->loans = NULL;
}
