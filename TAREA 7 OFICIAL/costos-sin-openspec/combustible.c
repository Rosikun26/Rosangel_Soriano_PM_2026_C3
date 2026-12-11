#include "combustible.h"

#include <stdio.h>
#include <string.h>

int cargarCombustibles(Combustible *combustibles, int maximo)
{
    FILE *archivo;
    int cantidad = 0;

    if (combustibles == NULL || maximo <= 0) {
        return 0;
    }

    archivo = fopen(COMBUSTIBLES_ARCHIVO, "rb");
    if (archivo == NULL) {
        return 0;
    }

    while (cantidad < maximo &&
           fread(&combustibles[cantidad], sizeof(Combustible), 1, archivo) == 1) {
        cantidad++;
    }

    fclose(archivo);
    return cantidad;
}

int guardarCombustibles(const Combustible *combustibles, int cantidad)
{
    FILE *archivo;
    int ok = 1;

    if (cantidad < 0 || (cantidad > 0 && combustibles == NULL)) {
        return 0;
    }

    archivo = fopen(COMBUSTIBLES_ARCHIVO, "wb");
    if (archivo == NULL) {
        return 0;
    }

    if (cantidad > 0 && fwrite(combustibles, sizeof(Combustible), (size_t)cantidad, archivo) != (size_t)cantidad) {
        ok = 0;
    }

    if (fclose(archivo) != 0) {
        ok = 0;
    }

    return ok;
}

int combustibleEsValido(const Combustible *combustible)
{
    if (combustible == NULL) {
        return 0;
    }
    if (combustible->nombre[0] == '\0') {
        return 0;
    }
    if (combustible->precioPorGalon < 0.0) {
        return 0;
    }
    return 1;
}

int siguienteCodigoCombustible(const Combustible *combustibles, int cantidad)
{
    int i;
    int mayor = 0;

    if (combustibles == NULL || cantidad <= 0) {
        return 1;
    }

    for (i = 0; i < cantidad; i++) {
        if (combustibles[i].codigo > mayor) {
            mayor = combustibles[i].codigo;
        }
    }
    return mayor + 1;
}

int buscarCombustiblePorCodigo(const Combustible *combustibles, int cantidad, int codigo)
{
    int i;

    if (combustibles == NULL || cantidad < 0) {
        return -1;
    }

    for (i = 0; i < cantidad; i++) {
        if (combustibles[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

int agregarCombustible(Combustible *combustibles, int *cantidad, const Combustible *nuevo)
{
    Combustible copia;

    if (combustibles == NULL || cantidad == NULL || nuevo == NULL) {
        return 0;
    }
    if (*cantidad < 0 || *cantidad >= MAX_COMBUSTIBLES) {
        return 0;
    }
    if (!combustibleEsValido(nuevo)) {
        return 0;
    }

    copia = *nuevo;
    copia.codigo = siguienteCodigoCombustible(combustibles, *cantidad);
    combustibles[*cantidad] = copia;
    (*cantidad)++;
    return 1;
}

int actualizarCombustible(Combustible *combustibles, int cantidad, int indice, const Combustible *actualizado)
{
    if (combustibles == NULL || actualizado == NULL) {
        return 0;
    }
    if (indice < 0 || indice >= cantidad) {
        return 0;
    }
    if (!combustibleEsValido(actualizado)) {
        return 0;
    }

    {
        int codigoOriginal = combustibles[indice].codigo;
        combustibles[indice] = *actualizado;
        combustibles[indice].codigo = codigoOriginal;
    }
    return 1;
}

int eliminarCombustible(Combustible *combustibles, int *cantidad, int indice)
{
    if (combustibles == NULL || cantidad == NULL) {
        return 0;
    }
    if (indice < 0 || indice >= *cantidad) {
        return 0;
    }

    if (indice < *cantidad - 1) {
        memmove(&combustibles[indice], &combustibles[indice + 1],
                (size_t)(*cantidad - indice - 1) * sizeof(Combustible));
    }
    (*cantidad)--;
    return 1;
}
