#ifndef CALCULO_H
#define CALCULO_H

#include "vehiculo.h"
#include "combustible.h"

typedef struct {
    double depreciacionPorKm;
    double seguroPorKm;
    double matriculaImpuestosPorKm;
    double limpiezaPorKm;
    double imprevistosPorKm;
    double combustiblePorKm;
    double mantenimientoPorKm;
    double neumaticosPorKm;
    double mantenimientoPesadoPorKm;
    double costoFijoPorKm;
    double costoVariablePorKm;
    double costoPorKm;
    double costoTotal;
} ResultadoViaje;

int calcularViaje(const Vehiculo *vehiculo, const Combustible *combustible,
                  double kmViaje, double porcentajeCiudad,
                  double porcentajeCarretera, ResultadoViaje *resultado);

#endif
