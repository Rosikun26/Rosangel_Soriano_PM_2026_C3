#include "util.h"

#include "model.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int g_input_eof = 0;

double round2(double value)
{
    return round(value * 100.0) / 100.0;
}

static void format_with_commas(double value, char *buf, size_t size)
{
    char digits[64];
    char out[64];
    int negative = 0;
    long long cents;
    long long whole;
    int dec;
    size_t len;
    size_t pos = 0;
    int i;

    if (value < 0) {
        negative = 1;
        value = -value;
    }

    cents = (long long)llround(value * 100.0);
    whole = cents / 100;
    dec = (int)(cents % 100);

    snprintf(digits, sizeof(digits), "%lld", whole);
    len = strlen(digits);

    if (negative) {
        out[pos++] = '-';
    }

    for (i = 0; i < (int)len; i++) {
        if (i > 0 && (len - (size_t)i) % 3 == 0) {
            out[pos++] = ',';
        }
        out[pos++] = digits[i];
    }
    out[pos] = '\0';

    snprintf(buf, size, "%s.%02d", out, dec);
}

void format_number(double value, char *buf, size_t size)
{
    format_with_commas(value, buf, size);
}

void format_money(double value, char *buf, size_t size)
{
    char number[64];
    format_with_commas(value, number, sizeof(number));
    snprintf(buf, size, "RD$ %s", number);
}

void read_line(char *buf, int size)
{
    size_t len;

    if (size <= 0) {
        return;
    }
    if (fgets(buf, size, stdin) == NULL) {
        g_input_eof = 1;
        buf[0] = '\0';
        return;
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n' && !feof(stdin)) {
        int ch;
        /* Descartar el resto de una línea demasiado larga. */
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* nada */
        }
    }

    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
}

void read_required(const char *prompt, char *buf, int size)
{
    for (;;) {
        if (g_input_eof) {
            printf("\nEntrada finalizada. Cerrando el programa.\n");
            exit(0);
        }
        printf("%s", prompt);
        fflush(stdout);
        read_line(buf, size);
        if (buf[0] != '\0') {
            return;
        }
        printf("  Este dato es obligatorio.\n");
    }
}

int read_int(const char *prompt, int min, int max)
{
    char buf[64];
    char *end;
    long value;

    for (;;) {
        if (g_input_eof) {
            printf("\nEntrada finalizada. Cerrando el programa.\n");
            exit(0);
        }
        printf("%s", prompt);
        fflush(stdout);
        read_line(buf, (int)sizeof(buf));

        if (buf[0] == '\0') {
            printf("  Escriba un número entre %d y %d.\n", min, max);
            continue;
        }

        errno = 0;
        value = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (errno == 0 && *end == '\0' && value >= min && value <= max) {
            return (int)value;
        }
        printf("  Valor inválido. Debe ser un entero entre %d y %d.\n", min, max);
    }
}

double read_double(const char *prompt, double min, double max)
{
    char buf[64];
    char *end;
    char *p;
    double value;

    for (;;) {
        if (g_input_eof) {
            printf("\nEntrada finalizada. Cerrando el programa.\n");
            exit(0);
        }
        printf("%s", prompt);
        fflush(stdout);
        read_line(buf, (int)sizeof(buf));

        if (buf[0] == '\0') {
            printf("  Escriba un número entre %.2f y %.2f.\n", min, max);
            continue;
        }

        /* Aceptar coma decimal: 18,5 -> 18.5 */
        for (p = buf; *p != '\0'; p++) {
            if (*p == ',') {
                *p = '.';
            }
        }

        errno = 0;
        value = strtod(buf, &end);
        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (errno == 0 && *end == '\0' && value >= min && value <= max) {
            return value;
        }
        printf("  Valor inválido. Debe ser un número entre %.2f y %.2f.\n", min, max);
    }
}

static int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int days_in_month(int year, int month)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days[month - 1];
}

int date_valid(const char *date)
{
    int year, month, day;
    int consumed = 0;

    if (date == NULL) {
        return 0;
    }
    if (sscanf(date, "%4d-%2d-%2d%n", &year, &month, &day, &consumed) != 3) {
        return 0;
    }
    /* %n: comprobar que no sobren caracteres. */
    if (consumed != (int)strlen(date)) {
        return 0;
    }
    if (year < 1950 || year > 2200 || month < 1 || month > 12) {
        return 0;
    }
    if (day < 1 || day > days_in_month(year, month)) {
        return 0;
    }
    return 1;
}

void today(char *out)
{
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    if (tm_info == NULL) {
        strcpy(out, "2000-01-01");
        return;
    }
    strftime(out, DATE_LEN, "%Y-%m-%d", tm_info);
}

int read_date(const char *prompt, char *out, int allow_empty)
{
    char buf[64];

    for (;;) {
        if (g_input_eof) {
            printf("\nEntrada finalizada. Cerrando el programa.\n");
            exit(0);
        }
        printf("%s", prompt);
        fflush(stdout);
        read_line(buf, (int)sizeof(buf));

        if (buf[0] == '\0' && allow_empty) {
            today(out);
            return 1;
        }
        if (date_valid(buf)) {
            strcpy(out, buf);
            return 1;
        }
        printf("  Fecha inválida. Use el formato AAAA-MM-DD (ejemplo: 2026-12-11).\n");
    }
}

void add_months(const char *date, int months, char *out)
{
    int year = 2000, month = 1, day = 1;
    int total;
    int dim;
    char buffer[32];

    sscanf(date, "%d-%d-%d", &year, &month, &day);

    total = (year * 12 + (month - 1)) + months;
    year = total / 12;
    month = total % 12 + 1;
    if (month < 1) {
        month += 12;
        year -= 1;
    }

    dim = days_in_month(year, month);
    if (day > dim) {
        day = dim;
    }
    snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", year, month, day);
    snprintf(out, DATE_LEN, "%.10s", buffer);
}

static int lower(int c)
{
    return tolower((unsigned char)c);
}

int str_icontains(const char *haystack, const char *needle)
{
    size_t hlen, nlen, i, j;

    if (needle == NULL || needle[0] == '\0') {
        return 1;
    }
    if (haystack == NULL) {
        return 0;
    }

    hlen = strlen(haystack);
    nlen = strlen(needle);
    if (nlen > hlen) {
        return 0;
    }

    for (i = 0; i + nlen <= hlen; i++) {
        for (j = 0; j < nlen; j++) {
            if (lower(haystack[i + j]) != lower(needle[j])) {
                break;
            }
        }
        if (j == nlen) {
            return 1;
        }
    }
    return 0;
}

void pause_console(void)
{
    char buf[8];
    printf("\nPresione Enter para continuar...");
    fflush(stdout);
    read_line(buf, (int)sizeof(buf));
}

void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
