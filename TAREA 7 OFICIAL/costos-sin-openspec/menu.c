#include "menu.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculo.h"
#include "combustible.h"
#include "vehiculo.h"

static void leerLinea(char *buffer, int tamano)
{
    size_t longitud;

    if (buffer == NULL || tamano <= 0) {
        return;
    }

    if (fgets(buffer, tamano, stdin) == NULL) {
        printf("\nFin de la entrada. Hasta luego.\n");
        exit(0);
    }

    longitud = strlen(buffer);
    while (longitud > 0 && (buffer[longitud - 1] == '\n' || buffer[longitud - 1] == '\r')) {
        buffer[longitud - 1] = '\0';
        longitud--;
    }
}

static int lineaEstaVacia(const char *linea)
{
    int i;

    for (i = 0; linea[i] != '\0'; i++) {
        if (!isspace((unsigned char)linea[i])) {
            return 0;
        }
    }
    return 1;
}

static int parsearDouble(const char *linea, double *valor)
{
    char *fin;
    double retorno;

    if (linea == NULL || valor == NULL || lineaEstaVacia(linea)) {
        return 0;
    }

    retorno = strtod(linea, &fin);
    if (fin == linea) {
        return 0;
    }
    while (*fin != '\0' && isspace((unsigned char)*fin)) {
        fin++;
    }
    if (*fin != '\0') {
        return 0;
    }

    *valor = retorno;
    return 1;
}

static int parsearEntero(const char *linea, int *valor)
{
    char *fin;
    long retorno;

    if (linea == NULL || valor == NULL || lineaEstaVacia(linea)) {
        return 0;
    }

    retorno = strtol(linea, &fin, 10);
    if (fin == linea) {
        return 0;
    }
    while (*fin != '\0' && isspace((unsigned char)*fin)) {
        fin++;
    }
    if (*fin != '\0') {
        return 0;
    }
    if (retorno < -1000000000L || retorno > 1000000000L) {
        return 0;
    }

    *valor = (int)retorno;
    return 1;
}

static double leerDoubleRequerido(const char *etiqueta, int permitirCero)
{
    char linea[200];
    double valor;

    for (;;) {
        printf("%s: ", etiqueta);
        leerLinea(linea, sizeof(linea));
        if (parsearDouble(linea, &valor)) {
            if (permitirCero ? valor >= 0.0 : valor > 0.0) {
                return valor;
            }
        }
        printf("Error: ingrese un numero valido%s.\n", permitirCero ? " mayor o igual que cero" : " mayor que cero");
    }
}

static double leerDoubleEntre(const char *etiqueta, double minimo, double maximo)
{
    char linea[200];
    double valor;

    for (;;) {
        printf("%s: ", etiqueta);
        leerLinea(linea, sizeof(linea));
        if (parsearDouble(linea, &valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("Error: ingrese un numero entre %.2f y %.2f.\n", minimo, maximo);
    }
}

static double leerDoubleConActual(const char *etiqueta, double actual, int permitirCero)
{
    char linea[200];
    double valor;

    for (;;) {
        printf("%s (actual: %.2f): ", etiqueta, actual);
        leerLinea(linea, sizeof(linea));
        if (lineaEstaVacia(linea)) {
            return actual;
        }
        if (parsearDouble(linea, &valor)) {
            if (permitirCero ? valor >= 0.0 : valor > 0.0) {
                return valor;
            }
        }
        printf("Error: ingrese un numero valido%s o deje el valor en blanco para mantener el actual.\n",
               permitirCero ? " mayor o igual que cero" : " mayor que cero");
    }
}

static int leerEnteroPositivo(const char *etiqueta)
{
    char linea[200];
    int valor;

    for (;;) {
        printf("%s: ", etiqueta);
        leerLinea(linea, sizeof(linea));
        if (parsearEntero(linea, &valor) && valor > 0) {
            return valor;
        }
        printf("Error: ingrese un entero mayor que cero.\n");
    }
}

static int leerEnteroPositivoConActual(const char *etiqueta, int actual)
{
    char linea[200];
    int valor;

    for (;;) {
        printf("%s (actual: %d): ", etiqueta, actual);
        leerLinea(linea, sizeof(linea));
        if (lineaEstaVacia(linea)) {
            return actual;
        }
        if (parsearEntero(linea, &valor) && valor > 0) {
            return valor;
        }
        printf("Error: ingrese un entero mayor que cero o deje el valor en blanco para mantener el actual.\n");
    }
}

static int leerEnteroEnRango(const char *etiqueta, int minimo, int maximo)
{
    char linea[200];
    int valor;

    for (;;) {
        printf("%s: ", etiqueta);
        leerLinea(linea, sizeof(linea));
        if (parsearEntero(linea, &valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("Error: ingrese un entero entre %d y %d.\n", minimo, maximo);
    }
}

static void convertirAMayusculas(char *texto)
{
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        texto[i] = (char)toupper((unsigned char)texto[i]);
    }
}

static void leerTextoRequerido(const char *etiqueta, char *destino, int tamanoDestino, int enMayusculas)
{
    char linea[200];

    for (;;) {
        printf("%s: ", etiqueta);
        leerLinea(linea, sizeof(linea));
        if (lineaEstaVacia(linea)) {
            printf("Error: el texto no puede estar vacio.\n");
            continue;
        }
        if ((int)strlen(linea) >= tamanoDestino) {
            printf("Error: el texto es demasiado largo. Maximo de caracteres: %d.\n", tamanoDestino - 1);
            continue;
        }
        strcpy(destino, linea);
        if (enMayusculas) {
            convertirAMayusculas(destino);
        }
        return;
    }
}

static void leerTextoConActual(const char *etiqueta, const char *actual, char *destino, int tamanoDestino, int enMayusculas)
{
    char linea[200];

    for (;;) {
        printf("%s (actual: %s): ", etiqueta, actual);
        leerLinea(linea, sizeof(linea));
        if (lineaEstaVacia(linea)) {
            if (destino != actual) {
                strcpy(destino, actual);
            }
            return;
        }
        if ((int)strlen(linea) >= tamanoDestino) {
            printf("Error: el texto es demasiado largo. Maximo de caracteres: %d.\n", tamanoDestino - 1);
            continue;
        }
        strcpy(destino, linea);
        if (enMayusculas) {
            convertirAMayusculas(destino);
        }
        return;
    }
}

static int confirmarAccion(const char *descripcion)
{
    char linea[200];

    for (;;) {
        printf("Confirmar borrado de %s (s/n): ", descripcion);
        leerLinea(linea, sizeof(linea));
        if (linea[0] == 's' || linea[0] == 'S') {
            return 1;
        }
        if (linea[0] == 'n' || linea[0] == 'N') {
            return 0;
        }
        printf("Error: responda s para si o n para no.\n");
    }
}

static void mostrarCombustibles(const Combustible *combustibles, int cantidad)
{
    int i;

    if (cantidad <= 0) {
        printf("No hay combustibles registrados.\n");
        return;
    }

    printf("\nCombustibles registrados:\n");
    for (i = 0; i < cantidad; i++) {
        printf("%d. Codigo %d - %s - $%.2f por galon\n",
               i + 1, combustibles[i].codigo, combustibles[i].nombre,
               combustibles[i].precioPorGalon);
    }
}

static const char *nombreCombustibleDeVehiculo(const Vehiculo *vehiculo,
                                               const Combustible *combustibles, int cantidadCombustibles)
{
    int indice = buscarCombustiblePorCodigo(combustibles, cantidadCombustibles, vehiculo->codigoCombustible);

    if (indice == -1) {
        return "desconocido";
    }
    return combustibles[indice].nombre;
}

static void mostrarVehiculos(const Vehiculo *vehiculos, int cantidad,
                             const Combustible *combustibles, int cantidadCombustibles)
{
    int i;

    if (cantidad <= 0) {
        printf("No hay vehiculos registrados.\n");
        return;
    }

    printf("\nVehiculos registrados:\n");
    for (i = 0; i < cantidad; i++) {
        printf("%d. Placa %s - Combustible: %s - Precio de compra: $%.2f - Km/gal ciudad: %.2f - Km/gal carretera: %.2f\n",
               i + 1, vehiculos[i].placa,
               nombreCombustibleDeVehiculo(&vehiculos[i], combustibles, cantidadCombustibles),
               vehiculos[i].precioCompra,
               vehiculos[i].rendimientoCiudadKmGalon,
               vehiculos[i].rendimientoCarreteraKmGalon);
    }
}

static int seleccionarIndice(const char *etiqueta, int cantidad)
{
    char texto[300];
    int opcion;

    snprintf(texto, sizeof(texto), "%s (0 para cancelar)", etiqueta);
    opcion = leerEnteroEnRango(texto, 0, cantidad);
    if (opcion == 0) {
        return -1;
    }
    return opcion - 1;
}

static void crearCombustible(Combustible *combustibles, int *cantidad)
{
    Combustible nuevo;
    int cantidadAnterior = *cantidad;

    if (*cantidad >= MAX_COMBUSTIBLES) {
        printf("Error: ya se alcanzo el maximo de %d combustibles.\n", MAX_COMBUSTIBLES);
        return;
    }

    memset(&nuevo, 0, sizeof(nuevo));
    leerTextoRequerido("Nombre del combustible", nuevo.nombre, NOMBRE_COMBUSTIBLE_TAM, 0);
    nuevo.precioPorGalon = leerDoubleRequerido("Precio por galon", 1);

    if (!agregarCombustible(combustibles, cantidad, &nuevo)) {
        printf("Error: no se pudo crear el combustible.\n");
        return;
    }
    if (!guardarCombustibles(combustibles, *cantidad)) {
        printf("Error: el combustible se creo en memoria pero no se pudo guardar en el archivo.\n");
        return;
    }

    printf("Combustible creado correctamente. Codigo: %d.\n", combustibles[cantidadAnterior].codigo);
}

static void editarCombustible(Combustible *combustibles, int cantidad)
{
    Combustible actualizado;
    int indice;

    if (cantidad <= 0) {
        printf("No hay combustibles registrados para editar.\n");
        return;
    }

    mostrarCombustibles(combustibles, cantidad);
    indice = seleccionarIndice("Ingrese el numero del combustible a editar", cantidad);
    if (indice == -1) {
        printf("Operacion cancelada.\n");
        return;
    }

    actualizado = combustibles[indice];
    leerTextoConActual("Nombre del combustible", actualizado.nombre,
                       actualizado.nombre, NOMBRE_COMBUSTIBLE_TAM, 0);
    actualizado.precioPorGalon = leerDoubleConActual("Precio por galon", actualizado.precioPorGalon, 1);

    if (!actualizarCombustible(combustibles, cantidad, indice, &actualizado)) {
        printf("Error: no se pudo editar el combustible.\n");
        return;
    }
    if (!guardarCombustibles(combustibles, cantidad)) {
        printf("Error: el combustible se edito en memoria pero no se pudo guardar en el archivo.\n");
        return;
    }

    printf("Combustible editado correctamente.\n");
}

static void borrarCombustible(Combustible *combustibles, int *cantidad,
                              const Vehiculo *vehiculos, int cantidadVehiculos)
{
    char descripcion[100];
    int indice;
    int i;

    if (*cantidad <= 0) {
        printf("No hay combustibles registrados para borrar.\n");
        return;
    }

    mostrarCombustibles(combustibles, *cantidad);
    indice = seleccionarIndice("Ingrese el numero del combustible a borrar", *cantidad);
    if (indice == -1) {
        printf("Operacion cancelada.\n");
        return;
    }

    for (i = 0; i < cantidadVehiculos; i++) {
        if (vehiculos[i].codigoCombustible == combustibles[indice].codigo) {
            printf("No se puede borrar el combustible %s porque esta en uso por el vehiculo de placa %s.\n",
                   combustibles[indice].nombre, vehiculos[i].placa);
            return;
        }
    }

    snprintf(descripcion, sizeof(descripcion), "%s", combustibles[indice].nombre);
    if (!confirmarAccion(descripcion)) {
        printf("Operacion cancelada.\n");
        return;
    }

    if (!eliminarCombustible(combustibles, cantidad, indice)) {
        printf("Error: no se pudo borrar el combustible.\n");
        return;
    }
    if (!guardarCombustibles(combustibles, *cantidad)) {
        printf("Error: el combustible se borro en memoria pero no se pudo guardar en el archivo.\n");
        return;
    }

    printf("Combustible borrado correctamente.\n");
}

static double leerValorResidual(double precioCompra, double actual, int conActual)
{
    char linea[200];
    double valor;

    for (;;) {
        if (conActual) {
            printf("Valor residual (actual: %.2f): ", actual);
        } else {
            printf("Valor residual: ");
        }
        leerLinea(linea, sizeof(linea));
        if (conActual && lineaEstaVacia(linea)) {
            if (actual <= precioCompra) {
                return actual;
            }
            printf("Error: el valor residual actual supera el precio de compra. Ingrese un valor nuevo.\n");
            conActual = 0;
            continue;
        }
        if (parsearDouble(linea, &valor) && valor >= 0.0) {
            if (valor <= precioCompra) {
                return valor;
            }
            printf("Error: el valor residual no puede ser mayor que el precio de compra ($%.2f).\n", precioCompra);
            continue;
        }
        printf("Error: ingrese un numero mayor o igual que cero.\n");
    }
}

static void crearVehiculo(Vehiculo *vehiculos, int *cantidad,
                          const Combustible *combustibles, int cantidadCombustibles)
{
    Vehiculo nuevo;
    int indiceCombustible;
    int codigoCombustible;
    char linea[200];

    if (*cantidad >= MAX_VEHICULOS) {
        printf("Error: ya se alcanzo el maximo de %d vehiculos.\n", MAX_VEHICULOS);
        return;
    }
    if (cantidadCombustibles <= 0) {
        printf("Primero debe crear al menos un combustible.\n");
        return;
    }

    mostrarCombustibles(combustibles, cantidadCombustibles);

    for (;;) {
        printf("Codigo del combustible: ");
        leerLinea(linea, sizeof(linea));
        if (parsearEntero(linea, &codigoCombustible) &&
            buscarCombustiblePorCodigo(combustibles, cantidadCombustibles, codigoCombustible) != -1) {
            break;
        }
        printf("Error: codigo de combustible no encontrado.\n");
    }
    indiceCombustible = buscarCombustiblePorCodigo(combustibles, cantidadCombustibles, codigoCombustible);
    (void)indiceCombustible;

    memset(&nuevo, 0, sizeof(nuevo));
    nuevo.codigoCombustible = codigoCombustible;

    for (;;) {
        leerTextoRequerido("Placa", nuevo.placa, PLACA_TAM, 1);
        if (buscarVehiculoPorPlaca(vehiculos, *cantidad, nuevo.placa) == -1) {
            break;
        }
        printf("Error: ya existe un vehiculo con la placa %s. Ingrese otra placa.\n", nuevo.placa);
    }

    nuevo.seguroAnual = leerDoubleRequerido("Costo de seguro por anio", 1);
    nuevo.matriculaImpuestosAnual = leerDoubleRequerido("Matricula e impuestos por anio", 1);
    nuevo.precioCompra = leerDoubleRequerido("Precio de compra", 1);
    nuevo.valorResidual = leerValorResidual(nuevo.precioCompra, 0.0, 0);
    nuevo.aniosVidaUtil = leerEnteroPositivo("Anios de vida util");
    nuevo.kmAnualesEsperados = leerDoubleRequerido("Kilometros anuales esperados", 0);
    nuevo.limpiezaMensual = leerDoubleRequerido("Limpieza por mes", 1);
    nuevo.rendimientoCiudadKmGalon = leerDoubleRequerido("Rendimiento en ciudad (km/galon)", 0);
    nuevo.rendimientoCarreteraKmGalon = leerDoubleRequerido("Rendimiento en carretera (km/galon)", 0);
    nuevo.mantenimientoPorKm = leerDoubleRequerido("Mantenimiento por km", 1);
    nuevo.imprevistosAnual = leerDoubleRequerido("Imprevistos por anio", 1);
    nuevo.neumaticosPorKm = leerDoubleRequerido("Neumaticos por km", 1);
    nuevo.mantenimientoPesadoCada100000Km = leerDoubleRequerido("Mantenimiento pesado cada 100000 km", 1);

    if (!agregarVehiculo(vehiculos, cantidad, &nuevo)) {
        printf("Error: no se pudo crear el vehiculo. Verifique los datos.\n");
        return;
    }
    if (!guardarVehiculos(vehiculos, *cantidad)) {
        printf("Error: el vehiculo se creo en memoria pero no se pudo guardar en el archivo.\n");
        return;
    }

    printf("Vehiculo creado correctamente. Placa: %s.\n", nuevo.placa);
}

static void editarVehiculo(Vehiculo *vehiculos, int cantidad,
                           const Combustible *combustibles, int cantidadCombustibles)
{
    Vehiculo actualizado;
    char linea[200];
    int indice;
    int indiceExistente;
    int codigoCombustible;

    if (cantidad <= 0) {
        printf("No hay vehiculos registrados para editar.\n");
        return;
    }

    mostrarVehiculos(vehiculos, cantidad, combustibles, cantidadCombustibles);
    indice = seleccionarIndice("Ingrese el numero del vehiculo a editar", cantidad);
    if (indice == -1) {
        printf("Operacion cancelada.\n");
        return;
    }

    actualizado = vehiculos[indice];

    printf("Deje el valor en blanco para mantener el valor actual.\n");
    leerTextoConActual("Placa", actualizado.placa, actualizado.placa, PLACA_TAM, 1);
    while ((indiceExistente = buscarVehiculoPorPlaca(vehiculos, cantidad, actualizado.placa)) != -1 &&
           indiceExistente != indice) {
        printf("Error: ya existe otro vehiculo con la placa %s.\n", actualizado.placa);
        leerTextoRequerido("Placa", actualizado.placa, PLACA_TAM, 1);
    }

    actualizado.seguroAnual = leerDoubleConActual("Costo de seguro por anio", actualizado.seguroAnual, 1);
    actualizado.matriculaImpuestosAnual = leerDoubleConActual("Matricula e impuestos por anio", actualizado.matriculaImpuestosAnual, 1);
    actualizado.precioCompra = leerDoubleConActual("Precio de compra", actualizado.precioCompra, 1);
    actualizado.valorResidual = leerValorResidual(actualizado.precioCompra, actualizado.valorResidual, 1);
    actualizado.aniosVidaUtil = leerEnteroPositivoConActual("Anios de vida util", actualizado.aniosVidaUtil);
    actualizado.kmAnualesEsperados = leerDoubleConActual("Kilometros anuales esperados", actualizado.kmAnualesEsperados, 0);
    actualizado.limpiezaMensual = leerDoubleConActual("Limpieza por mes", actualizado.limpiezaMensual, 1);
    actualizado.rendimientoCiudadKmGalon = leerDoubleConActual("Rendimiento en ciudad (km/galon)", actualizado.rendimientoCiudadKmGalon, 0);
    actualizado.rendimientoCarreteraKmGalon = leerDoubleConActual("Rendimiento en carretera (km/galon)", actualizado.rendimientoCarreteraKmGalon, 0);
    actualizado.mantenimientoPorKm = leerDoubleConActual("Mantenimiento por km", actualizado.mantenimientoPorKm, 1);
    actualizado.imprevistosAnual = leerDoubleConActual("Imprevistos por anio", actualizado.imprevistosAnual, 1);
    actualizado.neumaticosPorKm = leerDoubleConActual("Neumaticos por km", actualizado.neumaticosPorKm, 1);
    actualizado.mantenimientoPesadoCada100000Km = leerDoubleConActual("Mantenimiento pesado cada 100000 km", actualizado.mantenimientoPesadoCada100000Km, 1);

    if (cantidadCombustibles > 0) {
        mostrarCombustibles(combustibles, cantidadCombustibles);
        for (;;) {
            printf("Codigo del combustible (actual: %d): ", actualizado.codigoCombustible);
            leerLinea(linea, sizeof(linea));
            if (lineaEstaVacia(linea)) {
                break;
            }
            if (parsearEntero(linea, &codigoCombustible) &&
                buscarCombustiblePorCodigo(combustibles, cantidadCombustibles, codigoCombustible) != -1) {
                actualizado.codigoCombustible = codigoCombustible;
                break;
            }
            printf("Error: codigo de combustible no encontrado.\n");
        }
    }

    if (!actualizarVehiculo(vehiculos, cantidad, indice, &actualizado)) {
        printf("Error: no se pudo editar el vehiculo. Verifique los datos.\n");
        return;
    }
    if (!guardarVehiculos(vehiculos, cantidad)) {
        printf("Error: el vehiculo se edito en memoria pero no se pudo guardar en el archivo.\n");
        return;
    }

    printf("Vehiculo editado correctamente. Placa: %s.\n", actualizado.placa);
}

static void borrarVehiculo(Vehiculo *vehiculos, int *cantidad,
                           const Combustible *combustibles, int cantidadCombustibles)
{
    char descripcion[100];
    int indice;

    if (*cantidad <= 0) {
        printf("No hay vehiculos registrados para borrar.\n");
        return;
    }

    mostrarVehiculos(vehiculos, *cantidad, combustibles, cantidadCombustibles);
    indice = seleccionarIndice("Ingrese el numero del vehiculo a borrar", *cantidad);
    if (indice == -1) {
        printf("Operacion cancelada.\n");
        return;
    }

    snprintf(descripcion, sizeof(descripcion), "vehiculo de placa %s", vehiculos[indice].placa);
    if (!confirmarAccion(descripcion)) {
        printf("Operacion cancelada.\n");
        return;
    }

    if (!eliminarVehiculo(vehiculos, cantidad, indice)) {
        printf("Error: no se pudo borrar el vehiculo.\n");
        return;
    }
    if (!guardarVehiculos(vehiculos, *cantidad)) {
        printf("Error: el vehiculo se borro en memoria pero no se pudo guardar en el archivo.\n");
        return;
    }

    printf("Vehiculo borrado correctamente.\n");
}

static double diferenciaAbsoluta(double valor)
{
    return valor < 0.0 ? -valor : valor;
}

static void mostrarRubro(const char *nombre, double costoPorKm, double kmViaje)
{
    printf("%-28s %12.2f %12.2f\n", nombre, costoPorKm, costoPorKm * kmViaje);
}

static void calcularNuevoViaje(const Vehiculo *vehiculos, int cantidadVehiculos,
                               const Combustible *combustibles, int cantidadCombustibles)
{
    ResultadoViaje resultado;
    const Vehiculo *vehiculo;
    const Combustible *combustible;
    double kmViaje;
    double porcentajeCiudad;
    double porcentajeCarretera;
    int indiceVehiculo;
    int indiceCombustible;

    if (cantidadVehiculos <= 0) {
        printf("No hay vehiculos registrados para calcular un viaje.\n");
        return;
    }
    if (cantidadCombustibles <= 0) {
        printf("No hay combustibles registrados para calcular un viaje.\n");
        return;
    }

    mostrarVehiculos(vehiculos, cantidadVehiculos, combustibles, cantidadCombustibles);
    indiceVehiculo = seleccionarIndice("Ingrese el numero del vehiculo", cantidadVehiculos);
    if (indiceVehiculo == -1) {
        printf("Operacion cancelada.\n");
        return;
    }

    vehiculo = &vehiculos[indiceVehiculo];
    indiceCombustible = buscarCombustiblePorCodigo(combustibles, cantidadCombustibles, vehiculo->codigoCombustible);
    if (indiceCombustible == -1) {
        printf("Error: el vehiculo tiene un combustible no registrado.\n");
        return;
    }
    combustible = &combustibles[indiceCombustible];

    kmViaje = leerDoubleRequerido("Cantidad de kilometros del viaje", 0);

    for (;;) {
        porcentajeCiudad = leerDoubleEntre("Porcentaje del viaje en ciudad", 0.0, 100.0);
        porcentajeCarretera = leerDoubleEntre("Porcentaje del viaje en carretera", 0.0, 100.0);
        if (diferenciaAbsoluta(porcentajeCiudad + porcentajeCarretera - 100.0) <= 0.001) {
            break;
        }
        printf("Error: los porcentajes deben sumar 100. Suma actual: %.2f.\n",
               porcentajeCiudad + porcentajeCarretera);
    }

    if (!calcularViaje(vehiculo, combustible, kmViaje, porcentajeCiudad, porcentajeCarretera, &resultado)) {
        printf("Error: no se pudo calcular el viaje con los datos ingresados.\n");
        return;
    }

    printf("\n--- Calculo de nuevo viaje ---\n");
    printf("Vehiculo: %s\n", vehiculo->placa);
    printf("Combustible: %s ($%.2f por galon)\n", combustible->nombre, combustible->precioPorGalon);
    printf("Kilometros del viaje: %.2f\n", kmViaje);
    printf("Porcentaje en ciudad: %.2f%%\n", porcentajeCiudad);
    printf("Porcentaje en carretera: %.2f%%\n", porcentajeCarretera);

    printf("\nDesglose por rubro:\n");
    printf("%-28s %12s %12s\n", "Rubro", "$/km", "$ del viaje");
    printf("------------------------------------------------------\n");
    mostrarRubro("Depreciacion", resultado.depreciacionPorKm, kmViaje);
    mostrarRubro("Seguro", resultado.seguroPorKm, kmViaje);
    mostrarRubro("Matricula e impuestos", resultado.matriculaImpuestosPorKm, kmViaje);
    mostrarRubro("Limpieza", resultado.limpiezaPorKm, kmViaje);
    mostrarRubro("Imprevistos", resultado.imprevistosPorKm, kmViaje);
    mostrarRubro("Combustible", resultado.combustiblePorKm, kmViaje);
    mostrarRubro("Mantenimiento", resultado.mantenimientoPorKm, kmViaje);
    mostrarRubro("Neumaticos", resultado.neumaticosPorKm, kmViaje);
    mostrarRubro("Mantenimiento pesado", resultado.mantenimientoPesadoPorKm, kmViaje);
    printf("------------------------------------------------------\n");
    mostrarRubro("Subtotal costos fijos", resultado.costoFijoPorKm, kmViaje);
    mostrarRubro("Subtotal costos variables", resultado.costoVariablePorKm, kmViaje);
    printf("------------------------------------------------------\n");
    printf("Costo por kilometro: $%.2f\n", resultado.costoPorKm);
    printf("Costo total del viaje: $%.2f\n", resultado.costoTotal);
}

void ejecutarMenu(void)
{
    Combustible combustibles[MAX_COMBUSTIBLES];
    Vehiculo vehiculos[MAX_VEHICULOS];
    int cantidadCombustibles;
    int cantidadVehiculos;
    int opcion;

    cantidadCombustibles = cargarCombustibles(combustibles, MAX_COMBUSTIBLES);
    cantidadVehiculos = cargarVehiculos(vehiculos, MAX_VEHICULOS);

    for (;;) {
        printf("\n===== Costo de viaje =====\n");
        printf("1. Crear vehiculo\n");
        printf("2. Editar vehiculo\n");
        printf("3. Borrar vehiculo\n");
        printf("4. Crear combustible\n");
        printf("5. Editar combustible\n");
        printf("6. Borrar combustible\n");
        printf("7. Calcular nuevo viaje\n");
        printf("0. Salir\n");

        opcion = leerEnteroEnRango("Seleccione una opcion", 0, 7);

        switch (opcion) {
            case 1:
                crearVehiculo(vehiculos, &cantidadVehiculos, combustibles, cantidadCombustibles);
                break;
            case 2:
                editarVehiculo(vehiculos, cantidadVehiculos, combustibles, cantidadCombustibles);
                break;
            case 3:
                borrarVehiculo(vehiculos, &cantidadVehiculos, combustibles, cantidadCombustibles);
                break;
            case 4:
                crearCombustible(combustibles, &cantidadCombustibles);
                break;
            case 5:
                editarCombustible(combustibles, cantidadCombustibles);
                break;
            case 6:
                borrarCombustible(combustibles, &cantidadCombustibles, vehiculos, cantidadVehiculos);
                break;
            case 7:
                calcularNuevoViaje(vehiculos, cantidadVehiculos, combustibles, cantidadCombustibles);
                break;
            case 0:
                printf("Hasta luego.\n");
                return;
            default:
                printf("Opcion no valida.\n");
                break;
        }
    }
}
