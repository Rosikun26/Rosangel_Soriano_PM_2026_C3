#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "combustible.h"

static Combustible combustibles[MAX_COMBUSTIBLES];
static int cantidadCombustibles;

/* Copia recortando espacios extremos. El resultado siempre queda terminado en '\0'. */
static void recortar(const char *origen, char *destino, int capacidad)
{
    int inicio = 0;
    int fin;
    int i;

    if (origen == NULL || destino == NULL || capacidad <= 0) {
        return;
    }
    while (origen[inicio] != '\0' && isspace((unsigned char)origen[inicio])) {
        inicio++;
    }
    fin = (int)strlen(origen);
    while (fin > inicio && isspace((unsigned char)origen[fin - 1])) {
        fin--;
    }
    for (i = 0; i < fin - inicio && i < capacidad - 1; i++) {
        destino[i] = origen[inicio + i];
    }
    destino[i] = '\0';
}

/* Copia normalizada para comparar: recortada y en mayusculas. */
static void normalizar(const char *origen, char *destino, int capacidad)
{
    int i;

    recortar(origen, destino, capacidad);
    for (i = 0; destino[i] != '\0'; i++) {
        destino[i] = (char)toupper((unsigned char)destino[i]);
    }
}

static int nombresIguales(const char *a, const char *b)
{
    char na[LARGO_NOMBRE_COMBUSTIBLE];
    char nb[LARGO_NOMBRE_COMBUSTIBLE];

    if (a == NULL || b == NULL) {
        return 0;
    }
    normalizar(a, na, sizeof(na));
    normalizar(b, nb, sizeof(nb));
    return strcmp(na, nb) == 0;
}

static int indicePorCodigo(int codigo)
{
    int i;

    for (i = 0; i < cantidadCombustibles; i++) {
        if (combustibles[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

static int guardar(void)
{
    FILE *archivo = fopen(ARCHIVO_COMBUSTIBLES, "wb");
    size_t escritos;

    if (archivo == NULL) {
        return COMB_ERROR_GUARDADO;
    }
    escritos = fwrite(combustibles, sizeof(Combustible), (size_t)cantidadCombustibles, archivo);
    fclose(archivo);
    return (escritos == (size_t)cantidadCombustibles) ? COMB_OK : COMB_ERROR_GUARDADO;
}

void combustible_cargar(void)
{
    FILE *archivo;
    int i;

    cantidadCombustibles = 0;
    archivo = fopen(ARCHIVO_COMBUSTIBLES, "rb");
    if (archivo == NULL) {
        return;
    }
    for (i = 0; i < MAX_COMBUSTIBLES; i++) {
        if (fread(&combustibles[i], sizeof(Combustible), 1, archivo) != 1) {
            break;
        }
        combustibles[i].nombre[LARGO_NOMBRE_COMBUSTIBLE - 1] = '\0';
        cantidadCombustibles++;
    }
    fclose(archivo);
}

int combustible_crear(const char *nombre, double precioGalon, int *codigoCreado)
{
    Combustible nuevo;
    char nombreNormalizado[LARGO_NOMBRE_COMBUSTIBLE];
    int i;
    int mayorCodigo = 0;

    if (nombre == NULL || precioGalon <= 0.0) {
        return COMB_ERROR_DATOS_INVALIDOS;
    }
    if (cantidadCombustibles >= MAX_COMBUSTIBLES) {
        return COMB_ERROR_LLENO;
    }
    normalizar(nombre, nombreNormalizado, sizeof(nombreNormalizado));
    if (nombreNormalizado[0] == '\0') {
        return COMB_ERROR_DATOS_INVALIDOS;
    }
    for (i = 0; i < cantidadCombustibles; i++) {
        if (combustibles[i].codigo > mayorCodigo) {
            mayorCodigo = combustibles[i].codigo;
        }
        if (nombresIguales(nombre, combustibles[i].nombre)) {
            return COMB_ERROR_NOMBRE_DUPLICADO;
        }
    }

    memset(&nuevo, 0, sizeof(nuevo));
    nuevo.codigo = mayorCodigo + 1;
    recortar(nombre, nuevo.nombre, sizeof(nuevo.nombre));
    nuevo.precioGalon = precioGalon;

    combustibles[cantidadCombustibles] = nuevo;
    cantidadCombustibles++;
    if (guardar() != COMB_OK) {
        cantidadCombustibles--;
        return COMB_ERROR_GUARDADO;
    }
    if (codigoCreado != NULL) {
        *codigoCreado = nuevo.codigo;
    }
    return COMB_OK;
}

int combustible_editar(int codigo, const char *nombre, double precioGalon)
{
    Combustible respaldo;
    char nombreNormalizado[LARGO_NOMBRE_COMBUSTIBLE];
    int indice;
    int i;

    if (nombre == NULL || precioGalon <= 0.0) {
        return COMB_ERROR_DATOS_INVALIDOS;
    }
    normalizar(nombre, nombreNormalizado, sizeof(nombreNormalizado));
    if (nombreNormalizado[0] == '\0') {
        return COMB_ERROR_DATOS_INVALIDOS;
    }
    indice = indicePorCodigo(codigo);
    if (indice < 0) {
        return COMB_ERROR_NO_EXISTE;
    }
    for (i = 0; i < cantidadCombustibles; i++) {
        if (i != indice && nombresIguales(nombre, combustibles[i].nombre)) {
            return COMB_ERROR_NOMBRE_DUPLICADO;
        }
    }

    respaldo = combustibles[indice];
    recortar(nombre, combustibles[indice].nombre, sizeof(combustibles[indice].nombre));
    combustibles[indice].precioGalon = precioGalon;
    if (guardar() != COMB_OK) {
        combustibles[indice] = respaldo;
        return COMB_ERROR_GUARDADO;
    }
    return COMB_OK;
}

int combustible_borrar(int codigo)
{
    Combustible respaldo[MAX_COMBUSTIBLES];
    int cantidadRespaldo = cantidadCombustibles;
    int indice;
    int i;

    indice = indicePorCodigo(codigo);
    if (indice < 0) {
        return COMB_ERROR_NO_EXISTE;
    }
    memcpy(respaldo, combustibles, sizeof(Combustible) * (size_t)cantidadCombustibles);
    for (i = indice; i < cantidadCombustibles - 1; i++) {
        combustibles[i] = combustibles[i + 1];
    }
    cantidadCombustibles--;
    if (guardar() != COMB_OK) {
        memcpy(combustibles, respaldo, sizeof(Combustible) * (size_t)cantidadRespaldo);
        cantidadCombustibles = cantidadRespaldo;
        return COMB_ERROR_GUARDADO;
    }
    return COMB_OK;
}

const Combustible *combustible_buscar_por_codigo(int codigo)
{
    int indice = indicePorCodigo(codigo);

    return (indice >= 0) ? &combustibles[indice] : NULL;
}

const Combustible *combustible_buscar_por_nombre(const char *nombre)
{
    int i;

    if (nombre == NULL) {
        return NULL;
    }
    for (i = 0; i < cantidadCombustibles; i++) {
        if (nombresIguales(nombre, combustibles[i].nombre)) {
            return &combustibles[i];
        }
    }
    return NULL;
}

int combustible_cantidad(void)
{
    return cantidadCombustibles;
}

const Combustible *combustible_obtener(int indice)
{
    if (indice < 0 || indice >= cantidadCombustibles) {
        return NULL;
    }
    return &combustibles[indice];
}
