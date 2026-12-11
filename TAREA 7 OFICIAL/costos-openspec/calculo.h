#ifndef CALCULO_H
#define CALCULO_H

#include "vehiculo.h"
#include "combustible.h"

/* Tolerancia permitida en la suma de porcentajes del viaje (100 +- 0.01). */
#define TOLERANCIA_PORCENTAJE 0.01

/* Codigo de estado del calculo de viaje. */
#define CALC_OK 0
#define CALC_ERROR_KM_INVALIDO 1
#define CALC_ERROR_PORCENTAJES 2
#define CALC_ERROR_DATOS_INVALIDOS 3

/* Desglose completo de un viaje: cada rubro aporta un costo por km y un monto del viaje. */
typedef struct {
    double seguroKm;
    double seguroViaje;
    double matriculaKm;
    double matriculaViaje;
    double depreciacionKm;
    double depreciacionViaje;
    double limpiezaKm;
    double limpiezaViaje;
    double imprevistosKm;
    double imprevistosViaje;
    double combustibleCiudadKm;     /* Aporte ponderado por el % en ciudad. */
    double combustibleCiudadViaje;
    double combustibleCarreteraKm;  /* Aporte ponderado por el % en carretera. */
    double combustibleCarreteraViaje;
    double mantenimientoKm;
    double mantenimientoViaje;
    double neumaticosKm;
    double neumaticosViaje;
    double mantenimientoPesadoKm;
    double mantenimientoPesadoViaje;

    double fijoKm;      /* Suma de los rubros fijos prorrateados. */
    double variableKm;  /* Combustible ponderado + mantenimiento + neumaticos + pesado. */
    double costoKm;     /* Costo total por kilometro. */
    double costoViaje;  /* Costo total del viaje. */

    /* Contexto util para la presentacion del resultado. */
    double depreciacionAnual;
    double precioGalon;
    double combustibleCiudadNominalKm;    /* Precio/gal dividido entre rendimiento en ciudad. */
    double combustibleCarreteraNominalKm; /* Precio/gal dividido entre rendimiento en carretera. */
} ResultadoCalculo;

/*
 * Calcula el costo de un viaje. Funcion pura: no lee consola ni archivos.
 * Devuelve CALC_OK y rellena *resultado, o un codigo de error si las
 * entradas del viaje o los datos del vehiculo/combustible son invalidos.
 */
int calculo_calcular(const Vehiculo *vehiculo, const Combustible *combustible,
                     double kmViaje, double porcentajeCiudad, double porcentajeCarretera,
                     ResultadoCalculo *resultado);

#endif
