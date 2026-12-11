#include "loan.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "client.h"
#include "util.h"
#include "vehicle.h"

double loan_monthly_payment(double principal, double monthlyRate, int months)
{
    double factor;

    if (principal <= 0.0 || months <= 0) {
        return 0.0;
    }
    if (monthlyRate <= 0.0) {
        return round2(principal / months);
    }

    factor = pow(1.0 + monthlyRate, (double)months);
    if (!isfinite(factor) || factor <= 1.0) {
        return 0.0;
    }
    return round2(principal * monthlyRate * factor / (factor - 1.0));
}

Loan *loan_find(App *app, int id)
{
    Loan *loan = app->loans;

    while (loan != NULL) {
        if (loan->id == id) {
            return loan;
        }
        loan = loan->next;
    }
    return NULL;
}

int loan_paid_count(const Loan *loan)
{
    const Installment *installment = loan->installments;
    int count = 0;

    while (installment != NULL) {
        if (!installment->paid) {
            break;
        }
        count++;
        installment = installment->next;
    }
    return count;
}

int loan_total_installments(const Loan *loan)
{
    const Installment *installment = loan->installments;
    int count = 0;

    while (installment != NULL) {
        count++;
        installment = installment->next;
    }
    return count;
}

int loan_is_finished(const Loan *loan)
{
    return loan->currentBalance <= 0.005;
}

static void loan_append(App *app, Loan *loan)
{
    Loan **link = &app->loans;

    while (*link != NULL) {
        link = &(*link)->next;
    }
    loan->next = NULL;
    *link = loan;
}

static void remove_installments_from(Loan *loan, int firstNumber)
{
    Installment *current = loan->installments;
    Installment *previous = NULL;

    while (current != NULL && current->number < firstNumber) {
        previous = current;
        current = current->next;
    }
    if (previous != NULL) {
        previous->next = NULL;
    } else {
        loan->installments = NULL;
    }

    while (current != NULL) {
        Installment *next = current->next;
        free(current);
        current = next;
    }
}

/* Genera cuotas desde startNumber. Si se llega a limit se liquida el saldo. */
static int build_schedule(Loan *loan, int startNumber, int limit)
{
    Installment *tail = loan->installments;
    double balance = loan->currentBalance;
    double rate = loan->annualRate / 12.0;
    double payment = loan->monthlyPayment;
    int number;

    while (tail != NULL && tail->next != NULL) {
        tail = tail->next;
    }

    for (number = startNumber; number <= limit && balance > 0.005; number++) {
        double interest = round2(balance * rate);
        double principal;
        double amount;
        double newBalance;
        Installment *installment;

        if (number == limit || balance + interest <= payment + 0.005) {
            principal = balance;
            amount = round2(principal + interest);
        } else {
            principal = round2(payment - interest);
            amount = payment;
        }

        if (principal <= 0.0) {
            return 0;
        }

        newBalance = round2(balance - principal);
        if (newBalance < 0.0) {
            newBalance = 0.0;
        }

        installment = (Installment *)calloc(1, sizeof(Installment));
        if (installment == NULL) {
            return 0;
        }
        installment->number = number;
        installment->interest = interest;
        installment->principal = round2(principal);
        installment->amount = amount;
        installment->balance = newBalance;
        installment->paid = 0;
        add_months(loan->startDate, number - 1, installment->dueDate);

        if (tail == NULL) {
            loan->installments = installment;
        } else {
            tail->next = installment;
        }
        tail = installment;
        balance = newBalance;
    }
    return 1;
}

static Installment *first_unpaid(Loan *loan)
{
    Installment *installment = loan->installments;

    while (installment != NULL && installment->paid) {
        installment = installment->next;
    }
    return installment;
}

static const char *client_name(App *app, int clientId, char *buf, size_t size)
{
    Client *client = client_find(app, clientId);

    if (client == NULL) {
        snprintf(buf, size, "(cliente eliminado)");
    } else {
        snprintf(buf, size, "%s", client->name);
    }
    return buf;
}

static const char *vehicle_name(App *app, int vehicleId, char *buf, size_t size)
{
    Vehicle *vehicle = vehicle_find(app, vehicleId);

    if (vehicle == NULL) {
        snprintf(buf, size, "(vehículo eliminado)");
    } else {
        snprintf(buf, size, "%.40s %.40s %d", vehicle->brand, vehicle->model, vehicle->year);
    }
    return buf;
}

static double loan_total_interest(const Loan *loan)
{
    const Installment *installment = loan->installments;
    double total = 0.0;

    while (installment != NULL) {
        total += installment->interest;
        installment = installment->next;
    }
    return round2(total);
}

static double loan_total_scheduled(const Loan *loan)
{
    const Installment *installment = loan->installments;
    double total = 0.0;

    while (installment != NULL) {
        total += installment->amount;
        installment = installment->next;
    }
    return round2(total);
}

static double loan_total_abonos(const Loan *loan)
{
    const Abono *abono = loan->abonos;
    double total = 0.0;

    while (abono != NULL) {
        total += abono->amount;
        abono = abono->next;
    }
    return round2(total);
}

static double loan_paid_amount(const Loan *loan)
{
    const Installment *installment = loan->installments;
    double total = 0.0;

    while (installment != NULL) {
        if (installment->paid) {
            total += installment->amount;
        }
        installment = installment->next;
    }
    return round2(total);
}

static void print_installments(const Loan *loan)
{
    const Installment *installment = loan->installments;
    char amount[64];
    char interest[64];
    char principal[64];
    char balance[64];

    printf("%-4s %-12s %18s %18s %18s %18s  %s\n",
           "#", "VENCE", "CUOTA", "INTERÉS", "CAPITAL", "SALDO", "ESTADO");
    printf("--------------------------------------------------------------------------------------------------------------\n");

    while (installment != NULL) {
        format_money(installment->amount, amount, sizeof(amount));
        format_money(installment->interest, interest, sizeof(interest));
        format_money(installment->principal, principal, sizeof(principal));
        format_money(installment->balance, balance, sizeof(balance));

        printf("%-4d %-12s %18s %18s %18s %18s  %s\n",
               installment->number,
               installment->dueDate,
               amount,
               interest,
               principal,
               balance,
               installment->paid ? "PAGADA" : "PENDIENTE");

        installment = installment->next;
    }
    printf("--------------------------------------------------------------------------------------------------------------\n");
}

static void print_loan_detail(App *app, Loan *loan)
{
    char clientBuf[TEXT_LEN];
    char vehicleBuf[TEXT_LEN];
    char money[64];
    char rate[32];
    int paid = loan_paid_count(loan);
    int total = loan_total_installments(loan);
    double abonos = loan_total_abonos(loan);

    printf("\n============================================================\n");
    printf("PRÉSTAMO #%d\n", loan->id);
    printf("Cliente:   %s (ID %d)\n", client_name(app, loan->clientId, clientBuf, sizeof(clientBuf)), loan->clientId);
    printf("Vehículo:  %s (ID %d)\n", vehicle_name(app, loan->vehicleId, vehicleBuf, sizeof(vehicleBuf)), loan->vehicleId);
    format_money(loan->vehicleValue, money, sizeof(money));
    printf("Valor del vehículo: %s\n", money);
    format_money(loan->downPayment, money, sizeof(money));
    printf("Avance:              %s\n", money);
    format_money(loan->financedAmount, money, sizeof(money));
    printf("Monto financiado:    %s\n", money);
    snprintf(rate, sizeof(rate), "%.2f%% (mensual %.4f%%)",
             loan->annualRate * 100.0, loan->annualRate / 12.0 * 100.0);
    printf("Tasa de interés:     %s\n", rate);
    format_money(loan->monthlyPayment, money, sizeof(money));
    printf("Plazo original:      %d meses | Cuota fija: %s\n", loan->months, money);
    printf("Fecha de inicio:     %s\n", loan->startDate);
    printf("Estado:              %s\n", loan_is_finished(loan) ? "FINALIZADO" : "ACTIVO");
    printf("============================================================\n");

    if (loan->installments == NULL) {
        printf("No hay cuotas generadas.\n");
    } else {
        print_installments(loan);
    }

    format_money(loan->currentBalance, money, sizeof(money));
    printf("Cuotas pagadas:          %d de %d\n", paid, total);
    printf("Saldo pendiente:         %s\n", money);
    format_money(loan_total_interest(loan), money, sizeof(money));
    printf("Interés total proyectado: %s\n", money);
    format_money(loan->downPayment + loan_paid_amount(loan) + abonos, money, sizeof(money));
    printf("Total pagado hasta hoy:  %s\n", money);

    if (loan->abonos != NULL) {
        const Abono *abono = loan->abonos;
        format_money(abonos, money, sizeof(money));
        printf("\nAbonos a capital: %s\n", money);
        while (abono != NULL) {
            format_money(abono->amount, money, sizeof(money));
            printf("  Abono #%-3d %s  %s\n", abono->id, abono->date, money);
            abono = abono->next;
        }
    }
    printf("============================================================\n");
}

void loan_create(App *app)
{
    Loan *loan;
    Client *client;
    Vehicle *vehicle;
    char money[64];
    int clientId;
    int vehicleId;
    double rateMonthly;
    double totalInterest;
    double totalScheduled;
    char answer[16];

    printf("\n--- NUEVO PRÉSTAMO ---\n");

    if (app->clients == NULL) {
        printf("Primero debe registrar al menos un cliente.\n");
        return;
    }
    if (app->vehicles == NULL) {
        printf("Primero debe registrar al menos un vehículo.\n");
        return;
    }

    client_list(app);
    clientId = read_int("ID del cliente (0 = cancelar): ", 0, 1000000000);
    if (clientId == 0) {
        return;
    }
    client = client_find(app, clientId);
    if (client == NULL) {
        printf("No existe un cliente con ese ID.\n");
        return;
    }

    vehicle_list(app);
    vehicleId = read_int("ID del vehículo (0 = cancelar): ", 0, 1000000000);
    if (vehicleId == 0) {
        return;
    }
    vehicle = vehicle_find(app, vehicleId);
    if (vehicle == NULL) {
        printf("No existe un vehículo con ese ID.\n");
        return;
    }

    format_money(vehicle->price, money, sizeof(money));
    printf("\nCliente: %s\n", client->name);
    printf("Vehículo: %s %s %d | Precio: %s\n",
           vehicle->brand, vehicle->model, vehicle->year, money);

    loan = (Loan *)calloc(1, sizeof(Loan));
    if (loan == NULL) {
        printf("No hay memoria suficiente.\n");
        return;
    }

    loan->clientId = clientId;
    loan->vehicleId = vehicleId;
    loan->vehicleValue = vehicle->price;

    loan->downPayment = round2(read_double("Avance entregado (RD$) [0 = sin avance]: ",
                                           0.0, vehicle->price - 0.01));
    loan->financedAmount = round2(vehicle->price - loan->downPayment);
    if (loan->financedAmount <= 0.0) {
        printf("El avance cubre el valor completo; no hay nada que financiar.\n");
        free(loan);
        return;
    }

    loan->annualRate = read_double("Interés anual (%) [ej. 18]: ", 0.0, 100.0) / 100.0;
    loan->months = read_int("Plazo en meses: ", 1, 600);
    read_date("Fecha de inicio (AAAA-MM-DD) [Enter = hoy]: ", loan->startDate, 1);

    rateMonthly = loan->annualRate / 12.0;
    loan->monthlyPayment = loan_monthly_payment(loan->financedAmount, rateMonthly, loan->months);
    if (loan->monthlyPayment <= 0.0) {
        printf("No se pudo calcular la cuota con esos datos.\n");
        free(loan);
        return;
    }
    if (loan->monthlyPayment <= loan->financedAmount * rateMonthly) {
        printf("La cuota no cubre los intereses; revise la tasa y el plazo.\n");
        free(loan);
        return;
    }

    loan->currentBalance = loan->financedAmount;
    if (!build_schedule(loan, 1, loan->months)) {
        printf("No se pudo generar el cronograma de pagos.\n");
        loan_free(loan);
        return;
    }

    totalScheduled = loan_total_scheduled(loan);
    totalInterest = loan_total_interest(loan);

    printf("\n--- RESUMEN DEL PRÉSTAMO ---\n");
    format_money(loan->financedAmount, money, sizeof(money));
    printf("Monto financiado:      %s\n", money);
    format_money(loan->monthlyPayment, money, sizeof(money));
    printf("Cuota fija mensual:    %s\n", money);
    format_money(totalScheduled, money, sizeof(money));
    printf("Total en cuotas:       %s\n", money);
    format_money(totalInterest, money, sizeof(money));
    printf("Interés total:         %s\n", money);
    format_money(loan->downPayment + totalScheduled, money, sizeof(money));
    printf("Total a pagar:         %s (avance + cuotas)\n", money);
    printf("Tasa mensual:          %.4f%%\n", rateMonthly * 100.0);

    printf("\n¿Registrar el préstamo? (S/N): ");
    fflush(stdout);
    read_line(answer, (int)sizeof(answer));
    if (answer[0] != 's' && answer[0] != 'S') {
        printf("Préstamo cancelado.\n");
        loan_free(loan);
        return;
    }

    loan->id = app->nextLoanId++;
    loan_append(app, loan);
    printf("Préstamo #%d registrado. Cuota mensual: ", loan->id);
    format_money(loan->monthlyPayment, money, sizeof(money));
    printf("%s\n", money);
}

void loan_list(App *app)
{
    Loan *loan = app->loans;
    char clientBuf[TEXT_LEN];
    char vehicleBuf[TEXT_LEN];
    char payment[64];
    char balance[64];

    if (loan == NULL) {
        printf("\nNo hay préstamos registrados.\n");
        return;
    }

    printf("\n%-5s %-24s %-24s %16s %16s %-10s\n",
           "ID", "CLIENTE", "VEHÍCULO", "CUOTA", "SALDO", "ESTADO");
    printf("--------------------------------------------------------------------------------------------------------\n");
    while (loan != NULL) {
        format_money(loan->monthlyPayment, payment, sizeof(payment));
        format_money(loan->currentBalance, balance, sizeof(balance));
        printf("%-5d %-24.24s %-24.24s %16s %16s %-10s\n",
               loan->id,
               client_name(app, loan->clientId, clientBuf, sizeof(clientBuf)),
               vehicle_name(app, loan->vehicleId, vehicleBuf, sizeof(vehicleBuf)),
               payment,
               balance,
               loan_is_finished(loan) ? "FINALIZADO" : "ACTIVO");
        loan = loan->next;
    }
}

void loan_detail(App *app)
{
    int id;
    Loan *loan;

    printf("\n--- DETALLE DE PRÉSTAMO ---\n");
    if (app->loans == NULL) {
        printf("No hay préstamos registrados.\n");
        return;
    }

    loan_list(app);
    id = read_int("ID del préstamo (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }
    loan = loan_find(app, id);
    if (loan == NULL) {
        printf("No existe un préstamo con ese ID.\n");
        return;
    }
    print_loan_detail(app, loan);
}

static void mark_next_payment(Loan *loan)
{
    Installment *installment;
    char date[DATE_LEN];
    char money[64];
    char answer[16];

    installment = first_unpaid(loan);
    if (installment == NULL) {
        printf("El préstamo no tiene cuotas pendientes.\n");
        return;
    }

    format_money(installment->amount, money, sizeof(money));
    printf("\nPróxima cuota: #%d | Vence: %s | Monto: %s\n",
           installment->number, installment->dueDate, money);
    format_money(installment->interest, money, sizeof(money));
    printf("Interés: %s | ", money);
    format_money(installment->principal, money, sizeof(money));
    printf("Capital: %s\n", money);

    read_date("Fecha de pago (AAAA-MM-DD) [Enter = hoy]: ", date, 1);
    printf("¿Confirmar el pago de la cuota #%d? (S/N): ", installment->number);
    fflush(stdout);
    read_line(answer, (int)sizeof(answer));
    if (answer[0] != 's' && answer[0] != 'S') {
        printf("Pago cancelado.\n");
        return;
    }

    installment->paid = 1;
    strcpy(installment->paidDate, date);
    loan->currentBalance = round2(loan->currentBalance - installment->principal);
    if (loan->currentBalance < 0.0) {
        loan->currentBalance = 0.0;
    }

    format_money(loan->currentBalance, money, sizeof(money));
    printf("Cuota #%d pagada. Saldo pendiente: %s\n", installment->number, money);
    if (loan_is_finished(loan)) {
        printf("El préstamo quedó FINALIZADO.\n");
    }
}

static void unmark_last_payment(Loan *loan)
{
    int number;
    Installment *installment;
    Installment *lastPaid = NULL;
    char money[64];
    char answer[16];

    installment = loan->installments;
    while (installment != NULL) {
        if (installment->paid) {
            lastPaid = installment;
        }
        installment = installment->next;
    }
    if (lastPaid == NULL) {
        printf("Este préstamo no tiene pagos registrados.\n");
        return;
    }

    format_money(lastPaid->amount, money, sizeof(money));
    printf("\nSe anulará la cuota #%d (%s) con fecha %s.\n",
           lastPaid->number, money, lastPaid->paidDate);
    printf("¿Confirma la anulación? (S/N): ");
    fflush(stdout);
    read_line(answer, (int)sizeof(answer));
    if (answer[0] != 's' && answer[0] != 'S') {
        printf("Anulación cancelada.\n");
        return;
    }

    lastPaid->paid = 0;
    lastPaid->paidDate[0] = '\0';
    loan->currentBalance = round2(loan->currentBalance + lastPaid->principal);
    number = lastPaid->number;

    /* Se regenera desde esta cuota para mantener el cronograma coherente,
       especialmente si antes se registraron abonos a capital. */
    remove_installments_from(loan, number);
    if (!build_schedule(loan, number, number + 600)) {
        printf("Pago anulado, pero no se pudo recalcular el cronograma.\n");
        return;
    }

    format_money(loan->currentBalance, money, sizeof(money));
    printf("Pago anulado. Saldo pendiente: %s\n", money);
}

void loan_report(App *app)
{
    int id;
    Loan *loan;

    printf("\n--- ESTADO DE PAGO ---\n");
    if (app->loans == NULL) {
        printf("No hay préstamos registrados.\n");
        return;
    }

    loan_list(app);
    id = read_int("ID del préstamo (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }
    loan = loan_find(app, id);
    if (loan == NULL) {
        printf("No existe un préstamo con ese ID.\n");
        return;
    }
    print_loan_detail(app, loan);

    /* Desde el propio reporte se pueden marcar o anular las cuotas. */
    for (;;) {
        int action;

        printf("\n--- GESTIONAR PAGOS DEL PRÉSTAMO #%d ---\n", loan->id);
        printf("1. Marcar la próxima cuota como pagada\n");
        printf("2. Anular el último pago\n");
        printf("0. Volver al menú\n");
        action = read_int("Opción: ", 0, 2);

        if (action == 0) {
            return;
        }
        if (action == 1) {
            mark_next_payment(loan);
        } else {
            unmark_last_payment(loan);
        }
        print_loan_detail(app, loan);
    }
}

void loan_register_abono(App *app)
{
    int id;
    int paid;
    Loan *loan;
    Abono *abono;
    double balance;
    double amount;
    char date[DATE_LEN];
    char money[64];
    char answer[16];

    printf("\n--- REGISTRAR ABONO A CAPITAL ---\n");
    if (app->loans == NULL) {
        printf("No hay préstamos registrados.\n");
        return;
    }

    loan_list(app);
    id = read_int("ID del préstamo (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }
    loan = loan_find(app, id);
    if (loan == NULL) {
        printf("No existe un préstamo con ese ID.\n");
        return;
    }
    if (loan_is_finished(loan)) {
        printf("El préstamo ya está liquidado.\n");
        return;
    }

    balance = loan->currentBalance;
    format_money(balance, money, sizeof(money));
    printf("Saldo pendiente actual: %s\n", money);

    amount = round2(read_double("Monto del abono a capital (RD$): ", 0.01, balance));
    read_date("Fecha del abono (AAAA-MM-DD) [Enter = hoy]: ", date, 1);

    format_money(amount, money, sizeof(money));
    printf("\nAbono: %s | Fecha: %s\n", money, date);
    format_money(round2(balance - amount), money, sizeof(money));
    printf("Nuevo saldo: %s\n", amount >= balance - 0.005 ? "RD$ 0.00" : money);

    printf("¿Registrar el abono? (S/N): ");
    fflush(stdout);
    read_line(answer, (int)sizeof(answer));
    if (answer[0] != 's' && answer[0] != 'S') {
        printf("Abono cancelado.\n");
        return;
    }

    abono = (Abono *)calloc(1, sizeof(Abono));
    if (abono == NULL) {
        printf("No hay memoria suficiente.\n");
        return;
    }
    abono->id = app->nextAbonoId++;
    abono->amount = amount;
    strcpy(abono->date, date);
    abono->next = loan->abonos;
    loan->abonos = abono;

    if (amount >= balance - 0.005) {
        loan->currentBalance = 0.0;
        paid = loan_paid_count(loan);
        remove_installments_from(loan, paid + 1);
        printf("Abono registrado. El préstamo quedó LIQUIDADO.\n");
        return;
    }

    loan->currentBalance = round2(balance - amount);
    paid = loan_paid_count(loan);
    remove_installments_from(loan, paid + 1);
    if (!build_schedule(loan, paid + 1, paid + 600)) {
        printf("El abono se registró, pero no se pudo recalcular el cronograma.\n");
        return;
    }

    format_money(loan->currentBalance, money, sizeof(money));
    printf("Abono registrado. Nuevo saldo: %s\n", money);
    printf("Cuotas restantes: %d\n", loan_total_installments(loan) - paid);
}

void loan_mark_payment(App *app)
{
    int id;
    Loan *loan;

    printf("\n--- REGISTRAR PAGO MENSUAL ---\n");
    if (app->loans == NULL) {
        printf("No hay préstamos registrados.\n");
        return;
    }

    loan_list(app);
    id = read_int("ID del préstamo (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }
    loan = loan_find(app, id);
    if (loan == NULL) {
        printf("No existe un préstamo con ese ID.\n");
        return;
    }

    mark_next_payment(loan);
}

void loan_unmark_payment(App *app)
{
    int id;
    Loan *loan;

    printf("\n--- ANULAR ÚLTIMO PAGO ---\n");
    if (app->loans == NULL) {
        printf("No hay préstamos registrados.\n");
        return;
    }

    loan_list(app);
    id = read_int("ID del préstamo (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }
    loan = loan_find(app, id);
    if (loan == NULL) {
        printf("No existe un préstamo con ese ID.\n");
        return;
    }

    unmark_last_payment(loan);
}

void loan_delete(App *app)
{
    int id;
    Loan *loan;
    Loan *previous = NULL;
    Loan *current = app->loans;
    char answer[16];

    printf("\n--- ELIMINAR PRÉSTAMO ---\n");
    if (app->loans == NULL) {
        printf("No hay préstamos registrados.\n");
        return;
    }

    loan_list(app);
    id = read_int("ID del préstamo a eliminar (0 = cancelar): ", 0, 1000000000);
    if (id == 0) {
        return;
    }
    loan = loan_find(app, id);
    if (loan == NULL) {
        printf("No existe un préstamo con ese ID.\n");
        return;
    }

    printf("¿Eliminar el préstamo #%d y todo su historial? (S/N): ", id);
    fflush(stdout);
    read_line(answer, (int)sizeof(answer));
    if (answer[0] != 's' && answer[0] != 'S') {
        printf("Eliminación cancelada.\n");
        return;
    }

    while (current != NULL && current != loan) {
        previous = current;
        current = current->next;
    }
    if (previous == NULL) {
        app->loans = loan->next;
    } else {
        previous->next = loan->next;
    }
    loan_free(loan);
    printf("Préstamo eliminado.\n");
}

void loan_portfolio(App *app)
{
    Loan *loan = app->loans;
    int count = 0;
    int active = 0;
    int finished = 0;
    double financed = 0.0;
    double pending = 0.0;
    double interest = 0.0;
    double collected = 0.0;
    char money[64];

    while (loan != NULL) {
        count++;
        if (loan_is_finished(loan)) {
            finished++;
        } else {
            active++;
        }
        financed += loan->financedAmount;
        pending += loan->currentBalance;
        interest += loan_total_interest(loan);
        collected += loan->downPayment + loan_paid_amount(loan) + loan_total_abonos(loan);
        loan = loan->next;
    }

    printf("\n================ CARTERA GENERAL ================\n");
    printf("Préstamos: %d (activos %d, finalizados %d)\n", count, active, finished);
    format_money(financed, money, sizeof(money));
    printf("Capital financiado:   %s\n", money);
    format_money(pending, money, sizeof(money));
    printf("Capital pendiente:    %s\n", money);
    format_money(interest, money, sizeof(money));
    printf("Interés proyectado:   %s\n", money);
    format_money(collected, money, sizeof(money));
    printf("Cobrado hasta hoy:    %s\n", money);
    printf("=================================================\n");

    if (count > 0) {
        loan_list(app);
    }
}

void loan_free(Loan *loan)
{
    Installment *installment;
    Abono *abono;

    if (loan == NULL) {
        return;
    }

    installment = loan->installments;
    while (installment != NULL) {
        Installment *next = installment->next;
        free(installment);
        installment = next;
    }

    abono = loan->abonos;
    while (abono != NULL) {
        Abono *next = abono->next;
        free(abono);
        abono = next;
    }

    free(loan);
}

void loans_free_all(Loan *loan)
{
    while (loan != NULL) {
        Loan *next = loan->next;
        loan_free(loan);
        loan = next;
    }
}
