#ifndef VEHICULO_H
#define VEHICULO_H

#define MAX_VEHICULOS 100
#define LARGO_PLACA 16
#define LARGO_MARCA 32
#define LARGO_MODELO 32
#define ARCHIVO_VEHICULOS "vehiculos.dat"

/* Codigos de estado de las operaciones del modulo de vehiculos. */
#define VEH_OK 0
#define VEH_ERROR_DATOS_INVALIDOS 1
#define VEH_ERROR_PLACA_DUPLICADA 2
#define VEH_ERROR_NO_EXISTE 3
#define VEH_ERROR_LLENO 4
#define VEH_ERROR_GUARDADO 5

typedef struct {
    char placa[LARGO_PLACA];     /* Llave unica del vehiculo. */
    char marca[LARGO_MARCA];
    char modelo[LARGO_MODELO];
    int anio;
    int codigoCombustible;       /* Codigo interno del combustible asignado. */

    double rendimientoCiudad;    /* km por galon en ciudad. */
    double rendimientoCarretera; /* km por galon en carretera. */
    double kmAnualesEsperados;   /* Denominador del prorrateo de costos fijos. */

    double seguroAnual;
    double matriculaImpuestosAnual;
    double precioCompra;
    double valorResidual;
    int aniosVidaUtil;
    double limpiezaMensual;
    double mantenimientoKm;
    double imprevistosAnual;
    double neumaticosKm;
    double mantenimientoPesado100k; /* Costo del mantenimiento pesado cada 100,000 km. */
} Vehiculo;

/* Carga los vehiculos desde ARCHIVO_VEHICULOS (ausente = cero registros). */
void vehiculo_cargar(void);

/* Crea un vehiculo validando datos y unicidad de la placa. */
int vehiculo_crear(const Vehiculo *nuevo);

/* Edita el vehiculo identificado por placaActual, revalidando la unicidad de la placa nueva. */
int vehiculo_editar(const char *placaActual, const Vehiculo *nuevosDatos);

/* Borra el vehiculo de la placa indicada. */
int vehiculo_borrar(const char *placa);

/* Busca un vehiculo por placa (comparacion normalizada). Devuelve NULL si no existe. */
const Vehiculo *vehiculo_buscar(const char *placa);

int vehiculo_cantidad(void);

/* Devuelve el vehiculo en la posicion indice (0..cantidad-1) o NULL si esta fuera de rango. */
const Vehiculo *vehiculo_obtener(int indice);

/* Indica si algun vehiculo registrado usa el codigo de combustible dado. */
int vehiculo_usa_combustible(int codigoCombustible);

#endif
