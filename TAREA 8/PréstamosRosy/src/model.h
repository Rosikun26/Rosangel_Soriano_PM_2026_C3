#ifndef MODEL_H
#define MODEL_H

#define TEXT_LEN 120
#define DATE_LEN 11

/* Vehículo en venta o financiado. Lista simplemente enlazada. */
typedef struct Vehicle {
    int id;
    char brand[TEXT_LEN];
    char model[TEXT_LEN];
    int year;
    double price;
    struct Vehicle *next;
} Vehicle;

/* Cliente del negocio. Lista simplemente enlazada. */
typedef struct Client {
    int id;
    char name[TEXT_LEN];
    char cedula[40];
    char phone[40];
    struct Client *next;
} Client;

/* Cuota mensual del cronograma francés. */
typedef struct Installment {
    int number;              /* número de cuota: 1..n */
    char dueDate[DATE_LEN];  /* fecha de vencimiento YYYY-MM-DD */
    double interest;         /* interés del mes = saldo * tasa mensual */
    double principal;        /* abono a capital = cuota - interés */
    double amount;           /* valor de la cuota (interés + capital) */
    double balance;          /* saldo de capital después de la cuota */
    int paid;                /* 1 = pagada, 0 = pendiente */
    char paidDate[DATE_LEN]; /* fecha en que se pagó */
    struct Installment *next;
} Installment;

/* Abono extraordinario a capital (no es una cuota del cronograma). */
typedef struct Abono {
    int id;
    char date[DATE_LEN];
    double amount;
    struct Abono *next;
} Abono;

/* Préstamo de un vehículo a un cliente. */
typedef struct Loan {
    int id;
    int clientId;
    int vehicleId;
    double vehicleValue;    /* precio del vehículo al momento del préstamo */
    double downPayment;     /* avance entregado por el cliente */
    double annualRate;      /* tasa nominal anual en fracción: 0.18 = 18% */
    int months;             /* plazo original en meses */
    char startDate[DATE_LEN];
    double financedAmount;  /* vehículo - avance */
    double monthlyPayment;  /* cuota fija calculada */
    double currentBalance;  /* capital pendiente en este momento */
    Installment *installments;
    Abono *abonos;
    struct Loan *next;
} Loan;

/* Estado global de la aplicación. */
typedef struct {
    Vehicle *vehicles;
    Client *clients;
    Loan *loans;
    int nextVehicleId;
    int nextClientId;
    int nextLoanId;
    int nextAbonoId;
} App;

void app_init(App *app);
void app_free(App *app);

#endif
