#ifndef VEHICULO_H
#define VEHICULO_H

#define MAX_VEHICULOS 100
#define PLACA_TAM 15
#define VEHICULOS_ARCHIVO "vehiculos.dat"

typedef struct {
    char placa[PLACA_TAM];
    double seguroAnual;
    double matriculaImpuestosAnual;
    double precioCompra;
    double valorResidual;
    int aniosVidaUtil;
    double kmAnualesEsperados;
    double limpiezaMensual;
    double rendimientoCiudadKmGalon;
    double rendimientoCarreteraKmGalon;
    double mantenimientoPorKm;
    double imprevistosAnual;
    double neumaticosPorKm;
    double mantenimientoPesadoCada100000Km;
    int codigoCombustible;
} Vehiculo;

int cargarVehiculos(Vehiculo *vehiculos, int maximo);
int guardarVehiculos(const Vehiculo *vehiculos, int cantidad);
int vehiculoEsValido(const Vehiculo *vehiculo);
int agregarVehiculo(Vehiculo *vehiculos, int *cantidad, const Vehiculo *nuevo);
int actualizarVehiculo(Vehiculo *vehiculos, int cantidad, int indice, const Vehiculo *actualizado);
int eliminarVehiculo(Vehiculo *vehiculos, int *cantidad, int indice);
int buscarVehiculoPorPlaca(const Vehiculo *vehiculos, int cantidad, const char *placa);

#endif
