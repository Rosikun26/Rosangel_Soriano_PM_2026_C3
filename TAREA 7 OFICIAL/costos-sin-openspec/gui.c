#define _WIN32_WINNT 0x0501
#include <windows.h>
#include <commctrl.h>
#include <ctype.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "calculo.h"
#include "combustible.h"
#include "vehiculo.h"

/* ------------------------------------------------------------------ */
/* Identificadores de controles                                       */
/* ------------------------------------------------------------------ */
enum {
    IDC_NAV_VIAJE = 100,
    IDC_NAV_VEHICULOS,
    IDC_NAV_COMBUSTIBLES,

    IDC_VIAJE_LISTA,
    IDC_VIAJE_KM,
    IDC_VIAJE_CIUDAD,
    IDC_VIAJE_CARRETERA,
    IDC_VIAJE_CALCULAR,
    IDC_VIAJE_RESULTADO,

    IDC_COMB_LISTA,
    IDC_COMB_NOMBRE,
    IDC_COMB_PRECIO,
    IDC_COMB_CREAR,
    IDC_COMB_EDITAR,
    IDC_COMB_BORRAR,
    IDC_COMB_LIMPIAR,

    IDC_VEH_LISTA,
    IDC_VEH_PLACA,
    IDC_VEH_COMBUSTIBLE,
    IDC_VEH_SEGURO,
    IDC_VEH_MATRICULA,
    IDC_VEH_COMPRA,
    IDC_VEH_RESIDUAL,
    IDC_VEH_ANIOS,
    IDC_VEH_KMANUALES,
    IDC_VEH_LIMPIEZA,
    IDC_VEH_IMPREVISTOS,
    IDC_VEH_REND_CIUDAD,
    IDC_VEH_REND_CARRETERA,
    IDC_VEH_MANT_KM,
    IDC_VEH_NEUMATICOS,
    IDC_VEH_MANT_PESADO,
    IDC_VEH_CREAR,
    IDC_VEH_EDITAR,
    IDC_VEH_BORRAR,
    IDC_VEH_LIMPIAR
};

enum {
    SEC_VIAJE = 0,
    SEC_VEHICULOS,
    SEC_COMBUSTIBLES,
    SEC_CANTIDAD,
    SEC_SIEMPRE = -1
};

#define MAX_CONTROLES_POR_SECCION 90
#define ANCHO_VENTANA 1020
#define ALTO_VENTANA 740

/* ------------------------------------------------------------------ */
/* Estado global                                                      */
/* ------------------------------------------------------------------ */
static HINSTANCE g_hInstance = NULL;
static HWND g_hwndPrincipal = NULL;
static int g_seccionActual = SEC_VIAJE;

static Combustible g_combustibles[MAX_COMBUSTIBLES];
static int g_cantidadCombustibles = 0;
static Vehiculo g_vehiculos[MAX_VEHICULOS];
static int g_cantidadVehiculos = 0;

static HWND g_controlesPorSeccion[SEC_CANTIDAD][MAX_CONTROLES_POR_SECCION];
static int g_cantidadControlesSeccion[SEC_CANTIDAD];

/* Controles de la seccion Viaje */
static HWND hViajeLista;
static HWND hViajeKm;
static HWND hViajeCiudad;
static HWND hViajeCarretera;
static HWND hViajeResultado;

/* Controles de la seccion Combustibles */
static HWND hCombLista;
static HWND hCombNombre;
static HWND hCombPrecio;

/* Controles de la seccion Vehiculos */
static HWND hVehLista;
static HWND hVehPlaca;
static HWND hVehCombustible;
static HWND hVehSeguro;
static HWND hVehMatricula;
static HWND hVehCompra;
static HWND hVehResidual;
static HWND hVehAnios;
static HWND hVehKmAnuales;
static HWND hVehLimpieza;
static HWND hVehImprevistos;
static HWND hVehRendCiudad;
static HWND hVehRendCarretera;
static HWND hVehMantKm;
static HWND hVehNeumaticos;
static HWND hVehMantPesado;

/* ------------------------------------------------------------------ */
/* Registro de diagnostico (gui_log.txt junto al .exe)                */
/* ------------------------------------------------------------------ */
static char g_rutaLog[MAX_PATH] = "gui_log.txt";

static void inicializarRutaLog(void)
{
    DWORD longitud;
    char *barra;

    longitud = GetModuleFileNameA(g_hInstance, g_rutaLog, MAX_PATH);
    if (longitud == 0 || longitud >= MAX_PATH) {
        strcpy(g_rutaLog, "gui_log.txt");
        return;
    }

    barra = strrchr(g_rutaLog, '\\');
    if (barra != NULL) {
        barra[1] = '\0';
        strcat(g_rutaLog, "gui_log.txt");
    } else {
        strcpy(g_rutaLog, "gui_log.txt");
    }
}

static void escribirLog(const char *mensaje)
{
    FILE *archivo = fopen(g_rutaLog, "a");

    if (archivo == NULL) {
        return;
    }
    fprintf(archivo, "%s\n", mensaje);
    fclose(archivo);
}

static void registrarControlEnSeccion(HWND hwndControl, int seccion)
{
    if (hwndControl == NULL || seccion < 0 || seccion >= SEC_CANTIDAD) {
        return;
    }
    if (g_cantidadControlesSeccion[seccion] >= MAX_CONTROLES_POR_SECCION) {
        char mensaje[256];
        snprintf(mensaje, sizeof(mensaje),
                 "ADVERTENCIA: seccion %d sin espacio para registrar un control.", seccion);
        escribirLog(mensaje);
        return;
    }
    g_controlesPorSeccion[seccion][g_cantidadControlesSeccion[seccion]] = hwndControl;
    g_cantidadControlesSeccion[seccion]++;
}

/*
 * Unico punto de creacion de controles de esta ventana.
 * Garantiza WS_CHILD | WS_VISIBLE y que el padre sea la ventana
 * principal. Registra el resultado en gui_log.txt; si CreateWindowEx
 * devuelve NULL escribe GetLastError y muestra un MessageBox.
 */
static HWND crearControl(const char *nombre, const char *clase, const char *texto,
                         DWORD estilo, int x, int y, int ancho, int alto,
                         int id, int seccion, HWND padre)
{
    HWND hwndControl;
    DWORD error;
    char mensaje[1024];

    if (padre == NULL) {
        snprintf(mensaje, sizeof(mensaje),
                 "FALLO control '%s': padre NULL (GetLastError=%lu).",
                 nombre, (unsigned long)GetLastError());
        escribirLog(mensaje);
        MessageBoxA(NULL, mensaje, "Error de interfaz", MB_OK | MB_ICONERROR);
        return NULL;
    }

    estilo |= WS_CHILD | WS_VISIBLE;

    hwndControl = CreateWindowExA(0, clase, texto, estilo, x, y, ancho, alto,
                                  padre, (HMENU)(INT_PTR)id, g_hInstance, NULL);
    error = GetLastError();

    if (hwndControl == NULL) {
        char detalle[256];
        snprintf(detalle, sizeof(detalle),
                 "FALLO control '%s' clase '%s' id=%d GetLastError=%lu",
                 nombre, clase, id, (unsigned long)error);
        snprintf(mensaje, sizeof(mensaje),
                 "No se pudo crear el control %s (%s).\nGetLastError: %lu",
                 nombre, clase, (unsigned long)error);
        escribirLog(detalle);
        MessageBoxA(padre, mensaje, "Error de interfaz", MB_OK | MB_ICONERROR);
        return NULL;
    }

    snprintf(mensaje, sizeof(mensaje),
             "OK control '%s' clase '%s' id=%d HWND=%p padre=%p",
             nombre, clase, id, (void *)hwndControl, (void *)padre);
    escribirLog(mensaje);

    registrarControlEnSeccion(hwndControl, seccion);
    return hwndControl;
}

static void mostrarSeccion(int seccion)
{
    int s;
    int i;

    if (seccion < 0 || seccion >= SEC_CANTIDAD) {
        seccion = SEC_VIAJE;
    }
    g_seccionActual = seccion;

    for (s = 0; s < SEC_CANTIDAD; s++) {
        for (i = 0; i < g_cantidadControlesSeccion[s]; i++) {
            HWND hwndControl = g_controlesPorSeccion[s][i];
            if (hwndControl != NULL) {
                ShowWindow(hwndControl, s == seccion ? SW_SHOW : SW_HIDE);
            }
        }
    }

    if (g_hwndPrincipal != NULL) {
        InvalidateRect(g_hwndPrincipal, NULL, FALSE);
    }

    {
        char mensaje[128];
        snprintf(mensaje, sizeof(mensaje), "Seccion visible establecida: %d", seccion);
        escribirLog(mensaje);
    }
}

/* ------------------------------------------------------------------ */
/* Utilidades de lectura/escritura de campos                          */
/* ------------------------------------------------------------------ */
static void mostrarError(HWND padre, const char *mensaje)
{
    MessageBoxA(padre, mensaje, "Costo de viaje", MB_OK | MB_ICONEXCLAMATION);
}

static void obtenerTexto(HWND hwndControl, char *buffer, int tamano)
{
    if (buffer == NULL || tamano <= 0) {
        return;
    }
    buffer[0] = '\0';
    if (hwndControl != NULL) {
        GetWindowTextA(hwndControl, buffer, tamano);
    }
}

static void agregarLinea(char *buffer, size_t tamano, size_t *offset, const char *formato, ...)
{
    va_list argumentos;
    int escritos;

    if (buffer == NULL || offset == NULL || *offset >= tamano) {
        return;
    }
    va_start(argumentos, formato);
    escritos = vsnprintf(buffer + *offset, tamano - *offset, formato, argumentos);
    va_end(argumentos);
    if (escritos < 0) {
        return;
    }
    if ((size_t)escritos >= tamano - *offset) {
        *offset = tamano - 1;
    } else {
        *offset += (size_t)escritos;
    }
}

static int parsearDoubleEstricto(const char *linea, double *valor)
{
    char *fin;
    double retorno;

    if (linea == NULL || valor == NULL) {
        return 0;
    }
    while (*linea != '\0' && isspace((unsigned char)*linea)) {
        linea++;
    }
    if (*linea == '\0') {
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

static int parsearEnteroEstricto(const char *linea, int *valor)
{
    char *fin;
    long retorno;

    if (linea == NULL || valor == NULL) {
        return 0;
    }
    while (*linea != '\0' && isspace((unsigned char)*linea)) {
        linea++;
    }
    if (*linea == '\0') {
        return 0;
    }
    retorno = strtol(linea, &fin, 10);
    if (fin == linea) {
        return 0;
    }
    while (*fin != '\0' && isspace((unsigned char)*fin)) {
        fin++;
    }
    if (*fin != '\0' || retorno < -1000000000L || retorno > 1000000000L) {
        return 0;
    }
    *valor = (int)retorno;
    return 1;
}

static int leerDoubleCampo(HWND padre, HWND hwndControl, const char *etiqueta, double *valor)
{
    char texto[200];

    obtenerTexto(hwndControl, texto, sizeof(texto));
    if (!parsearDoubleEstricto(texto, valor)) {
        char mensaje[300];
        snprintf(mensaje, sizeof(mensaje), "Ingrese un numero valido en: %s", etiqueta);
        mostrarError(padre, mensaje);
        SetFocus(hwndControl);
        return 0;
    }
    return 1;
}


static int leerDoubleCampoNoNegativo(HWND padre, HWND hwndControl, const char *etiqueta, double *valor)
{
    if (!leerDoubleCampo(padre, hwndControl, etiqueta, valor)) {
        return 0;
    }
    if (*valor < 0.0) {
        char mensaje[300];
        snprintf(mensaje, sizeof(mensaje), "%s no puede ser negativo.", etiqueta);
        mostrarError(padre, mensaje);
        return 0;
    }
    return 1;
}

static int leerDoubleCampoPositivo(HWND padre, HWND hwndControl, const char *etiqueta, double *valor)
{
    if (!leerDoubleCampo(padre, hwndControl, etiqueta, valor)) {
        return 0;
    }
    if (*valor <= 0.0) {
        char mensaje[300];
        snprintf(mensaje, sizeof(mensaje), "%s debe ser mayor que cero.", etiqueta);
        mostrarError(padre, mensaje);
        return 0;
    }
    return 1;
}

static int leerEnteroCampo(HWND padre, HWND hwndControl, const char *etiqueta, int *valor)
{
    char texto[200];

    obtenerTexto(hwndControl, texto, sizeof(texto));
    if (!parsearEnteroEstricto(texto, valor)) {
        char mensaje[300];
        snprintf(mensaje, sizeof(mensaje), "Ingrese un entero valido en: %s", etiqueta);
        mostrarError(padre, mensaje);
        SetFocus(hwndControl);
        return 0;
    }
    return 1;
}

static void ponerTexto(HWND hwndControl, const char *texto)
{
    if (hwndControl != NULL) {
        SetWindowTextA(hwndControl, texto != NULL ? texto : "");
    }
}

static void ponerDouble(HWND hwndControl, double valor, const char *formato)
{
    char texto[100];

    snprintf(texto, sizeof(texto), formato, valor);
    ponerTexto(hwndControl, texto);
}

static void ponerEntero(HWND hwndControl, int valor)
{
    char texto[100];

    snprintf(texto, sizeof(texto), "%d", valor);
    ponerTexto(hwndControl, texto);
}

static void convertirAMayusculas(char *texto)
{
    int i;

    if (texto == NULL) {
        return;
    }
    for (i = 0; texto[i] != '\0'; i++) {
        texto[i] = (char)toupper((unsigned char)texto[i]);
    }
}

static double valorAbsoluto(double valor)
{
    return valor < 0.0 ? -valor : valor;
}

static int guardarCombustiblesYMostrarError(HWND padre)
{
    if (!guardarCombustibles(g_combustibles, g_cantidadCombustibles)) {
        mostrarError(padre, "Los datos quedaron en memoria, pero no se pudieron guardar en combustibles.dat.");
        return 0;
    }
    return 1;
}

static int guardarVehiculosYMostrarError(HWND padre)
{
    if (!guardarVehiculos(g_vehiculos, g_cantidadVehiculos)) {
        mostrarError(padre, "Los datos quedaron en memoria, pero no se pudieron guardar en vehiculos.dat.");
        return 0;
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/* Refresco y carga de formularios                                    */
/* ------------------------------------------------------------------ */
static void refrescarListas(void)
{
    int i;
    int indice;
    char texto[256];

    if (hCombLista != NULL) {
        SendMessageA(hCombLista, LB_RESETCONTENT, 0, 0);
        for (i = 0; i < g_cantidadCombustibles; i++) {
            snprintf(texto, sizeof(texto), "%d - %s - $%.2f por galon",
                     g_combustibles[i].codigo, g_combustibles[i].nombre,
                     g_combustibles[i].precioPorGalon);
            SendMessageA(hCombLista, LB_ADDSTRING, 0, (LPARAM)texto);
        }
    }

    if (hVehCombustible != NULL) {
        SendMessageA(hVehCombustible, CB_RESETCONTENT, 0, 0);
        for (i = 0; i < g_cantidadCombustibles; i++) {
            LRESULT pos = SendMessageA(hVehCombustible, CB_ADDSTRING, 0,
                                       (LPARAM)g_combustibles[i].nombre);
            if (pos >= 0) {
                SendMessageA(hVehCombustible, CB_SETITEMDATA, (WPARAM)pos,
                             (LPARAM)g_combustibles[i].codigo);
            }
        }
        if (g_cantidadCombustibles > 0) {
            SendMessageA(hVehCombustible, CB_SETCURSEL, 0, 0);
        }
    }

    if (hVehLista != NULL) {
        SendMessageA(hVehLista, LB_RESETCONTENT, 0, 0);
        for (i = 0; i < g_cantidadVehiculos; i++) {
            indice = buscarCombustiblePorCodigo(g_combustibles, g_cantidadCombustibles,
                                                g_vehiculos[i].codigoCombustible);
            snprintf(texto, sizeof(texto), "%s - %s - Compra $%.2f",
                     g_vehiculos[i].placa,
                     indice >= 0 ? g_combustibles[indice].nombre : "desconocido",
                     g_vehiculos[i].precioCompra);
            SendMessageA(hVehLista, LB_ADDSTRING, 0, (LPARAM)texto);
        }
    }

    if (hViajeLista != NULL) {
        SendMessageA(hViajeLista, LB_RESETCONTENT, 0, 0);
        for (i = 0; i < g_cantidadVehiculos; i++) {
            indice = buscarCombustiblePorCodigo(g_combustibles, g_cantidadCombustibles,
                                                g_vehiculos[i].codigoCombustible);
            snprintf(texto, sizeof(texto), "%s - %s",
                     g_vehiculos[i].placa,
                     indice >= 0 ? g_combustibles[indice].nombre : "desconocido");
            SendMessageA(hViajeLista, LB_ADDSTRING, 0, (LPARAM)texto);
        }
        if (g_cantidadVehiculos > 0) {
            SendMessageA(hViajeLista, LB_SETCURSEL, 0, 0);
        }
    }
}

static void limpiarFormularioCombustible(void)
{
    ponerTexto(hCombNombre, "");
    ponerTexto(hCombPrecio, "");
    if (hCombLista != NULL) {
        SendMessageA(hCombLista, LB_SETCURSEL, (WPARAM)-1, 0);
    }
}

static void cargarCombustibleEnFormulario(int indice)
{
    if (indice < 0 || indice >= g_cantidadCombustibles) {
        return;
    }
    ponerTexto(hCombNombre, g_combustibles[indice].nombre);
    ponerDouble(hCombPrecio, g_combustibles[indice].precioPorGalon, "%.2f");
    if (hCombLista != NULL) {
        SendMessageA(hCombLista, LB_SETCURSEL, (WPARAM)indice, 0);
    }
}

static void limpiarFormularioVehiculo(void)
{
    ponerTexto(hVehPlaca, "");
    ponerTexto(hVehSeguro, "");
    ponerTexto(hVehMatricula, "");
    ponerTexto(hVehCompra, "");
    ponerTexto(hVehResidual, "");
    ponerTexto(hVehAnios, "");
    ponerTexto(hVehKmAnuales, "");
    ponerTexto(hVehLimpieza, "");
    ponerTexto(hVehImprevistos, "");
    ponerTexto(hVehRendCiudad, "");
    ponerTexto(hVehRendCarretera, "");
    ponerTexto(hVehMantKm, "");
    ponerTexto(hVehNeumaticos, "");
    ponerTexto(hVehMantPesado, "");
    if (hVehCombustible != NULL && g_cantidadCombustibles > 0) {
        SendMessageA(hVehCombustible, CB_SETCURSEL, 0, 0);
    }
    if (hVehLista != NULL) {
        SendMessageA(hVehLista, LB_SETCURSEL, (WPARAM)-1, 0);
    }
}

static void cargarVehiculoEnFormulario(int indice)
{
    const Vehiculo *v;
    int i;
    int selCombo = -1;

    if (indice < 0 || indice >= g_cantidadVehiculos) {
        return;
    }
    v = &g_vehiculos[indice];

    ponerTexto(hVehPlaca, v->placa);
    ponerDouble(hVehSeguro, v->seguroAnual, "%.2f");
    ponerDouble(hVehMatricula, v->matriculaImpuestosAnual, "%.2f");
    ponerDouble(hVehCompra, v->precioCompra, "%.2f");
    ponerDouble(hVehResidual, v->valorResidual, "%.2f");
    ponerEntero(hVehAnios, v->aniosVidaUtil);
    ponerDouble(hVehKmAnuales, v->kmAnualesEsperados, "%.10g");
    ponerDouble(hVehLimpieza, v->limpiezaMensual, "%.2f");
    ponerDouble(hVehImprevistos, v->imprevistosAnual, "%.2f");
    ponerDouble(hVehRendCiudad, v->rendimientoCiudadKmGalon, "%.10g");
    ponerDouble(hVehRendCarretera, v->rendimientoCarreteraKmGalon, "%.10g");
    ponerDouble(hVehMantKm, v->mantenimientoPorKm, "%.10g");
    ponerDouble(hVehNeumaticos, v->neumaticosPorKm, "%.10g");
    ponerDouble(hVehMantPesado, v->mantenimientoPesadoCada100000Km, "%.2f");

    if (hVehCombustible != NULL) {
        for (i = 0; i < g_cantidadCombustibles; i++) {
            LRESULT datos = SendMessageA(hVehCombustible, CB_GETITEMDATA, (WPARAM)i, 0);
            if ((int)datos == v->codigoCombustible) {
                selCombo = i;
                break;
            }
        }
        SendMessageA(hVehCombustible, CB_SETCURSEL, (WPARAM)selCombo, 0);
    }

    if (hVehLista != NULL) {
        SendMessageA(hVehLista, LB_SETCURSEL, (WPARAM)indice, 0);
    }
}

/* ------------------------------------------------------------------ */
/* Operaciones de combustibles                                        */
/* ------------------------------------------------------------------ */
static int leerFormularioCombustible(HWND padre, Combustible *destino)
{
    char nombre[NOMBRE_COMBUSTIBLE_TAM];
    double precio;

    memset(destino, 0, sizeof(*destino));
    obtenerTexto(hCombNombre, nombre, sizeof(nombre));
    if (nombre[0] == '\0') {
        mostrarError(padre, "Ingrese el nombre del combustible.");
        SetFocus(hCombNombre);
        return 0;
    }
    strcpy(destino->nombre, nombre);

    if (!leerDoubleCampo(padre, hCombPrecio, "Precio por galon", &precio)) {
        return 0;
    }
    if (precio < 0.0) {
        mostrarError(padre, "El precio por galon no puede ser negativo.");
        SetFocus(hCombPrecio);
        return 0;
    }
    destino->precioPorGalon = precio;
    return 1;
}

static void crearCombustible(HWND padre)
{
    Combustible nuevo;

    if (g_cantidadCombustibles >= MAX_COMBUSTIBLES) {
        mostrarError(padre, "Ya se alcanzo el maximo de 20 combustibles.");
        return;
    }
    if (!leerFormularioCombustible(padre, &nuevo)) {
        return;
    }
    if (!agregarCombustible(g_combustibles, &g_cantidadCombustibles, &nuevo)) {
        mostrarError(padre, "No se pudo crear el combustible.");
        return;
    }
    guardarCombustiblesYMostrarError(padre);
    refrescarListas();
    limpiarFormularioCombustible();
    mostrarError(padre, "Combustible creado correctamente.");
}

static void editarCombustible(HWND padre)
{
    Combustible actualizado;
    int indice;

    indice = (int)SendMessageA(hCombLista, LB_GETCURSEL, 0, 0);
    if (indice < 0) {
        mostrarError(padre, "Seleccione primero un combustible de la lista.");
        return;
    }
    if (!leerFormularioCombustible(padre, &actualizado)) {
        return;
    }
    actualizado.codigo = g_combustibles[indice].codigo;
    if (!actualizarCombustible(g_combustibles, g_cantidadCombustibles, indice, &actualizado)) {
        mostrarError(padre, "No se pudo editar el combustible.");
        return;
    }
    guardarCombustiblesYMostrarError(padre);
    refrescarListas();
    cargarCombustibleEnFormulario(indice);
    mostrarError(padre, "Combustible editado correctamente.");
}

static void borrarCombustible(HWND padre)
{
    char mensaje[400];
    int indice;
    int i;
    int confirmado;

    indice = (int)SendMessageA(hCombLista, LB_GETCURSEL, 0, 0);
    if (indice < 0) {
        mostrarError(padre, "Seleccione primero un combustible de la lista.");
        return;
    }

    for (i = 0; i < g_cantidadVehiculos; i++) {
        if (g_vehiculos[i].codigoCombustible == g_combustibles[indice].codigo) {
            snprintf(mensaje, sizeof(mensaje),
                     "No se puede borrar %s porque esta en uso por el vehiculo de placa %s.",
                     g_combustibles[indice].nombre, g_vehiculos[i].placa);
            mostrarError(padre, mensaje);
            return;
        }
    }

    snprintf(mensaje, sizeof(mensaje), "Confirmar borrado del combustible %s?",
             g_combustibles[indice].nombre);
    confirmado = MessageBoxA(padre, mensaje, "Costo de viaje", MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION);
    if (confirmado != IDYES) {
        return;
    }

    if (!eliminarCombustible(g_combustibles, &g_cantidadCombustibles, indice)) {
        mostrarError(padre, "No se pudo borrar el combustible.");
        return;
    }
    guardarCombustiblesYMostrarError(padre);
    refrescarListas();
    limpiarFormularioCombustible();
}

/* ------------------------------------------------------------------ */
/* Operaciones de vehiculos                                           */
/* ------------------------------------------------------------------ */
static int leerFormularioVehiculo(HWND padre, Vehiculo *destino, int indiceExcluido)
{
    char placa[PLACA_TAM];
    double valor;
    int entero;
    int selCombo;
    int existente;

    memset(destino, 0, sizeof(*destino));

    obtenerTexto(hVehPlaca, placa, sizeof(placa));
    if (placa[0] == '\0') {
        mostrarError(padre, "Ingrese la placa del vehiculo.");
        SetFocus(hVehPlaca);
        return 0;
    }
    convertirAMayusculas(placa);
    existente = buscarVehiculoPorPlaca(g_vehiculos, g_cantidadVehiculos, placa);
    if (existente != -1 && existente != indiceExcluido) {
        char mensaje[200];
        snprintf(mensaje, sizeof(mensaje), "Ya existe otro vehiculo con la placa %s.", placa);
        mostrarError(padre, mensaje);
        SetFocus(hVehPlaca);
        return 0;
    }
    strcpy(destino->placa, placa);

    selCombo = (int)SendMessageA(hVehCombustible, CB_GETCURSEL, 0, 0);
    if (selCombo < 0) {
        mostrarError(padre, "Seleccione un combustible para el vehiculo.");
        return 0;
    }
    destino->codigoCombustible = (int)SendMessageA(hVehCombustible, CB_GETITEMDATA, (WPARAM)selCombo, 0);
    if (destino->codigoCombustible <= 0) {
        mostrarError(padre, "Seleccione un combustible valido para el vehiculo.");
        return 0;
    }

    if (!leerDoubleCampoNoNegativo(padre, hVehSeguro, "Costo de seguro por anio", &valor)) {
        return 0;
    }
    destino->seguroAnual = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehMatricula, "Matricula e impuestos por anio", &valor)) {
        return 0;
    }
    destino->matriculaImpuestosAnual = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehCompra, "Precio de compra", &valor)) {
        return 0;
    }
    destino->precioCompra = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehResidual, "Valor residual", &valor)) {
        return 0;
    }
    if (valor > destino->precioCompra) {
        mostrarError(padre, "El valor residual no puede ser mayor que el precio de compra.");
        SetFocus(hVehResidual);
        return 0;
    }
    destino->valorResidual = valor;

    if (!leerEnteroCampo(padre, hVehAnios, "Anios de vida util", &entero)) {
        return 0;
    }
    if (entero <= 0) {
        mostrarError(padre, "Los anios de vida util deben ser mayores que cero.");
        return 0;
    }
    destino->aniosVidaUtil = entero;

    if (!leerDoubleCampoPositivo(padre, hVehKmAnuales, "Kilometros anuales esperados", &valor)) {
        return 0;
    }
    destino->kmAnualesEsperados = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehLimpieza, "Limpieza por mes", &valor)) {
        return 0;
    }
    destino->limpiezaMensual = valor;

    if (!leerDoubleCampoPositivo(padre, hVehRendCiudad, "Rendimiento en ciudad (km/galon)", &valor)) {
        return 0;
    }
    destino->rendimientoCiudadKmGalon = valor;

    if (!leerDoubleCampoPositivo(padre, hVehRendCarretera, "Rendimiento en carretera (km/galon)", &valor)) {
        return 0;
    }
    destino->rendimientoCarreteraKmGalon = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehMantKm, "Mantenimiento por km", &valor)) {
        return 0;
    }
    destino->mantenimientoPorKm = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehImprevistos, "Imprevistos por anio", &valor)) {
        return 0;
    }
    destino->imprevistosAnual = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehNeumaticos, "Neumaticos por km", &valor)) {
        return 0;
    }
    destino->neumaticosPorKm = valor;

    if (!leerDoubleCampoNoNegativo(padre, hVehMantPesado, "Mantenimiento pesado cada 100000 km", &valor)) {
        return 0;
    }
    destino->mantenimientoPesadoCada100000Km = valor;

    return 1;
}

static void crearVehiculo(HWND padre)
{
    Vehiculo nuevo;

    if (g_cantidadVehiculos >= MAX_VEHICULOS) {
        mostrarError(padre, "Ya se alcanzo el maximo de 100 vehiculos.");
        return;
    }
    if (g_cantidadCombustibles <= 0) {
        mostrarError(padre, "Primero cree al menos un combustible.");
        return;
    }
    if (!leerFormularioVehiculo(padre, &nuevo, -1)) {
        return;
    }
    if (!agregarVehiculo(g_vehiculos, &g_cantidadVehiculos, &nuevo)) {
        mostrarError(padre, "No se pudo crear el vehiculo. Verifique los datos.");
        return;
    }
    guardarVehiculosYMostrarError(padre);
    refrescarListas();
    cargarVehiculoEnFormulario(g_cantidadVehiculos - 1);
    mostrarError(padre, "Vehiculo creado correctamente.");
}

static void editarVehiculo(HWND padre)
{
    Vehiculo actualizado;
    int indice;

    indice = (int)SendMessageA(hVehLista, LB_GETCURSEL, 0, 0);
    if (indice < 0) {
        mostrarError(padre, "Seleccione primero un vehiculo de la lista.");
        return;
    }
    if (!leerFormularioVehiculo(padre, &actualizado, indice)) {
        return;
    }
    if (!actualizarVehiculo(g_vehiculos, g_cantidadVehiculos, indice, &actualizado)) {
        mostrarError(padre, "No se pudo editar el vehiculo. Verifique los datos.");
        return;
    }
    guardarVehiculosYMostrarError(padre);
    refrescarListas();
    cargarVehiculoEnFormulario(indice);
    mostrarError(padre, "Vehiculo editado correctamente.");
}

static void borrarVehiculo(HWND padre)
{
    char mensaje[300];
    int indice;
    int confirmado;

    indice = (int)SendMessageA(hVehLista, LB_GETCURSEL, 0, 0);
    if (indice < 0) {
        mostrarError(padre, "Seleccione primero un vehiculo de la lista.");
        return;
    }

    snprintf(mensaje, sizeof(mensaje), "Confirmar borrado del vehiculo de placa %s?",
             g_vehiculos[indice].placa);
    confirmado = MessageBoxA(padre, mensaje, "Costo de viaje", MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION);
    if (confirmado != IDYES) {
        return;
    }

    if (!eliminarVehiculo(g_vehiculos, &g_cantidadVehiculos, indice)) {
        mostrarError(padre, "No se pudo borrar el vehiculo.");
        return;
    }
    guardarVehiculosYMostrarError(padre);
    refrescarListas();
    limpiarFormularioVehiculo();
}

/* ------------------------------------------------------------------ */
/* Calculo de viaje                                                   */
/* ------------------------------------------------------------------ */
static void calcularViajeDesdeGui(HWND padre)
{
    ResultadoViaje resultado;
    char texto[8192];
    size_t offset = 0;
    double kmViaje;
    double porcentajeCiudad;
    double porcentajeCarretera;
    int indiceVehiculo;
    int indiceCombustible;
    const Vehiculo *vehiculo;
    const Combustible *combustible;

    indiceVehiculo = (int)SendMessageA(hViajeLista, LB_GETCURSEL, 0, 0);
    if (indiceVehiculo < 0 || indiceVehiculo >= g_cantidadVehiculos) {
        mostrarError(padre, "Seleccione un vehiculo de la lista.");
        return;
    }
    vehiculo = &g_vehiculos[indiceVehiculo];
    indiceCombustible = buscarCombustiblePorCodigo(g_combustibles, g_cantidadCombustibles,
                                                   vehiculo->codigoCombustible);
    if (indiceCombustible < 0) {
        mostrarError(padre, "El vehiculo tiene un combustible no registrado.");
        return;
    }
    combustible = &g_combustibles[indiceCombustible];

    if (!leerDoubleCampoPositivo(padre, hViajeKm, "Cantidad de kilometros del viaje", &kmViaje)) {
        return;
    }
    if (!leerDoubleCampo(padre, hViajeCiudad, "Porcentaje del viaje en ciudad", &porcentajeCiudad)) {
        return;
    }
    if (porcentajeCiudad < 0.0 || porcentajeCiudad > 100.0) {
        mostrarError(padre, "El porcentaje en ciudad debe estar entre 0 y 100.");
        return;
    }
    if (!leerDoubleCampo(padre, hViajeCarretera, "Porcentaje del viaje en carretera", &porcentajeCarretera)) {
        return;
    }
    if (porcentajeCarretera < 0.0 || porcentajeCarretera > 100.0) {
        mostrarError(padre, "El porcentaje en carretera debe estar entre 0 y 100.");
        return;
    }
    if (valorAbsoluto(porcentajeCiudad + porcentajeCarretera - 100.0) > 0.001) {
        mostrarError(padre, "Los porcentajes de ciudad y carretera deben sumar 100.");
        return;
    }

    if (!calcularViaje(vehiculo, combustible, kmViaje, porcentajeCiudad, porcentajeCarretera, &resultado)) {
        mostrarError(padre, "No se pudo calcular el viaje con los datos ingresados.");
        return;
    }

    texto[0] = '\0';
    agregarLinea(texto, sizeof(texto), &offset, "Calculo de nuevo viaje\r\n");
    agregarLinea(texto, sizeof(texto), &offset, "Vehiculo: %s\r\n", vehiculo->placa);
    agregarLinea(texto, sizeof(texto), &offset, "Combustible: %s ($%.2f por galon)\r\n",
                 combustible->nombre, combustible->precioPorGalon);
    agregarLinea(texto, sizeof(texto), &offset, "Kilometros del viaje: %.2f\r\n", kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Porcentaje en ciudad: %.2f%%\r\n", porcentajeCiudad);
    agregarLinea(texto, sizeof(texto), &offset, "Porcentaje en carretera: %.2f%%\r\n\r\n", porcentajeCarretera);
    agregarLinea(texto, sizeof(texto), &offset, "Desglose por rubro ($/km y $ del viaje):\r\n");
    agregarLinea(texto, sizeof(texto), &offset, "Depreciacion: %.4f  %.2f\r\n",
                 resultado.depreciacionPorKm, resultado.depreciacionPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Seguro: %.4f  %.2f\r\n",
                 resultado.seguroPorKm, resultado.seguroPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Matricula e impuestos: %.4f  %.2f\r\n",
                 resultado.matriculaImpuestosPorKm, resultado.matriculaImpuestosPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Limpieza: %.4f  %.2f\r\n",
                 resultado.limpiezaPorKm, resultado.limpiezaPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Imprevistos: %.4f  %.2f\r\n",
                 resultado.imprevistosPorKm, resultado.imprevistosPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Combustible: %.4f  %.2f\r\n",
                 resultado.combustiblePorKm, resultado.combustiblePorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Mantenimiento: %.4f  %.2f\r\n",
                 resultado.mantenimientoPorKm, resultado.mantenimientoPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Neumaticos: %.4f  %.2f\r\n",
                 resultado.neumaticosPorKm, resultado.neumaticosPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Mantenimiento pesado: %.4f  %.2f\r\n\r\n",
                 resultado.mantenimientoPesadoPorKm, resultado.mantenimientoPesadoPorKm * kmViaje);
    agregarLinea(texto, sizeof(texto), &offset, "Subtotal costos fijos por km: %.4f\r\n",
                 resultado.costoFijoPorKm);
    agregarLinea(texto, sizeof(texto), &offset, "Subtotal costos variables por km: %.4f\r\n",
                 resultado.costoVariablePorKm);
    agregarLinea(texto, sizeof(texto), &offset, "Costo por kilometro: $%.2f\r\n", resultado.costoPorKm);
    agregarLinea(texto, sizeof(texto), &offset, "Costo total del viaje: $%.2f\r\n", resultado.costoTotal);

    ponerTexto(hViajeResultado, texto);
}

/* ------------------------------------------------------------------ */
/* Creacion de controles (WM_CREATE)                                  */
/* ------------------------------------------------------------------ */
#define CREAR_CONTROLE(nombre, clase, texto, estilo, x, y, ancho, alto, id, seccion) \
    crearControl(nombre, clase, texto, estilo, x, y, ancho, alto, id, seccion, hwnd)

static int crearControlesDeLaVentana(HWND hwnd)
{

    escribirLog("WM_CREATE: inicio de creacion de controles.");
    g_hwndPrincipal = hwnd;

    /* Navegacion superior: siempre visible (SEC_SIEMPRE). */
    CREAR_CONTROLE("tituloPrincipal", "STATIC", "Costo de viaje en vehiculo",
                   SS_LEFT, 10, 10, 400, 24, 0, SEC_SIEMPRE);
    CREAR_CONTROLE("botonNavViaje", "BUTTON", "Calcular viaje",
                   BS_PUSHBUTTON | WS_TABSTOP, 430, 6, 160, 32, IDC_NAV_VIAJE, SEC_SIEMPRE);
    CREAR_CONTROLE("botonNavVehiculos", "BUTTON", "Vehiculos",
                   BS_PUSHBUTTON | WS_TABSTOP, 600, 6, 160, 32, IDC_NAV_VEHICULOS, SEC_SIEMPRE);
    CREAR_CONTROLE("botonNavCombustibles", "BUTTON", "Combustibles",
                   BS_PUSHBUTTON | WS_TABSTOP, 770, 6, 160, 32, IDC_NAV_COMBUSTIBLES, SEC_SIEMPRE);

    /* ---------- Seccion Viaje (seccion inicial) ---------- */
    CREAR_CONTROLE("viajeEtiquetaVehiculos", "STATIC", "Vehiculo del viaje",
                   SS_LEFT, 10, 52, 390, 20, 0, SEC_VIAJE);
    hViajeLista = CREAR_CONTROLE("viajeListaVehiculos", "LISTBOX", "",
                                 LBS_NOTIFY | WS_BORDER | WS_VSCROLL | WS_TABSTOP,
                                 10, 76, 390, 190, IDC_VIAJE_LISTA, SEC_VIAJE);
    CREAR_CONTROLE("viajeEtiquetaKm", "STATIC", "Cantidad de kilometros del viaje",
                   SS_LEFT, 430, 52, 340, 20, 0, SEC_VIAJE);
    hViajeKm = CREAR_CONTROLE("viajeKm", "EDIT", "",
                              WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                              430, 76, 220, 24, IDC_VIAJE_KM, SEC_VIAJE);
    CREAR_CONTROLE("viajeEtiquetaCiudad", "STATIC", "Porcentaje en ciudad",
                   SS_LEFT, 430, 112, 260, 20, 0, SEC_VIAJE);
    hViajeCiudad = CREAR_CONTROLE("viajeCiudad", "EDIT", "",
                                  WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                  430, 136, 220, 24, IDC_VIAJE_CIUDAD, SEC_VIAJE);
    CREAR_CONTROLE("viajeEtiquetaCarretera", "STATIC", "Porcentaje en carretera",
                   SS_LEFT, 700, 112, 260, 20, 0, SEC_VIAJE);
    hViajeCarretera = CREAR_CONTROLE("viajeCarretera", "EDIT", "",
                                     WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                     700, 136, 220, 24, IDC_VIAJE_CARRETERA, SEC_VIAJE);
    CREAR_CONTROLE("viajeAyudaPorcentajes", "STATIC", "Los porcentajes deben sumar 100.",
                   SS_LEFT, 430, 170, 340, 20, 0, SEC_VIAJE);
    CREAR_CONTROLE("botonCalcularViaje", "BUTTON", "Calcular nuevo viaje",
                   BS_PUSHBUTTON | WS_TABSTOP, 430, 200, 220, 36, IDC_VIAJE_CALCULAR, SEC_VIAJE);
    CREAR_CONTROLE("viajeEtiquetaResultado", "STATIC", "Resultado y desglose por rubro",
                   SS_LEFT, 10, 282, 500, 20, 0, SEC_VIAJE);
    hViajeResultado = CREAR_CONTROLE("viajeResultado", "EDIT", "Sin calcular todavia.",
                                     WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
                                     10, 306, 990, 400, IDC_VIAJE_RESULTADO, SEC_VIAJE);

    /* ---------- Seccion Combustibles ---------- */
    CREAR_CONTROLE("combEtiquetaLista", "STATIC", "Combustibles registrados",
                   SS_LEFT, 10, 52, 390, 20, 0, SEC_COMBUSTIBLES);
    hCombLista = CREAR_CONTROLE("combLista", "LISTBOX", "",
                                LBS_NOTIFY | WS_BORDER | WS_VSCROLL | WS_TABSTOP,
                                10, 76, 390, 260, IDC_COMB_LISTA, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("combAyuda", "STATIC",
                   "Seleccione un combustible para editarlo o borrarlo. Para crear uno nuevo, complete los campos y pulse Crear.",
                   SS_LEFT, 10, 344, 560, 40, 0, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("combEtiquetaNombre", "STATIC", "Nombre del combustible",
                   SS_LEFT, 430, 52, 300, 20, 0, SEC_COMBUSTIBLES);
    hCombNombre = CREAR_CONTROLE("combNombre", "EDIT", "",
                                 WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                 430, 76, 340, 24, IDC_COMB_NOMBRE, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("combEtiquetaPrecio", "STATIC", "Precio por galon",
                   SS_LEFT, 430, 116, 300, 20, 0, SEC_COMBUSTIBLES);
    hCombPrecio = CREAR_CONTROLE("combPrecio", "EDIT", "",
                                 WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                 430, 140, 220, 24, IDC_COMB_PRECIO, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("botonCrearCombustible", "BUTTON", "Crear",
                   BS_PUSHBUTTON | WS_TABSTOP, 430, 190, 140, 34, IDC_COMB_CREAR, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("botonEditarCombustible", "BUTTON", "Guardar cambios",
                   BS_PUSHBUTTON | WS_TABSTOP, 580, 190, 150, 34, IDC_COMB_EDITAR, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("botonBorrarCombustible", "BUTTON", "Borrar",
                   BS_PUSHBUTTON | WS_TABSTOP, 740, 190, 140, 34, IDC_COMB_BORRAR, SEC_COMBUSTIBLES);
    CREAR_CONTROLE("botonLimpiarCombustible", "BUTTON", "Limpiar",
                   BS_PUSHBUTTON | WS_TABSTOP, 890, 190, 110, 34, IDC_COMB_LIMPIAR, SEC_COMBUSTIBLES);

    /* ---------- Seccion Vehiculos ---------- */
    CREAR_CONTROLE("vehEtiquetaLista", "STATIC", "Vehiculos registrados",
                   SS_LEFT, 10, 52, 340, 20, 0, SEC_VEHICULOS);
    hVehLista = CREAR_CONTROLE("vehLista", "LISTBOX", "",
                               LBS_NOTIFY | WS_BORDER | WS_VSCROLL | WS_TABSTOP,
                               10, 76, 340, 560, IDC_VEH_LISTA, SEC_VEHICULOS);
    CREAR_CONTROLE("vehAyuda", "STATIC",
                   "Seleccione un vehiculo para editarlo o borrarlo.",
                   SS_LEFT, 10, 644, 340, 20, 0, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaPlaca", "STATIC", "Placa", SS_LEFT, 380, 52, 160, 18, 0, SEC_VEHICULOS);
    hVehPlaca = CREAR_CONTROLE("vehPlaca", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                               380, 72, 170, 24, IDC_VEH_PLACA, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaCombustible", "STATIC", "Combustible", SS_LEFT, 690, 52, 200, 18, 0, SEC_VEHICULOS);
    hVehCombustible = CREAR_CONTROLE("vehCombustible", "COMBOBOX", "",
                                     CBS_DROPDOWNLIST | WS_BORDER | WS_VSCROLL | WS_TABSTOP,
                                     690, 72, 270, 160, IDC_VEH_COMBUSTIBLE, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaSeguro", "STATIC", "Seguro por anio", SS_LEFT, 380, 112, 200, 18, 0, SEC_VEHICULOS);
    hVehSeguro = CREAR_CONTROLE("vehSeguro", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                380, 132, 200, 24, IDC_VEH_SEGURO, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaMatricula", "STATIC", "Matricula e impuestos por anio", SS_LEFT, 690, 112, 280, 18, 0, SEC_VEHICULOS);
    hVehMatricula = CREAR_CONTROLE("vehMatricula", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                   690, 132, 200, 24, IDC_VEH_MATRICULA, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaCompra", "STATIC", "Precio de compra", SS_LEFT, 380, 172, 200, 18, 0, SEC_VEHICULOS);
    hVehCompra = CREAR_CONTROLE("vehCompra", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                380, 192, 200, 24, IDC_VEH_COMPRA, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaResidual", "STATIC", "Valor residual", SS_LEFT, 690, 172, 200, 18, 0, SEC_VEHICULOS);
    hVehResidual = CREAR_CONTROLE("vehResidual", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                  690, 192, 200, 24, IDC_VEH_RESIDUAL, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaAnios", "STATIC", "Anios de vida util", SS_LEFT, 380, 232, 200, 18, 0, SEC_VEHICULOS);
    hVehAnios = CREAR_CONTROLE("vehAnios", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                               380, 252, 200, 24, IDC_VEH_ANIOS, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaKmAnuales", "STATIC", "Kilometros anuales esperados", SS_LEFT, 690, 232, 280, 18, 0, SEC_VEHICULOS);
    hVehKmAnuales = CREAR_CONTROLE("vehKmAnuales", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                   690, 252, 200, 24, IDC_VEH_KMANUALES, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaLimpieza", "STATIC", "Limpieza por mes", SS_LEFT, 380, 292, 200, 18, 0, SEC_VEHICULOS);
    hVehLimpieza = CREAR_CONTROLE("vehLimpieza", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                  380, 312, 200, 24, IDC_VEH_LIMPIEZA, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaImprevistos", "STATIC", "Imprevistos por anio", SS_LEFT, 690, 292, 240, 18, 0, SEC_VEHICULOS);
    hVehImprevistos = CREAR_CONTROLE("vehImprevistos", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                     690, 312, 200, 24, IDC_VEH_IMPREVISTOS, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaRendCiudad", "STATIC", "Rendimiento ciudad (km/galon)", SS_LEFT, 380, 352, 280, 18, 0, SEC_VEHICULOS);
    hVehRendCiudad = CREAR_CONTROLE("vehRendCiudad", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                    380, 372, 200, 24, IDC_VEH_REND_CIUDAD, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaRendCarretera", "STATIC", "Rendimiento carretera (km/galon)", SS_LEFT, 690, 352, 290, 18, 0, SEC_VEHICULOS);
    hVehRendCarretera = CREAR_CONTROLE("vehRendCarretera", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                       690, 372, 200, 24, IDC_VEH_REND_CARRETERA, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaMantKm", "STATIC", "Mantenimiento por km", SS_LEFT, 380, 412, 240, 18, 0, SEC_VEHICULOS);
    hVehMantKm = CREAR_CONTROLE("vehMantKm", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                380, 432, 200, 24, IDC_VEH_MANT_KM, SEC_VEHICULOS);
    CREAR_CONTROLE("vehEtiquetaNeumaticos", "STATIC", "Neumaticos por km", SS_LEFT, 690, 412, 200, 18, 0, SEC_VEHICULOS);
    hVehNeumaticos = CREAR_CONTROLE("vehNeumaticos", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                    690, 432, 200, 24, IDC_VEH_NEUMATICOS, SEC_VEHICULOS);

    CREAR_CONTROLE("vehEtiquetaMantPesado", "STATIC", "Mantenimiento pesado cada 100000 km", SS_LEFT, 380, 472, 340, 18, 0, SEC_VEHICULOS);
    hVehMantPesado = CREAR_CONTROLE("vehMantPesado", "EDIT", "", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                    380, 492, 200, 24, IDC_VEH_MANT_PESADO, SEC_VEHICULOS);

    CREAR_CONTROLE("botonCrearVehiculo", "BUTTON", "Crear",
                   BS_PUSHBUTTON | WS_TABSTOP, 380, 540, 140, 34, IDC_VEH_CREAR, SEC_VEHICULOS);
    CREAR_CONTROLE("botonEditarVehiculo", "BUTTON", "Guardar cambios",
                   BS_PUSHBUTTON | WS_TABSTOP, 530, 540, 150, 34, IDC_VEH_EDITAR, SEC_VEHICULOS);
    CREAR_CONTROLE("botonBorrarVehiculo", "BUTTON", "Borrar",
                   BS_PUSHBUTTON | WS_TABSTOP, 690, 540, 140, 34, IDC_VEH_BORRAR, SEC_VEHICULOS);
    CREAR_CONTROLE("botonLimpiarVehiculo", "BUTTON", "Limpiar",
                   BS_PUSHBUTTON | WS_TABSTOP, 840, 540, 120, 34, IDC_VEH_LIMPIAR, SEC_VEHICULOS);

    refrescarListas();

    /* La seccion inicial debe ser Viaje: se muestra explicitamente y
       se ocultan las demas antes de que la ventana se haga visible. */
    mostrarSeccion(SEC_VIAJE);

    escribirLog("WM_CREATE: fin de creacion de controles.");
    return 0;
}

/* ------------------------------------------------------------------ */
/* Procedimiento de ventana                                           */
/* ------------------------------------------------------------------ */
static LRESULT CALLBACK procedimientoVentana(HWND hwnd, UINT mensaje, WPARAM wParam, LPARAM lParam)
{
    switch (mensaje) {
        case WM_CREATE:
            return crearControlesDeLaVentana(hwnd);

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int codigoNotificacion = HIWORD(wParam);

            switch (id) {
                case IDC_NAV_VIAJE:
                    mostrarSeccion(SEC_VIAJE);
                    refrescarListas();
                    return 0;
                case IDC_NAV_VEHICULOS:
                    mostrarSeccion(SEC_VEHICULOS);
                    refrescarListas();
                    return 0;
                case IDC_NAV_COMBUSTIBLES:
                    mostrarSeccion(SEC_COMBUSTIBLES);
                    refrescarListas();
                    return 0;

                case IDC_COMB_LISTA:
                    if (codigoNotificacion == LBN_SELCHANGE) {
                        int indice = (int)SendMessageA(hCombLista, LB_GETCURSEL, 0, 0);
                        if (indice >= 0) {
                            cargarCombustibleEnFormulario(indice);
                        }
                    }
                    return 0;
                case IDC_COMB_CREAR:
                    crearCombustible(hwnd);
                    return 0;
                case IDC_COMB_EDITAR:
                    editarCombustible(hwnd);
                    return 0;
                case IDC_COMB_BORRAR:
                    borrarCombustible(hwnd);
                    return 0;
                case IDC_COMB_LIMPIAR:
                    limpiarFormularioCombustible();
                    return 0;

                case IDC_VEH_LISTA:
                    if (codigoNotificacion == LBN_SELCHANGE) {
                        int indice = (int)SendMessageA(hVehLista, LB_GETCURSEL, 0, 0);
                        if (indice >= 0) {
                            cargarVehiculoEnFormulario(indice);
                        }
                    }
                    return 0;
                case IDC_VEH_CREAR:
                    crearVehiculo(hwnd);
                    return 0;
                case IDC_VEH_EDITAR:
                    editarVehiculo(hwnd);
                    return 0;
                case IDC_VEH_BORRAR:
                    borrarVehiculo(hwnd);
                    return 0;
                case IDC_VEH_LIMPIAR:
                    limpiarFormularioVehiculo();
                    return 0;

                case IDC_VIAJE_CALCULAR:
                    calcularViajeDesdeGui(hwnd);
                    return 0;
                default:
                    break;
            }
            return DefWindowProcA(hwnd, mensaje, wParam, lParam);
        }

        case WM_SIZE:
            /* No se pinta nada aqui: los controles hijos se conservan. */
            return DefWindowProcA(hwnd, mensaje, wParam, lParam);

        case WM_PAINT:
            /* Sin pintura propia que tape a los controles hijos. */
            return DefWindowProcA(hwnd, mensaje, wParam, lParam);

        case WM_ERASEBKGND:
            /* Se delega el borrado estandar; no se retorna un valor
               que salte la pintura de los controles hijos. */
            return DefWindowProcA(hwnd, mensaje, wParam, lParam);

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcA(hwnd, mensaje, wParam, lParam);
    }
}

/* ------------------------------------------------------------------ */
/* Punto de entrada                                                   */
/* ------------------------------------------------------------------ */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEX wc;
    HWND hwnd;
    RECT rectCliente;
    int anchoVentana;
    int altoVentana;
    INITCOMMONCONTROLSEX controlesComunes;
    char mensaje[512];

    /* hPrevInstance ya no se usa en Win32; lpCmdLine no se interpreta.
       La instancia valida es hInstance y se usa en la clase, en la
       ventana principal y en la creacion de cada control. */
    (void)hPrevInstance;
    (void)lpCmdLine;

    g_hInstance = hInstance;
    inicializarRutaLog();
    escribirLog("Arranque del programa.");

    /* Antes de crear cualquier ventana o control. */
    memset(&controlesComunes, 0, sizeof(controlesComunes));
    controlesComunes.dwSize = sizeof(controlesComunes);
    controlesComunes.dwICC = ICC_WIN95_CLASSES;
    if (!InitCommonControlsEx(&controlesComunes)) {
        snprintf(mensaje, sizeof(mensaje),
                 "InitCommonControlsEx fallo. GetLastError=%lu", (unsigned long)GetLastError());
        escribirLog(mensaje);
        MessageBoxA(NULL, mensaje, "Error de interfaz", MB_OK | MB_ICONERROR);
        return 1;
    }
    escribirLog("InitCommonControlsEx: OK.");

    g_cantidadCombustibles = cargarCombustibles(g_combustibles, MAX_COMBUSTIBLES);
    g_cantidadVehiculos = cargarVehiculos(g_vehiculos, MAX_VEHICULOS);
    snprintf(mensaje, sizeof(mensaje),
             "Datos cargados: %d combustibles, %d vehiculos.",
             g_cantidadCombustibles, g_cantidadVehiculos);
    escribirLog(mensaje);

    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = procedimientoVentana;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconA(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "CostosViajePrincipal";
    wc.hIconSm = LoadIconA(NULL, IDI_APPLICATION);

    if (!RegisterClassExA(&wc)) {
        snprintf(mensaje, sizeof(mensaje),
                 "RegisterClassEx fallo. GetLastError=%lu", (unsigned long)GetLastError());
        escribirLog(mensaje);
        MessageBoxA(NULL, mensaje, "Error de interfaz", MB_OK | MB_ICONERROR);
        return 1;
    }
    escribirLog("RegisterClassEx: OK.");

    rectCliente.left = 0;
    rectCliente.top = 0;
    rectCliente.right = ANCHO_VENTANA;
    rectCliente.bottom = ALTO_VENTANA;
    AdjustWindowRectEx(&rectCliente, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                       FALSE, 0);
    anchoVentana = rectCliente.right - rectCliente.left;
    altoVentana = rectCliente.bottom - rectCliente.top;

    hwnd = CreateWindowExA(0, wc.lpszClassName, "Costo de viaje",
                           WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                           CW_USEDEFAULT, CW_USEDEFAULT, anchoVentana, altoVentana,
                           NULL, NULL, hInstance, NULL);
    if (hwnd == NULL) {
        snprintf(mensaje, sizeof(mensaje),
                 "CreateWindowEx de la ventana principal fallo. GetLastError=%lu",
                 (unsigned long)GetLastError());
        escribirLog(mensaje);
        MessageBoxA(NULL, mensaje, "Error de interfaz", MB_OK | MB_ICONERROR);
        return 1;
    }
    escribirLog("Ventana principal creada.");

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    {
        MSG mensajeWin;
        while (GetMessageA(&mensajeWin, NULL, 0, 0) > 0) {
            TranslateMessage(&mensajeWin);
            DispatchMessageA(&mensajeWin);
        }
    }

    escribirLog("Fin del programa.");
    return 0;
}
