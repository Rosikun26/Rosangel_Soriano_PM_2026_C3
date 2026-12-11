#include "calculo.h"

#include <string.h>

static double valorAbsoluto(double valor)
{
    return valor < 0.0 ? -valor : valor;
}

int calcularViaje(const Vehiculo *vehiculo, const Combustible *combustible,
                  double kmViaje, double porcentajeCiudad,
                  double porcentajeCarretera, ResultadoViaje *resultado)
{
    double depreciacionAnual;

    if (vehiculo == NULL || combustible == NULL || resultado == NULL) {
        return 0;
    }
    if (!vehiculoEsValido(vehiculo) || !combustibleEsValido(combustible)) {
        return 0;
    }
    if (vehiculo->codigoCombustible != combustible->codigo) {
        return 0;
    }
    if (kmViaje <= 0.0) {
        return 0;
    }
    if (porcentajeCiudad < 0.0 || porcentajeCiudad > 100.0 ||
        porcentajeCarretera < 0.0 || porcentajeCarretera > 100.0) {
        return 0;
    }
    if (valorAbsoluto(porcentajeCiudad + porcentajeCarretera - 100.0) > 0.001) {
        return 0;
    }

    memset(resultado, 0, sizeof(ResultadoViaje));

    depreciacionAnual = (vehiculo->precioCompra - vehiculo->valorResidual) /
                         (double)vehiculo->aniosVidaUtil;

    resultado->depreciacionPorKm = depreciacionAnual / vehiculo->kmAnualesEsperados;
    resultado->seguroPorKm = vehiculo->seguroAnual / vehiculo->kmAnualesEsperados;
    resultado->matriculaImpuestosPorKm = vehiculo->matriculaImpuestosAnual / vehiculo->kmAnualesEsperados;
    resultado->limpiezaPorKm = (vehiculo->limpiezaMensual * 12.0) / vehiculo->kmAnualesEsperados;
    resultado->imprevistosPorKm = vehiculo->imprevistosAnual / vehiculo->kmAnualesEsperados;

    resultado->combustiblePorKm = combustible->precioPorGalon *
        ((porcentajeCiudad / 100.0) / vehiculo->rendimientoCiudadKmGalon +
         (porcentajeCarretera / 100.0) / vehiculo->rendimientoCarreteraKmGalon);

    resultado->mantenimientoPorKm = vehiculo->mantenimientoPorKm;
    resultado->neumaticosPorKm = vehiculo->neumaticosPorKm;
    resultado->mantenimientoPesadoPorKm = vehiculo->mantenimientoPesadoCada100000Km / 100000.0;

    resultado->costoFijoPorKm = resultado->depreciacionPorKm +
                                resultado->seguroPorKm +
                                resultado->matriculaImpuestosPorKm +
                                resultado->limpiezaPorKm +
                                resultado->imprevistosPorKm;

    resultado->costoVariablePorKm = resultado->combustiblePorKm +
                                    resultado->mantenimientoPorKm +
                                    resultado->neumaticosPorKm +
                                    resultado->mantenimientoPesadoPorKm;

    resultado->costoPorKm = resultado->costoFijoPorKm + resultado->costoVariablePorKm;
    resultado->costoTotal = resultado->costoPorKm * kmViaje;

    return 1;
}
