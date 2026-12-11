#include "vehiculo.h"

#include <stdio.h>
#include <string.h>

int cargarVehiculos(Vehiculo *vehiculos, int maximo)
{
    FILE *archivo;
    int cantidad = 0;

    if (vehiculos == NULL || maximo <= 0) {
        return 0;
    }

    archivo = fopen(VEHICULOS_ARCHIVO, "rb");
    if (archivo == NULL) {
        return 0;
    }

    while (cantidad < maximo &&
           fread(&vehiculos[cantidad], sizeof(Vehiculo), 1, archivo) == 1) {
        cantidad++;
    }

    fclose(archivo);
    return cantidad;
}

int guardarVehiculos(const Vehiculo *vehiculos, int cantidad)
{
    FILE *archivo;
    int ok = 1;

    if (cantidad < 0 || (cantidad > 0 && vehiculos == NULL)) {
        return 0;
    }

    archivo = fopen(VEHICULOS_ARCHIVO, "wb");
    if (archivo == NULL) {
        return 0;
    }

    if (cantidad > 0 && fwrite(vehiculos, sizeof(Vehiculo), (size_t)cantidad, archivo) != (size_t)cantidad) {
        ok = 0;
    }

    if (fclose(archivo) != 0) {
        ok = 0;
    }

    return ok;
}

int vehiculoEsValido(const Vehiculo *vehiculo)
{
    if (vehiculo == NULL) {
        return 0;
    }
    if (vehiculo->placa[0] == '\0') {
        return 0;
    }
    if (vehiculo->seguroAnual < 0.0 ||
        vehiculo->matriculaImpuestosAnual < 0.0 ||
        vehiculo->precioCompra < 0.0 ||
        vehiculo->valorResidual < 0.0 ||
        vehiculo->limpiezaMensual < 0.0 ||
        vehiculo->mantenimientoPorKm < 0.0 ||
        vehiculo->imprevistosAnual < 0.0 ||
        vehiculo->neumaticosPorKm < 0.0 ||
        vehiculo->mantenimientoPesadoCada100000Km < 0.0) {
        return 0;
    }
    if (vehiculo->valorResidual > vehiculo->precioCompra) {
        return 0;
    }
    if (vehiculo->aniosVidaUtil <= 0 ||
        vehiculo->kmAnualesEsperados <= 0.0 ||
        vehiculo->rendimientoCiudadKmGalon <= 0.0 ||
        vehiculo->rendimientoCarreteraKmGalon <= 0.0 ||
        vehiculo->codigoCombustible <= 0) {
        return 0;
    }
    return 1;
}

int buscarVehiculoPorPlaca(const Vehiculo *vehiculos, int cantidad, const char *placa)
{
    int i;

    if (vehiculos == NULL || placa == NULL || cantidad < 0) {
        return -1;
    }

    for (i = 0; i < cantidad; i++) {
        if (strcmp(vehiculos[i].placa, placa) == 0) {
            return i;
        }
    }
    return -1;
}

int agregarVehiculo(Vehiculo *vehiculos, int *cantidad, const Vehiculo *nuevo)
{
    if (vehiculos == NULL || cantidad == NULL || nuevo == NULL) {
        return 0;
    }
    if (*cantidad < 0 || *cantidad >= MAX_VEHICULOS) {
        return 0;
    }
    if (!vehiculoEsValido(nuevo)) {
        return 0;
    }
    if (buscarVehiculoPorPlaca(vehiculos, *cantidad, nuevo->placa) != -1) {
        return 0;
    }

    vehiculos[*cantidad] = *nuevo;
    (*cantidad)++;
    return 1;
}

int actualizarVehiculo(Vehiculo *vehiculos, int cantidad, int indice, const Vehiculo *actualizado)
{
    int existente;

    if (vehiculos == NULL || actualizado == NULL) {
        return 0;
    }
    if (indice < 0 || indice >= cantidad) {
        return 0;
    }
    if (!vehiculoEsValido(actualizado)) {
        return 0;
    }

    existente = buscarVehiculoPorPlaca(vehiculos, cantidad, actualizado->placa);
    if (existente != -1 && existente != indice) {
        return 0;
    }

    vehiculos[indice] = *actualizado;
    return 1;
}

int eliminarVehiculo(Vehiculo *vehiculos, int *cantidad, int indice)
{
    if (vehiculos == NULL || cantidad == NULL) {
        return 0;
    }
    if (indice < 0 || indice >= *cantidad) {
        return 0;
    }

    if (indice < *cantidad - 1) {
        memmove(&vehiculos[indice], &vehiculos[indice + 1],
                (size_t)(*cantidad - indice - 1) * sizeof(Vehiculo));
    }
    (*cantidad)--;
    return 1;
}
