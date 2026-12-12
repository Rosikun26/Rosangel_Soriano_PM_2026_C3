#include "history.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Copia una cadena en un buffer fijo garantizando terminación. */
static void copy_str(char *dst, size_t cap, const char *src)
{
    size_t i = 0;
    for (; src[i] != '\0' && i + 1 < cap; i++) {
        /* Sustituye caracteres de control por espacios para que el
         * archivo de historial siga siendo una línea por campo. */
        unsigned char c = (unsigned char)src[i];
        dst[i] = (c < 32 || c == 127) ? ' ' : (char)c;
    }
    dst[i] = '\0';
}

/* Reserva espacio para un punto más en la partida. */
static int ensure_point_cap(HistoryMatch *m)
{
    if (m->point_count < m->point_cap) {
        return 0;
    }
    int ncap = m->point_cap == 0 ? 16 : m->point_cap * 2;
    HistoryPoint *np = realloc(m->points, ncap * sizeof(*np));
    if (np == NULL) {
        return -1;
    }
    m->points = np;
    m->point_cap = ncap;
    return 0;
}

/* Reserva espacio para una partida más en la lista. */
static int ensure_match_cap(HistoryList *l)
{
    if (l->count < l->cap) {
        return 0;
    }
    int ncap = l->cap == 0 ? 8 : l->cap * 2;
    HistoryMatch *nm = realloc(l->matches, ncap * sizeof(*nm));
    if (nm == NULL) {
        return -1;
    }
    l->matches = nm;
    l->cap = ncap;
    return 0;
}

void history_match_start(HistoryMatch *m, const Game *g)
{
    memset(m, 0, sizeof(*m));

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(m->datetime, sizeof(m->datetime), "%Y-%m-%d %H:%M:%S", tm);

    m->mode = (g->mode == MODE_ONE_PLAYER) ? 1 : 2;
    copy_str(m->left_name, sizeof(m->left_name), g->left_name);
    copy_str(m->right_name, sizeof(m->right_name), g->right_name);
}

void history_match_add_point(HistoryMatch *m, const PointLog *p)
{
    if (ensure_point_cap(m) != 0) {
        return;
    }
    HistoryPoint *hp = &m->points[m->point_count++];
    hp->number = p->number;
    copy_str(hp->scorer, sizeof(hp->scorer), p->scorer_name);
    hp->left_score = p->left_score;
    hp->right_score = p->right_score;
}

void history_match_finish(HistoryMatch *m, const Game *g)
{
    m->final_left = g->left.score;
    m->final_right = g->right.score;
}

int history_save(const HistoryMatch *m, const char *path)
{
    FILE *f = fopen(path, "a");
    if (f == NULL) {
        return -1;
    }

    /* Cada partida es un bloque autocontenido; se añade al final para
     * no borrar las anteriores. */
    fprintf(f, "MATCH\n");
    fprintf(f, "DATE %s\n", m->datetime);
    fprintf(f, "MODE %d\n", m->mode);
    fprintf(f, "LEFT %s\n", m->left_name);
    fprintf(f, "RIGHT %s\n", m->right_name);
    fprintf(f, "FINAL %d %d\n", m->final_left, m->final_right);
    for (int i = 0; i < m->point_count; i++) {
        const HistoryPoint *p = &m->points[i];
        fprintf(f, "POINT %d %d %d %s\n", p->number,
                p->left_score, p->right_score, p->scorer);
    }
    fprintf(f, "END\n");

    int ok = (fclose(f) == 0);
    return ok ? 0 : -1;
}

/* Procesa una línea "POINT <n> <izq> <der> <nombre>". */
static void parse_point(HistoryMatch *m, const char *rest)
{
    HistoryPoint hp;
    memset(&hp, 0, sizeof(hp));
    int n = sscanf(rest, "%d %d %d %12[^\n]",
                   &hp.number, &hp.left_score, &hp.right_score, hp.scorer);
    if (n < 3) {
        return;
    }
    if (ensure_point_cap(m) != 0) {
        return;
    }
    m->points[m->point_count++] = hp;
}

int history_load(HistoryList *list, const char *path)
{
    memset(list, 0, sizeof(*list));

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        return errno == ENOENT ? 0 : -1;
    }

    char line[256];
    HistoryMatch cur;
    int in_match = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "MATCH") == 0) {
            memset(&cur, 0, sizeof(cur));
            in_match = 1;
        } else if (!in_match) {
            continue;
        } else if (strncmp(line, "DATE ", 5) == 0) {
            copy_str(cur.datetime, sizeof(cur.datetime), line + 5);
        } else if (strncmp(line, "MODE ", 5) == 0) {
            cur.mode = atoi(line + 5);
        } else if (strncmp(line, "LEFT ", 5) == 0) {
            copy_str(cur.left_name, sizeof(cur.left_name), line + 5);
        } else if (strncmp(line, "RIGHT ", 6) == 0) {
            copy_str(cur.right_name, sizeof(cur.right_name), line + 6);
        } else if (strncmp(line, "FINAL ", 6) == 0) {
            sscanf(line + 6, "%d %d", &cur.final_left, &cur.final_right);
        } else if (strncmp(line, "POINT ", 6) == 0) {
            parse_point(&cur, line + 6);
        } else if (strcmp(line, "END") == 0) {
            if (ensure_match_cap(list) == 0) {
                list->matches[list->count++] = cur;
            } else {
                history_match_free(&cur);
            }
            in_match = 0;
        }
    }

    /* Si el archivo terminó a media partida, se descarta el bloque. */
    if (in_match) {
        history_match_free(&cur);
    }

    fclose(f);
    return 0;
}

void history_free(HistoryList *list)
{
    for (int i = 0; i < list->count; i++) {
        history_match_free(&list->matches[i]);
    }
    free(list->matches);
    memset(list, 0, sizeof(*list));
}

void history_match_free(HistoryMatch *m)
{
    free(m->points);
    memset(m, 0, sizeof(*m));
}
