#include "storage.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cJSON.h"
#include "loan.h"
#include "util.h"

#ifdef _WIN32
#include <direct.h>
#define MAKE_DIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIR(path) mkdir(path, 0777)
#endif

#define DATA_DIR "data"
#define VEHICLES_FILE DATA_DIR "/vehicles.json"
#define CLIENTS_FILE DATA_DIR "/clients.json"
#define LOANS_FILE DATA_DIR "/loans.json"

static const cJSON *get_item(const cJSON *object, const char *key)
{
    return cJSON_GetObjectItemCaseSensitive(object, key);
}

static double get_number(const cJSON *object, const char *key, double fallback)
{
    const cJSON *item = get_item(object, key);

    if (cJSON_IsNumber(item)) {
        return item->valuedouble;
    }
    if (cJSON_IsBool(item)) {
        return item->valueint ? 1.0 : 0.0;
    }
    return fallback;
}

static int get_int(const cJSON *object, const char *key, int fallback)
{
    return (int)get_number(object, key, (double)fallback);
}

static void get_string(const cJSON *object, const char *key, char *out, size_t size)
{
    const cJSON *item = get_item(object, key);

    if (cJSON_IsString(item) && item->valuestring != NULL) {
        snprintf(out, size, "%s", item->valuestring);
    } else {
        out[0] = '\0';
    }
}

static char *read_file(const char *path)
{
    FILE *file;
    long size;
    size_t readBytes;
    char *buffer;

    file = fopen(path, "rb");
    if (file == NULL) {
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }
    size = ftell(file);
    if (size < 0) {
        fclose(file);
        return NULL;
    }
    rewind(file);

    buffer = (char *)malloc((size_t)size + 1);
    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }

    readBytes = fread(buffer, 1, (size_t)size, file);
    buffer[readBytes] = '\0';
    fclose(file);
    return buffer;
}

static int ensure_data_dir(void)
{
    if (MAKE_DIR(DATA_DIR) == 0) {
        return 0;
    }
    return errno == EEXIST ? 0 : -1;
}

/* ------------------------------------------------------------------ */
/* Carga                                                              */
/* ------------------------------------------------------------------ */

static void append_vehicle(App *app, Vehicle *vehicle)
{
    Vehicle **link = &app->vehicles;
    while (*link != NULL) {
        link = &(*link)->next;
    }
    *link = vehicle;
}

static void append_client(App *app, Client *client)
{
    Client **link = &app->clients;
    while (*link != NULL) {
        link = &(*link)->next;
    }
    *link = client;
}

static void append_loan(App *app, Loan *loan)
{
    Loan **link = &app->loans;
    while (*link != NULL) {
        link = &(*link)->next;
    }
    *link = loan;
}

static int load_vehicles(App *app, int *loadedAny)
{
    char *text;
    cJSON *root;
    const cJSON *item;
    int count = 0;

    text = read_file(VEHICLES_FILE);
    if (text == NULL) {
        return 0;
    }

    root = cJSON_Parse(text);
    free(text);
    if (!cJSON_IsArray(root)) {
        cJSON_Delete(root);
        return -1;
    }

    cJSON_ArrayForEach(item, root) {
        Vehicle *vehicle;

        if (!cJSON_IsObject(item)) {
            continue;
        }
        vehicle = (Vehicle *)calloc(1, sizeof(Vehicle));
        if (vehicle == NULL) {
            cJSON_Delete(root);
            return -1;
        }
        vehicle->id = get_int(item, "id", 0);
        if (vehicle->id <= 0) {
            free(vehicle);
            continue;
        }
        get_string(item, "brand", vehicle->brand, sizeof(vehicle->brand));
        get_string(item, "model", vehicle->model, sizeof(vehicle->model));
        vehicle->year = get_int(item, "year", 0);
        vehicle->price = get_number(item, "price", 0.0);
        append_vehicle(app, vehicle);
        count++;
    }

    cJSON_Delete(root);
    if (count > 0) {
        *loadedAny = 1;
    }
    return 0;
}

static int load_clients(App *app, int *loadedAny)
{
    char *text;
    cJSON *root;
    const cJSON *item;
    int count = 0;

    text = read_file(CLIENTS_FILE);
    if (text == NULL) {
        return 0;
    }

    root = cJSON_Parse(text);
    free(text);
    if (!cJSON_IsArray(root)) {
        cJSON_Delete(root);
        return -1;
    }

    cJSON_ArrayForEach(item, root) {
        Client *client;

        if (!cJSON_IsObject(item)) {
            continue;
        }
        client = (Client *)calloc(1, sizeof(Client));
        if (client == NULL) {
            cJSON_Delete(root);
            return -1;
        }
        client->id = get_int(item, "id", 0);
        if (client->id <= 0) {
            free(client);
            continue;
        }
        get_string(item, "name", client->name, sizeof(client->name));
        get_string(item, "cedula", client->cedula, sizeof(client->cedula));
        get_string(item, "phone", client->phone, sizeof(client->phone));
        append_client(app, client);
        count++;
    }

    cJSON_Delete(root);
    if (count > 0) {
        *loadedAny = 1;
    }
    return 0;
}

static int load_loans(App *app, int *loadedAny)
{
    char *text;
    cJSON *root;
    const cJSON *item;
    int count = 0;

    text = read_file(LOANS_FILE);
    if (text == NULL) {
        return 0;
    }

    root = cJSON_Parse(text);
    free(text);
    if (!cJSON_IsArray(root)) {
        cJSON_Delete(root);
        return -1;
    }

    cJSON_ArrayForEach(item, root) {
        Loan *loan;
        const cJSON *installments;
        const cJSON *abonos;
        const cJSON *entry;

        if (!cJSON_IsObject(item)) {
            continue;
        }

        loan = (Loan *)calloc(1, sizeof(Loan));
        if (loan == NULL) {
            cJSON_Delete(root);
            return -1;
        }

        loan->id = get_int(item, "id", 0);
        loan->clientId = get_int(item, "clientId", 0);
        loan->vehicleId = get_int(item, "vehicleId", 0);
        if (loan->id <= 0 || loan->clientId <= 0 || loan->vehicleId <= 0) {
            free(loan);
            continue;
        }
        loan->vehicleValue = get_number(item, "vehicleValue", 0.0);
        loan->downPayment = get_number(item, "downPayment", 0.0);
        loan->annualRate = get_number(item, "annualRate", 0.0);
        loan->months = get_int(item, "months", 0);
        get_string(item, "startDate", loan->startDate, sizeof(loan->startDate));
        loan->financedAmount = get_number(item, "financedAmount", 0.0);
        loan->monthlyPayment = get_number(item, "monthlyPayment", 0.0);
        loan->currentBalance = get_number(item, "currentBalance", loan->financedAmount);

        installments = get_item(item, "installments");
        if (cJSON_IsArray(installments)) {
            Installment *tail = NULL;

            cJSON_ArrayForEach(entry, installments) {
                Installment *installment;

                if (!cJSON_IsObject(entry)) {
                    continue;
                }
                installment = (Installment *)calloc(1, sizeof(Installment));
                if (installment == NULL) {
                    cJSON_Delete(root);
                    loan_free(loan);
                    return -1;
                }
                installment->number = get_int(entry, "number", 0);
                get_string(entry, "dueDate", installment->dueDate, sizeof(installment->dueDate));
                installment->interest = get_number(entry, "interest", 0.0);
                installment->principal = get_number(entry, "principal", 0.0);
                installment->amount = get_number(entry, "amount", 0.0);
                installment->balance = get_number(entry, "balance", 0.0);
                installment->paid = get_int(entry, "paid", 0);
                get_string(entry, "paidDate", installment->paidDate, sizeof(installment->paidDate));

                if (tail == NULL) {
                    loan->installments = installment;
                } else {
                    tail->next = installment;
                }
                tail = installment;
            }
        }

        abonos = get_item(item, "abonos");
        if (cJSON_IsArray(abonos)) {
            Abono *tail = NULL;

            cJSON_ArrayForEach(entry, abonos) {
                Abono *abono;

                if (!cJSON_IsObject(entry)) {
                    continue;
                }
                abono = (Abono *)calloc(1, sizeof(Abono));
                if (abono == NULL) {
                    cJSON_Delete(root);
                    loan_free(loan);
                    return -1;
                }
                abono->id = get_int(entry, "id", 0);
                get_string(entry, "date", abono->date, sizeof(abono->date));
                abono->amount = get_number(entry, "amount", 0.0);

                if (tail == NULL) {
                    loan->abonos = abono;
                } else {
                    tail->next = abono;
                }
                tail = abono;
            }
        }

        append_loan(app, loan);
        count++;
    }

    cJSON_Delete(root);
    if (count > 0) {
        *loadedAny = 1;
    }
    return 0;
}

static void update_counters(App *app)
{
    Vehicle *vehicle;
    Client *client;
    Loan *loan;
    int maxId;

    maxId = 0;
    for (vehicle = app->vehicles; vehicle != NULL; vehicle = vehicle->next) {
        if (vehicle->id > maxId) {
            maxId = vehicle->id;
        }
    }
    app->nextVehicleId = maxId + 1;

    maxId = 0;
    for (client = app->clients; client != NULL; client = client->next) {
        if (client->id > maxId) {
            maxId = client->id;
        }
    }
    app->nextClientId = maxId + 1;

    maxId = 0;
    app->nextAbonoId = 1;
    for (loan = app->loans; loan != NULL; loan = loan->next) {
        Abono *abono;
        if (loan->id > maxId) {
            maxId = loan->id;
        }
        for (abono = loan->abonos; abono != NULL; abono = abono->next) {
            if (abono->id >= app->nextAbonoId) {
                app->nextAbonoId = abono->id + 1;
            }
        }
    }
    app->nextLoanId = maxId + 1;
}

int storage_load(App *app)
{
    int loadedAny = 0;

    if (load_vehicles(app, &loadedAny) != 0) {
        return -1;
    }
    if (load_clients(app, &loadedAny) != 0) {
        return -1;
    }
    if (load_loans(app, &loadedAny) != 0) {
        return -1;
    }

    update_counters(app);
    return loadedAny;
}

/* ------------------------------------------------------------------ */
/* Guardado                                                           */
/* ------------------------------------------------------------------ */

static int write_json(const char *path, const cJSON *root)
{
    char *text;
    char tmpPath[512];
    FILE *file;
    int result = 0;

    text = cJSON_Print(root);
    if (text == NULL) {
        return -1;
    }

    snprintf(tmpPath, sizeof(tmpPath), "%s.tmp", path);
    file = fopen(tmpPath, "wb");
    if (file == NULL) {
        cJSON_free(text);
        return -1;
    }

    if (fputs(text, file) == EOF) {
        result = -1;
    }
    if (fclose(file) != 0) {
        result = -1;
    }
    cJSON_free(text);

    if (result != 0) {
        remove(tmpPath);
        return -1;
    }

    remove(path);
    if (rename(tmpPath, path) != 0) {
        remove(tmpPath);
        return -1;
    }
    return 0;
}

static int save_vehicles(const App *app)
{
    const Vehicle *vehicle = app->vehicles;
    cJSON *root = cJSON_CreateArray();
    int result;

    if (root == NULL) {
        return -1;
    }
    while (vehicle != NULL) {
        cJSON *item = cJSON_CreateObject();
        if (item == NULL) {
            cJSON_Delete(root);
            return -1;
        }
        cJSON_AddNumberToObject(item, "id", vehicle->id);
        cJSON_AddStringToObject(item, "brand", vehicle->brand);
        cJSON_AddStringToObject(item, "model", vehicle->model);
        cJSON_AddNumberToObject(item, "year", vehicle->year);
        cJSON_AddNumberToObject(item, "price", vehicle->price);
        cJSON_AddItemToArray(root, item);
        vehicle = vehicle->next;
    }

    result = write_json(VEHICLES_FILE, root);
    cJSON_Delete(root);
    return result;
}

static int save_clients(const App *app)
{
    const Client *client = app->clients;
    cJSON *root = cJSON_CreateArray();
    int result;

    if (root == NULL) {
        return -1;
    }
    while (client != NULL) {
        cJSON *item = cJSON_CreateObject();
        if (item == NULL) {
            cJSON_Delete(root);
            return -1;
        }
        cJSON_AddNumberToObject(item, "id", client->id);
        cJSON_AddStringToObject(item, "name", client->name);
        cJSON_AddStringToObject(item, "cedula", client->cedula);
        cJSON_AddStringToObject(item, "phone", client->phone);
        cJSON_AddItemToArray(root, item);
        client = client->next;
    }

    result = write_json(CLIENTS_FILE, root);
    cJSON_Delete(root);
    return result;
}

static int save_loans(const App *app)
{
    const Loan *loan = app->loans;
    cJSON *root = cJSON_CreateArray();
    int result;

    if (root == NULL) {
        return -1;
    }

    while (loan != NULL) {
        cJSON *item = cJSON_CreateObject();
        const Installment *installment;
        const Abono *abono;
        cJSON *installments;
        cJSON *abonos;

        if (item == NULL) {
            cJSON_Delete(root);
            return -1;
        }

        cJSON_AddNumberToObject(item, "id", loan->id);
        cJSON_AddNumberToObject(item, "clientId", loan->clientId);
        cJSON_AddNumberToObject(item, "vehicleId", loan->vehicleId);
        cJSON_AddNumberToObject(item, "vehicleValue", loan->vehicleValue);
        cJSON_AddNumberToObject(item, "downPayment", loan->downPayment);
        cJSON_AddNumberToObject(item, "annualRate", loan->annualRate);
        cJSON_AddNumberToObject(item, "months", loan->months);
        cJSON_AddStringToObject(item, "startDate", loan->startDate);
        cJSON_AddNumberToObject(item, "financedAmount", loan->financedAmount);
        cJSON_AddNumberToObject(item, "monthlyPayment", loan->monthlyPayment);
        cJSON_AddNumberToObject(item, "currentBalance", loan->currentBalance);

        installments = cJSON_CreateArray();
        if (installments == NULL) {
            cJSON_Delete(item);
            cJSON_Delete(root);
            return -1;
        }
        cJSON_AddItemToObject(item, "installments", installments);

        for (installment = loan->installments; installment != NULL; installment = installment->next) {
            cJSON *entry = cJSON_CreateObject();
            if (entry == NULL) {
                cJSON_Delete(root);
                return -1;
            }
            cJSON_AddNumberToObject(entry, "number", installment->number);
            cJSON_AddStringToObject(entry, "dueDate", installment->dueDate);
            cJSON_AddNumberToObject(entry, "interest", installment->interest);
            cJSON_AddNumberToObject(entry, "principal", installment->principal);
            cJSON_AddNumberToObject(entry, "amount", installment->amount);
            cJSON_AddNumberToObject(entry, "balance", installment->balance);
            cJSON_AddBoolToObject(entry, "paid", installment->paid ? 1 : 0);
            cJSON_AddStringToObject(entry, "paidDate", installment->paidDate);
            cJSON_AddItemToArray(installments, entry);
        }

        abonos = cJSON_CreateArray();
        if (abonos == NULL) {
            cJSON_Delete(root);
            return -1;
        }
        cJSON_AddItemToObject(item, "abonos", abonos);

        for (abono = loan->abonos; abono != NULL; abono = abono->next) {
            cJSON *entry = cJSON_CreateObject();
            if (entry == NULL) {
                cJSON_Delete(root);
                return -1;
            }
            cJSON_AddNumberToObject(entry, "id", abono->id);
            cJSON_AddStringToObject(entry, "date", abono->date);
            cJSON_AddNumberToObject(entry, "amount", abono->amount);
            cJSON_AddItemToArray(abonos, entry);
        }

        cJSON_AddItemToArray(root, item);
        loan = loan->next;
    }

    result = write_json(LOANS_FILE, root);
    cJSON_Delete(root);
    return result;
}

int storage_save(const App *app)
{
    if (ensure_data_dir() != 0) {
        return -1;
    }
    if (save_vehicles(app) != 0) {
        return -1;
    }
    if (save_clients(app) != 0) {
        return -1;
    }
    if (save_loans(app) != 0) {
        return -1;
    }
    return 0;
}
