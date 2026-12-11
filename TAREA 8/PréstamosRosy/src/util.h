#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

/* Redondea a dos decimales (centavos). */
double round2(double value);

/* Escribe en buf un monto con separador de miles y dos decimales.
   Ejemplo: 1234567.891 -> "RD$ 1,234,567.89". */
void format_money(double value, char *buf, size_t size);

/* Escribe en buf solo el número con separador de miles. */
void format_number(double value, char *buf, size_t size);

/* Lee una línea de stdin sin el salto de línea. */
void read_line(char *buf, int size);

/* Lee texto obligatorio (repite hasta que no esté vacío). */
void read_required(const char *prompt, char *buf, int size);

/* Lee un entero dentro de [min, max]. */
int read_int(const char *prompt, int min, int max);

/* Lee un decimal dentro de [min, max]. Acepta coma o punto. */
double read_double(const char *prompt, double min, double max);

/* Lee una fecha YYYY-MM-DD. Si allow_empty y se presiona Enter,
   devuelve la fecha de hoy. Devuelve 1 si la fecha quedó válida. */
int read_date(const char *prompt, char *out, int allow_empty);

/* Valida formato y calendario de una fecha YYYY-MM-DD. */
int date_valid(const char *date);

/* Suma meses a una fecha, ajustando el día al último del mes. */
void add_months(const char *date, int months, char *out);

/* Fecha actual en formato YYYY-MM-DD. */
void today(char *out);

/* Búsqueda de subcadena sin distinguir mayúsculas. */
int str_icontains(const char *haystack, const char *needle);

/* Pausa hasta que el usuario presione Enter. */
void pause_console(void);

/* Limpia la pantalla (Windows / otros). */
void clear_screen(void);

#endif
