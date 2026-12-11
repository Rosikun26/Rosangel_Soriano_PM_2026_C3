#ifndef COMBUSTIBLE_H
#define COMBUSTIBLE_H

#define MAX_COMBUSTIBLES 20
#define LARGO_NOMBRE_COMBUSTIBLE 32
#define ARCHIVO_COMBUSTIBLES "combustibles.dat"

/* Codigos de estado de las operaciones del modulo de combustibles. */
#define COMB_OK 0
#define COMB_ERROR_DATOS_INVALIDOS 1
#define COMB_ERROR_NOMBRE_DUPLICADO 2
#define COMB_ERROR_NO_EXISTE 3
#define COMB_ERROR_LLENO 4
#define COMB_ERROR_GUARDADO 5

typedef struct {
    int codigo;                              /* Interno e inmutable, unico. */
    char nombre[LARGO_NOMBRE_COMBUSTIBLE];   /* Nombre visible, unico. */
    double precioGalon;                      /* Precio por galon. */
} Combustible;

/* Carga los combustibles desde ARCHIVO_COMBUSTIBLES (ausente = cero registros). */
void combustible_cargar(void);

/* Crea un tipo de combustible. Si tiene exito, *codigoCreado recibe el codigo asignado. */
int combustible_crear(const char *nombre, double precioGalon, int *codigoCreado);

/* Edita nombre y precio de un tipo existente. El codigo nunca cambia. */
int combustible_editar(int codigo, const char *nombre, double precioGalon);

/* Borra un tipo por su codigo. El llamador debe impedir el borrado si esta en uso. */
int combustible_borrar(int codigo);

/* Busca por codigo interno o por nombre (normalizado). Devuelve NULL si no existe. */
const Combustible *combustible_buscar_por_codigo(int codigo);
const Combustible *combustible_buscar_por_nombre(const char *nombre);

int combustible_cantidad(void);

/* Devuelve el combustible en la posicion indice (0..cantidad-1) o NULL si esta fuera de rango. */
const Combustible *combustible_obtener(int indice);

#endif
