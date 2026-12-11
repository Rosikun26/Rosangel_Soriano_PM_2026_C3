#include <math.h>
#include <string.h>

#include "calculo.h"

int calculo_calcular(const Vehiculo *vehiculo, const Combustible *combustible,
                     double kmViaje, double porcentajeCiudad, double porcentajeCarretera,
                     ResultadoCalculo *resultado)
{
    double depreciacionAnual;
    double combKmCiudad;
    double combKmCarretera;

    if (vehiculo == NULL || combustible == NULL || resultado == NULL) {
        return CALC_ERROR_DATOS_INVALIDOS;
    }
    if (kmViaje <= 0.0) {
        return CALC_ERROR_KM_INVALIDO;
    }
    if (porcentajeCiudad < 0.0 || porcentajeCiudad > 100.0 ||
        porcentajeCarretera < 0.0 || porcentajeCarretera > 100.0 ||
        fabs(porcentajeCiudad + porcentajeCarretera - 100.0) > TOLERANCIA_PORCENTAJE + 1e-9) {
        return CALC_ERROR_PORCENTAJES;
    }
    if (vehiculo->kmAnualesEsperados <= 0.0 || vehiculo->aniosVidaUtil <= 0 ||
        vehiculo->rendimientoCiudad <= 0.0 || vehiculo->rendimientoCarretera <= 0.0 ||
        combustible->precioGalon <= 0.0) {
        return CALC_ERROR_DATOS_INVALIDOS;
    }

    memset(resultado, 0, sizeof(*resultado));

    /* Costos fijos anuales, prorrateados entre los km anuales esperados. */
    depreciacionAnual = (vehiculo->precioCompra - vehiculo->valorResidual) /
                        (double)vehiculo->aniosVidaUtil;
    resultado->depreciacionAnual = depreciacionAnual;
    resultado->seguroKm = vehiculo->seguroAnual / vehiculo->kmAnualesEsperados;
    resultado->matriculaKm = vehiculo->matriculaImpuestosAnual / vehiculo->kmAnualesEsperados;
    resultado->depreciacionKm = depreciacionAnual / vehiculo->kmAnualesEsperados;
    resultado->limpiezaKm = (vehiculo->limpiezaMensual * 12.0) / vehiculo->kmAnualesEsperados;
    resultado->imprevistosKm = vehiculo->imprevistosAnual / vehiculo->kmAnualesEsperados;
    resultado->fijoKm = resultado->seguroKm + resultado->matriculaKm +
                        resultado->depreciacionKm + resultado->limpiezaKm +
                        resultado->imprevistosKm;

    /* Costo del combustible por km segun el reparto ciudad/carretera del viaje. */
    resultado->precioGalon = combustible->precioGalon;
    combKmCiudad = combustible->precioGalon / vehiculo->rendimientoCiudad;
    combKmCarretera = combustible->precioGalon / vehiculo->rendimientoCarretera;
    resultado->combustibleCiudadNominalKm = combKmCiudad;
    resultado->combustibleCarreteraNominalKm = combKmCarretera;
    resultado->combustibleCiudadKm = combKmCiudad * porcentajeCiudad / 100.0;
    resultado->combustibleCarreteraKm = combKmCarretera * porcentajeCarretera / 100.0;

    /* Costos variables por km. */
    resultado->mantenimientoKm = vehiculo->mantenimientoKm;
    resultado->neumaticosKm = vehiculo->neumaticosKm;
    resultado->mantenimientoPesadoKm = vehiculo->mantenimientoPesado100k / 100000.0;
    resultado->variableKm = resultado->combustibleCiudadKm + resultado->combustibleCarreteraKm +
                            resultado->mantenimientoKm + resultado->neumaticosKm +
                            resultado->mantenimientoPesadoKm;

    resultado->costoKm = resultado->fijoKm + resultado->variableKm;

    /* Monto de cada rubro en este viaje. */
    resultado->seguroViaje = resultado->seguroKm * kmViaje;
    resultado->matriculaViaje = resultado->matriculaKm * kmViaje;
    resultado->depreciacionViaje = resultado->depreciacionKm * kmViaje;
    resultado->limpiezaViaje = resultado->limpiezaKm * kmViaje;
    resultado->imprevistosViaje = resultado->imprevistosKm * kmViaje;
    resultado->combustibleCiudadViaje = resultado->combustibleCiudadKm * kmViaje;
    resultado->combustibleCarreteraViaje = resultado->combustibleCarreteraKm * kmViaje;
    resultado->mantenimientoViaje = resultado->mantenimientoKm * kmViaje;
    resultado->neumaticosViaje = resultado->neumaticosKm * kmViaje;
    resultado->mantenimientoPesadoViaje = resultado->mantenimientoPesadoKm * kmViaje;

    resultado->costoViaje = resultado->costoKm * kmViaje;
    return CALC_OK;
}
