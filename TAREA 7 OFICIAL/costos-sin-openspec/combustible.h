#ifndef COMBUSTIBLE_H
#define COMBUSTIBLE_H

#define MAX_COMBUSTIBLES 20
#define NOMBRE_COMBUSTIBLE_TAM 30
#define COMBUSTIBLES_ARCHIVO "combustibles.dat"

typedef struct {
    int codigo;
    char nombre[NOMBRE_COMBUSTIBLE_TAM];
    double precioPorGalon;
} Combustible;

int cargarCombustibles(Combustible *combustibles, int maximo);
int guardarCombustibles(const Combustible *combustibles, int cantidad);
int combustibleEsValido(const Combustible *combustible);
int agregarCombustible(Combustible *combustibles, int *cantidad, const Combustible *nuevo);
int actualizarCombustible(Combustible *combustibles, int cantidad, int indice, const Combustible *actualizado);
int eliminarCombustible(Combustible *combustibles, int *cantidad, int indice);
int buscarCombustiblePorCodigo(const Combustible *combustibles, int cantidad, int codigo);
int siguienteCodigoCombustible(const Combustible *combustibles, int cantidad);

#endif
