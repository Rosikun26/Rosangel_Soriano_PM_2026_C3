#ifndef LOAN_H
#define LOAN_H

#include "model.h"

/* Cuota fija del sistema francés. monthlyRate es la tasa mensual en fracción. */
double loan_monthly_payment(double principal, double monthlyRate, int months);

Loan *loan_find(App *app, int id);
int loan_paid_count(const Loan *loan);
int loan_total_installments(const Loan *loan);
int loan_is_finished(const Loan *loan);

void loan_create(App *app);
void loan_list(App *app);
void loan_detail(App *app);
void loan_report(App *app);
void loan_register_abono(App *app);
void loan_mark_payment(App *app);
void loan_unmark_payment(App *app);
void loan_delete(App *app);
void loan_portfolio(App *app);

void loan_free(Loan *loan);
void loans_free_all(Loan *loan);

#endif
