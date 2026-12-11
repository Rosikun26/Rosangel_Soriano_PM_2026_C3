#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "vehiculo.h"

static Vehiculo vehiculos[MAX_VEHICULOS];
static int cantidadVehiculos;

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

static void normalizar(const char *origen, char *destino, int capacidad)
{
    int i;

    recortar(origen, destino, capacidad);
    for (i = 0; destino[i] != '\0'; i++) {
        destino[i] = (char)toupper((unsigned char)destino[i]);
    }
}

static int placasIguales(const char *a, const char *b)
{
    char na[LARGO_PLACA];
    char nb[LARGO_PLACA];

    if (a == NULL || b == NULL) {
        return 0;
    }
    normalizar(a, na, sizeof(na));
    normalizar(b, nb, sizeof(nb));
    return strcmp(na, nb) == 0;
}

static int indicePorPlaca(const char *placa)
{
    int i;

    if (placa == NULL) {
        return -1;
    }
    for (i = 0; i < cantidadVehiculos; i++) {
        if (placasIguales(placa, vehiculos[i].placa)) {
            return i;
        }
    }
    return -1;
}

static int guardar(void)
{
    FILE *archivo = fopen(ARCHIVO_VEHICULOS, "wb");
    size_t escritos;

    if (archivo == NULL) {
        return VEH_ERROR_GUARDADO;
    }
    escritos = fwrite(vehiculos, sizeof(Vehiculo), (size_t)cantidadVehiculos, archivo);
    fclose(archivo);
    return (escritos == (size_t)cantidadVehiculos) ? VEH_OK : VEH_ERROR_GUARDADO;
}

/* Valida todos los rangos del dominio y la unicidad de la placa,
   excluyendo al vehiculo de indiceExcluido (-1 = ninguno, al crear). */
static int validarDatos(const Vehiculo *v, int indiceExcluido)
{
    char placaNormalizada[LARGO_PLACA];
    int i;

    if (v == NULL) {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    normalizar(v->placa, placaNormalizada, sizeof(placaNormalizada));
    if (placaNormalizada[0] == '\0') {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    if (v->anio <= 0 || v->codigoCombustible <= 0) {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    if (v->rendimientoCiudad <= 0.0 || v->rendimientoCarretera <= 0.0) {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    if (v->kmAnualesEsperados <= 0.0 || v->aniosVidaUtil <= 0) {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    if (v->seguroAnual < 0.0 || v->matriculaImpuestosAnual < 0.0 ||
        v->precioCompra < 0.0 || v->valorResidual < 0.0 ||
        v->limpiezaMensual < 0.0 || v->mantenimientoKm < 0.0 ||
        v->imprevistosAnual < 0.0 || v->neumaticosKm < 0.0 ||
        v->mantenimientoPesado100k < 0.0) {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    if (v->precioCompra < v->valorResidual) {
        return VEH_ERROR_DATOS_INVALIDOS;
    }
    for (i = 0; i < cantidadVehiculos; i++) {
        if (i != indiceExcluido && placasIguales(v->placa, vehiculos[i].placa)) {
            return VEH_ERROR_PLACA_DUPLICADA;
        }
    }
    return VEH_OK;
}

static void prepararTextos(Vehiculo *v)
{
    recortar(v->placa, v->placa, sizeof(v->placa));
    recortar(v->marca, v->marca, sizeof(v->marca));
    recortar(v->modelo, v->modelo, sizeof(v->modelo));
}

void vehiculo_cargar(void)
{
    FILE *archivo;
    int i;

    cantidadVehiculos = 0;
    archivo = fopen(ARCHIVO_VEHICULOS, "rb");
    if (archivo == NULL) {
        return;
    }
    for (i = 0; i < MAX_VEHICULOS; i++) {
        if (fread(&vehiculos[i], sizeof(Vehiculo), 1, archivo) != 1) {
            break;
        }
        vehiculos[i].placa[LARGO_PLACA - 1] = '\0';
        vehiculos[i].marca[LARGO_MARCA - 1] = '\0';
        vehiculos[i].modelo[LARGO_MODELO - 1] = '\0';
        cantidadVehiculos++;
    }
    fclose(archivo);
}

int vehiculo_crear(const Vehiculo *nuevo)
{
    Vehiculo copia;
    int estado;

    if (cantidadVehiculos >= MAX_VEHICULOS) {
        return VEH_ERROR_LLENO;
    }
    estado = validarDatos(nuevo, -1);
    if (estado != VEH_OK) {
        return estado;
    }
    copia = *nuevo;
    prepararTextos(&copia);

    vehiculos[cantidadVehiculos] = copia;
    cantidadVehiculos++;
    if (guardar() != VEH_OK) {
        cantidadVehiculos--;
        return VEH_ERROR_GUARDADO;
    }
    return VEH_OK;
}

int vehiculo_editar(const char *placaActual, const Vehiculo *nuevosDatos)
{
    Vehiculo respaldo;
    Vehiculo copia;
    int indice;
    int estado;

    indice = indicePorPlaca(placaActual);
    if (indice < 0) {
        return VEH_ERROR_NO_EXISTE;
    }
    estado = validarDatos(nuevosDatos, indice);
    if (estado != VEH_OK) {
        return estado;
    }
    copia = *nuevosDatos;
    prepararTextos(&copia);

    respaldo = vehiculos[indice];
    vehiculos[indice] = copia;
    if (guardar() != VEH_OK) {
        vehiculos[indice] = respaldo;
        return VEH_ERROR_GUARDADO;
    }
    return VEH_OK;
}

int vehiculo_borrar(const char *placa)
{
    Vehiculo respaldo[MAX_VEHICULOS];
    int cantidadRespaldo = cantidadVehiculos;
    int indice;
    int i;

    indice = indicePorPlaca(placa);
    if (indice < 0) {
        return VEH_ERROR_NO_EXISTE;
    }
    memcpy(respaldo, vehiculos, sizeof(Vehiculo) * (size_t)cantidadVehiculos);
    for (i = indice; i < cantidadVehiculos - 1; i++) {
        vehiculos[i] = vehiculos[i + 1];
    }
    cantidadVehiculos--;
    if (guardar() != VEH_OK) {
        memcpy(vehiculos, respaldo, sizeof(Vehiculo) * (size_t)cantidadRespaldo);
        cantidadVehiculos = cantidadRespaldo;
        return VEH_ERROR_GUARDADO;
    }
    return VEH_OK;
}

const Vehiculo *vehiculo_buscar(const char *placa)
{
    int indice = indicePorPlaca(placa);

    return (indice >= 0) ? &vehiculos[indice] : NULL;
}

int vehiculo_cantidad(void)
{
    return cantidadVehiculos;
}

const Vehiculo *vehiculo_obtener(int indice)
{
    if (indice < 0 || indice >= cantidadVehiculos) {
        return NULL;
    }
    return &vehiculos[indice];
}

int vehiculo_usa_combustible(int codigoCombustible)
{
    int i;

    for (i = 0; i < cantidadVehiculos; i++) {
        if (vehiculos[i].codigoCombustible == codigoCombustible) {
            return 1;
        }
    }
    return 0;
}
