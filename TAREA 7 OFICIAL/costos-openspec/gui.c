#include <windows.h>
#include <commctrl.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windowsx.h>

#include "calculo.h"
#include "combustible.h"
#include "gui.h"
#include "vehiculo.h"

/* Identificadores de controles. */
#define IDC_NAV_VEHICULOS 1001
#define IDC_NAV_COMBUSTIBLES 1002
#define IDC_NAV_CALCULO 1003

#define IDC_COMB_LISTA 1100
#define IDC_COMB_NOMBRE 1101
#define IDC_COMB_PRECIO 1102
#define IDC_COMB_NUEVO 1103
#define IDC_COMB_GUARDAR 1104
#define IDC_COMB_BORRAR 1105

#define IDC_VEH_LISTA 1200
#define IDC_VEH_PLACA 1201
#define IDC_VEH_MARCA 1202
#define IDC_VEH_MODELO 1203
#define IDC_VEH_ANIO 1204
#define IDC_VEH_COMBO_COMBUSTIBLE 1205
#define IDC_VEH_RENDIMIENTO_CIUDAD 1206
#define IDC_VEH_RENDIMIENTO_CARRETERA 1207
#define IDC_VEH_KM_ANUALES 1208
#define IDC_VEH_SEGURO 1209
#define IDC_VEH_MATRICULA 1210
#define IDC_VEH_PRECIO_COMPRA 1211
#define IDC_VEH_VALOR_RESIDUAL 1212
#define IDC_VEH_ANIOS_VIDA 1213
#define IDC_VEH_LIMPIEZA 1214
#define IDC_VEH_MANTENIMIENTO 1215
#define IDC_VEH_IMPREVISTOS 1216
#define IDC_VEH_NEUMATICOS 1217
#define IDC_VEH_PESADO 1218
#define IDC_VEH_NUEVO 1219
#define IDC_VEH_GUARDAR 1220
#define IDC_VEH_BORRAR 1221

#define IDC_CALC_COMBO_VEHICULO 1300
#define IDC_CALC_KM 1301
#define IDC_CALC_PORCENTAJE_CIUDAD 1302
#define IDC_CALC_PORCENTAJE_CARRETERA 1303
#define IDC_CALC_CALCULAR 1304
#define IDC_CALC_LISTA 1305
#define IDC_CALC_COSTO_KM 1306
#define IDC_CALC_COSTO_VIAJE 1307
#define IDC_CALC_CONTEXTO 1308

#define MAX_CONTROLES_SECCION 96
#define LARGO_TEXTO_CONTROL 512

/* Secciones de la ventana. */
#define SEC_VEHICULOS 0
#define SEC_COMBUSTIBLES 1
#define SEC_CALCULO 2

static HFONT fuenteControles;
static HWND controlesVehiculos[MAX_CONTROLES_SECCION];
static int cantidadControlesVehiculos;
static HWND controlesCombustibles[MAX_CONTROLES_SECCION];
static int cantidadControlesCombustibles;
static HWND controlesCalculo[MAX_CONTROLES_SECCION];
static int cantidadControlesCalculo;

/* Estado de los formularios (decision 5 del design.md). */
static int codigoCombustibleOriginal;
static int editandoVehiculo;
static char placaOriginal[LARGO_PLACA];

/* Controles de combustibles. */
static HWND hListaCombustibles;
static HWND hNombreCombustible;
static HWND hPrecioCombustible;

/* Controles de vehiculos. */
static HWND hListaVehiculos;
static HWND hPlaca;
static HWND hMarca;
static HWND hModelo;
static HWND hAnio;
static HWND hComboCombustible;
static HWND hRendimientoCiudad;
static HWND hRendimientoCarretera;
static HWND hKmAnuales;
static HWND hSeguro;
static HWND hMatricula;
static HWND hPrecioCompra;
static HWND hValorResidual;
static HWND hAniosVida;
static HWND hLimpieza;
static HWND hMantenimiento;
static HWND hImprevistos;
static HWND hNeumaticos;
static HWND hPesado;

/* Controles de calculo. */
static HWND hComboVehiculo;
static HWND hKmViaje;
static HWND hPorcentajeCiudad;
static HWND hPorcentajeCarretera;
static HWND hListaResultados;
static HWND hEtiquetaCostoKm;
static HWND hEtiquetaCostoViaje;
static HWND hEtiquetaContexto;

/* ---------- Creacion de controles ---------- */

static void registrarControl(int seccion, HWND control)
{
    HWND *controles = NULL;
    int *cantidad = NULL;
    int maximo = MAX_CONTROLES_SECCION;

    if (control == NULL) {
        return;
    }
    if (seccion == SEC_VEHICULOS) {
        controles = controlesVehiculos;
        cantidad = &cantidadControlesVehiculos;
    } else if (seccion == SEC_COMBUSTIBLES) {
        controles = controlesCombustibles;
        cantidad = &cantidadControlesCombustibles;
    } else if (seccion == SEC_CALCULO) {
        controles = controlesCalculo;
        cantidad = &cantidadControlesCalculo;
    }
    if (controles != NULL && cantidad != NULL && *cantidad < maximo) {
        controles[*cantidad] = control;
        (*cantidad)++;
    }
}

/* ---------- Registro gui_log.txt junto al .exe ---------- */

static char rutaLogGui[MAX_PATH];
static int logGuiInicializado;

static void inicializarLogGui(void)
{
    DWORD longitud;
    char *separador;
    FILE *archivo;

    if (logGuiInicializado) {
        return;
    }
    logGuiInicializado = 1;
    rutaLogGui[0] = '\0';
    longitud = GetModuleFileNameA(NULL, rutaLogGui, (DWORD)sizeof(rutaLogGui));
    if (longitud == 0 || longitud >= sizeof(rutaLogGui)) {
        snprintf(rutaLogGui, sizeof(rutaLogGui), "%s", "gui_log.txt");
    } else {
        separador = strrchr(rutaLogGui, '\\');
        if (separador != NULL) {
            snprintf(separador + 1, sizeof(rutaLogGui) - (size_t)(separador + 1 - rutaLogGui),
                     "%s", "gui_log.txt");
        } else {
            snprintf(rutaLogGui, sizeof(rutaLogGui), "%s", "gui_log.txt");
        }
    }
    archivo = fopen(rutaLogGui, "w");
    if (archivo != NULL) {
        fprintf(archivo, "gui_log.txt - inicio de la GUI (ruta: %s)\n", rutaLogGui);
        fclose(archivo);
    }
}

static void registrarLogGui(const char *formato, ...)
{
    va_list argumentos;
    FILE *archivo;

    if (formato == NULL) {
        return;
    }
    if (!logGuiInicializado) {
        inicializarLogGui();
    }
    archivo = fopen(rutaLogGui, "a");
    if (archivo == NULL) {
        return;
    }
    va_start(argumentos, formato);
    vfprintf(archivo, formato, argumentos);
    va_end(argumentos);
    fputc('\n', archivo);
    fclose(archivo);
}

static HWND crearControl(HWND padre, int seccion, const char *clase, const char *titulo, DWORD estilo,
                         int x, int y, int ancho, int alto, int id)
{
    DWORD error;
    HWND control = CreateWindowExA(0, clase, titulo, estilo, x, y, ancho, alto,
                                   padre, (HMENU)(INT_PTR)id, NULL, NULL);
    error = GetLastError();
    if (control != NULL) {
        registrarLogGui("OK    CreateWindowExA clase=%s titulo=%s id=%d hwnd=%p",
                        clase != NULL ? clase : "(null)",
                        titulo != NULL ? titulo : "(null)", id, (void *)control);
        if (fuenteControles != NULL) {
            SendMessageA(control, WM_SETFONT, (WPARAM)fuenteControles, TRUE);
        }
    } else {
        registrarLogGui("FALLO CreateWindowExA clase=%s titulo=%s id=%d GetLastError=%lu",
                        clase != NULL ? clase : "(null)",
                        titulo != NULL ? titulo : "(null)", id, (unsigned long)error);
    }
    if (seccion >= 0) {
        registrarControl(seccion, control);
    }
    return control;
}

static HWND crearEtiqueta(HWND padre, int seccion, const char *titulo, int x, int y, int ancho, int alto)
{
    return crearControl(padre, seccion, "STATIC", titulo, WS_CHILD | WS_VISIBLE | SS_LEFT,
                        x, y, ancho, alto, -1);
}

static HWND crearGrupo(HWND padre, int seccion, const char *titulo, int x, int y, int ancho, int alto)
{
    return crearControl(padre, seccion, "BUTTON", titulo, WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
                        x, y, ancho, alto, -1);
}

static HWND crearEdicion(HWND padre, int seccion, int id, int x, int y, int ancho, int limiteTexto)
{
    HWND control = crearControl(padre, seccion, "EDIT", "",
                                WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                                x, y, ancho, 24, id);
    if (control != NULL && limiteTexto > 0) {
        SendMessageA(control, EM_SETLIMITTEXT, (WPARAM)limiteTexto, 0);
    }
    return control;
}

static HWND crearBoton(HWND padre, int seccion, const char *titulo, int id, int x, int y, int ancho)
{
    return crearControl(padre, seccion, "BUTTON", titulo,
                        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                        x, y, ancho, 32, id);
}

static HWND crearCampo(HWND padre, int seccion, const char *etiqueta, int id, int limiteTexto,
                       int xEtiqueta, int xEdicion, int y, int anchoEtiqueta, int anchoEdicion)
{
    crearEtiqueta(padre, seccion, etiqueta, xEtiqueta, y + 3, anchoEtiqueta, 20);
    return crearEdicion(padre, seccion, id, xEdicion, y, anchoEdicion, limiteTexto);
}

/* ---------- Captura y analisis desde controles ---------- */

static int obtenerTexto(HWND control, char *destino, int capacidad)
{
    int longitud;

    if (control == NULL || destino == NULL || capacidad <= 0) {
        return 0;
    }
    longitud = GetWindowTextA(control, destino, capacidad);
    destino[capacidad - 1] = '\0';
    return longitud;
}

static char *recortarEspacios(char *texto)
{
    char *inicio = texto;
    char *fin;

    while (*inicio != '\0' && isspace((unsigned char)*inicio)) {
        inicio++;
    }
    fin = inicio + strlen(inicio);
    while (fin > inicio && isspace((unsigned char)*(fin - 1))) {
        fin--;
        *fin = '\0';
    }
    return inicio;
}

static int analizarEntero(const char *texto, int *valor)
{
    char copia[LARGO_TEXTO_CONTROL];
    char *inicio;
    char *fin;
    long numero;

    if (texto == NULL || valor == NULL) {
        return 0;
    }
    snprintf(copia, sizeof(copia), "%s", texto);
    inicio = recortarEspacios(copia);
    if (inicio[0] == '\0') {
        return 0;
    }
    errno = 0;
    numero = strtol(inicio, &fin, 10);
    if (errno == ERANGE || fin == inicio || fin[0] != '\0' || numero < INT_MIN || numero > INT_MAX) {
        return 0;
    }
    *valor = (int)numero;
    return 1;
}

static int analizarDecimal(const char *texto, double *valor)
{
    char copia[LARGO_TEXTO_CONTROL];
    char *inicio;
    char *coma;
    char *punto;
    char *fin;
    double numero;

    if (texto == NULL || valor == NULL) {
        return 0;
    }
    snprintf(copia, sizeof(copia), "%s", texto);
    inicio = recortarEspacios(copia);
    coma = strchr(inicio, ',');
    punto = strchr(inicio, '.');
    if (coma != NULL && punto == NULL) {
        *coma = '.'; /* Acepta la coma decimal habitual en espanol. */
    }
    if (inicio[0] == '\0') {
        return 0;
    }
    errno = 0;
    numero = strtod(inicio, &fin);
    if (errno == ERANGE || fin == inicio || fin[0] != '\0' || !isfinite(numero)) {
        return 0;
    }
    *valor = numero;
    return 1;
}

static void mostrarMensajeError(HWND padre, const char *mensaje)
{
    MessageBoxA(padre, mensaje, "Datos invalidos", MB_OK | MB_ICONERROR);
}

static int leerEnteroControl(HWND padre, HWND control, const char *etiqueta, int *valor)
{
    char texto[LARGO_TEXTO_CONTROL];
    char mensaje[256];

    obtenerTexto(control, texto, sizeof(texto));
    if (analizarEntero(texto, valor)) {
        return 1;
    }
    snprintf(mensaje, sizeof(mensaje), "El campo %s debe ser un numero entero valido.", etiqueta);
    mostrarMensajeError(padre, mensaje);
    SetFocus(control);
    return 0;
}

static int leerDecimalControl(HWND padre, HWND control, const char *etiqueta, double *valor)
{
    char texto[LARGO_TEXTO_CONTROL];
    char mensaje[256];

    obtenerTexto(control, texto, sizeof(texto));
    if (analizarDecimal(texto, valor)) {
        return 1;
    }
    snprintf(mensaje, sizeof(mensaje), "El campo %s debe ser un numero valido.", etiqueta);
    mostrarMensajeError(padre, mensaje);
    SetFocus(control);
    return 0;
}

static int leerTextoObligatorio(HWND padre, HWND control, const char *etiqueta,
                                char *destino, int capacidad)
{
    char mensaje[256];

    if (obtenerTexto(control, destino, capacidad) > 0 && recortarEspacios(destino)[0] != '\0') {
        return 1;
    }
    snprintf(mensaje, sizeof(mensaje), "El campo %s es obligatorio.", etiqueta);
    mostrarMensajeError(padre, mensaje);
    SetFocus(control);
    return 0;
}

static void fijarEntero(HWND control, int valor)
{
    char texto[32];

    snprintf(texto, sizeof(texto), "%d", valor);
    SetWindowTextA(control, texto);
}

static void fijarDecimal(HWND control, double valor)
{
    char texto[64];

    snprintf(texto, sizeof(texto), "%.2f", valor);
    SetWindowTextA(control, texto);
}

/* ---------- Mensajes de error del dominio ---------- */

static void mostrarErrorCombustible(HWND padre, int estado)
{
    const char *mensaje;

    switch (estado) {
        case COMB_ERROR_DATOS_INVALIDOS:
            mensaje = "El nombre no puede estar vacio y el precio por galon debe ser mayor que cero.";
            break;
        case COMB_ERROR_NOMBRE_DUPLICADO:
            mensaje = "Ya existe un combustible con ese nombre.";
            break;
        case COMB_ERROR_NO_EXISTE:
            mensaje = "No existe un combustible con ese codigo.";
            break;
        case COMB_ERROR_LLENO:
            mensaje = "Se alcanzo el maximo de combustibles (20).";
            break;
        case COMB_ERROR_GUARDADO:
            mensaje = "No se pudo guardar en el archivo de combustibles.";
            break;
        default:
            mensaje = "Ocurrio un error inesperado.";
            break;
    }
    mostrarMensajeError(padre, mensaje);
}

static void mostrarErrorVehiculo(HWND padre, int estado)
{
    const char *mensaje;

    switch (estado) {
        case VEH_ERROR_DATOS_INVALIDOS:
            mensaje = "Datos invalidos. Revise que los montos no sean negativos, que el precio de compra no sea menor que el valor residual y que rendimientos, km anuales esperados y anios de vida util sean mayores que cero.";
            break;
        case VEH_ERROR_PLACA_DUPLICADA:
            mensaje = "Ya existe un vehiculo con esa placa.";
            break;
        case VEH_ERROR_NO_EXISTE:
            mensaje = "No existe un vehiculo con esa placa.";
            break;
        case VEH_ERROR_LLENO:
            mensaje = "Se alcanzo el maximo de vehiculos (100).";
            break;
        case VEH_ERROR_GUARDADO:
            mensaje = "No se pudo guardar en el archivo de vehiculos.";
            break;
        default:
            mensaje = "Ocurrio un error inesperado.";
            break;
    }
    mostrarMensajeError(padre, mensaje);
}

static void mostrarErrorCalculo(HWND padre, int estado)
{
    const char *mensaje;

    switch (estado) {
        case CALC_ERROR_KM_INVALIDO:
            mensaje = "Los kilometros del viaje deben ser mayores que cero.";
            break;
        case CALC_ERROR_PORCENTAJES:
            mensaje = "Los porcentajes deben estar entre 0 y 100 y sumar 100.";
            break;
        default:
            mensaje = "Datos invalidos para realizar el calculo.";
            break;
    }
    mostrarMensajeError(padre, mensaje);
}

/* ---------- Listas y combos (copias defensivas, decision 6) ---------- */

static void agregarColumna(HWND lista, int columna, const char *titulo, int ancho)
{
    LVCOLUMN col;

    memset(&col, 0, sizeof(col));
    col.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
    col.fmt = LVCFMT_LEFT;
    col.cx = ancho;
    col.pszText = (char *)titulo;
    col.iSubItem = columna;
    ListView_InsertColumn(lista, columna, &col);
}

static void fijarCelda(HWND lista, int fila, int columna, const char *texto)
{
    ListView_SetItemText(lista, fila, columna, (char *)texto);
}

static void insertarFila(HWND lista, int fila, const char *textoColumna0)
{
    LVITEM item;

    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = fila;
    item.iSubItem = 0;
    item.pszText = (char *)textoColumna0;
    ListView_InsertItem(lista, &item);
}

static void refrescarCombustibles(void)
{
    char texto[LARGO_TEXTO_CONTROL];
    int i;

    ListView_DeleteAllItems(hListaCombustibles);
    SendMessageA(hComboCombustible, CB_RESETCONTENT, 0, 0);
    for (i = 0; i < combustible_cantidad(); i++) {
        Combustible copia = *combustible_obtener(i);
        LRESULT indiceCombo;

        snprintf(texto, sizeof(texto), "%d", copia.codigo);
        insertarFila(hListaCombustibles, i, texto);
        fijarCelda(hListaCombustibles, i, 1, copia.nombre);
        snprintf(texto, sizeof(texto), "%.2f", copia.precioGalon);
        fijarCelda(hListaCombustibles, i, 2, texto);

        indiceCombo = SendMessageA(hComboCombustible, CB_ADDSTRING, 0, (LPARAM)copia.nombre);
        if (indiceCombo != CB_ERR) {
            SendMessageA(hComboCombustible, CB_SETITEMDATA, (WPARAM)indiceCombo, (LPARAM)copia.codigo);
        }
    }
}

static void refrescarVehiculos(void)
{
    char texto[LARGO_TEXTO_CONTROL];
    int i;

    ListView_DeleteAllItems(hListaVehiculos);
    SendMessageA(hComboVehiculo, CB_RESETCONTENT, 0, 0);
    if (vehiculo_cantidad() > 0) {
        SendMessageA(hComboVehiculo, CB_SETCURSEL, (WPARAM)-1, 0);
    }
    for (i = 0; i < vehiculo_cantidad(); i++) {
        Vehiculo copia = *vehiculo_obtener(i);
        const Combustible *combustible = combustible_buscar_por_codigo(copia.codigoCombustible);
        char nombreCombustible[LARGO_NOMBRE_COMBUSTIBLE];
        LRESULT indiceCombo;

        if (combustible != NULL) {
            snprintf(nombreCombustible, sizeof(nombreCombustible), "%s", combustible->nombre);
        } else {
            snprintf(nombreCombustible, sizeof(nombreCombustible), "%s", "(sin combustible)");
        }

        insertarFila(hListaVehiculos, i, copia.placa);
        fijarCelda(hListaVehiculos, i, 1, copia.marca);
        fijarCelda(hListaVehiculos, i, 2, copia.modelo);
        snprintf(texto, sizeof(texto), "%d", copia.anio);
        fijarCelda(hListaVehiculos, i, 3, texto);
        fijarCelda(hListaVehiculos, i, 4, nombreCombustible);

        indiceCombo = SendMessageA(hComboVehiculo, CB_ADDSTRING, 0, (LPARAM)copia.placa);
        if (indiceCombo != CB_ERR) {
            SendMessageA(hComboVehiculo, CB_SETITEMDATA, (WPARAM)indiceCombo, (LPARAM)i);
        }
    }
}

static void refrescarListas(void)
{
    refrescarCombustibles();
    refrescarVehiculos();
}

static void seleccionarComboPorCodigoCombustible(int codigo)
{
    int total = (int)SendMessageA(hComboCombustible, CB_GETCOUNT, 0, 0);
    int i;

    for (i = 0; i < total; i++) {
        int guardado = (int)SendMessageA(hComboCombustible, CB_GETITEMDATA, (WPARAM)i, 0);
        if (guardado == codigo) {
            SendMessageA(hComboCombustible, CB_SETCURSEL, (WPARAM)i, 0);
            return;
        }
    }
}

/* ---------- Seccion de combustibles ---------- */

static void limpiarFormularioCombustible(void)
{
    codigoCombustibleOriginal = 0;
    SetWindowTextA(hNombreCombustible, "");
    SetWindowTextA(hPrecioCombustible, "");
}

static void guardarCombustible(HWND padre)
{
    char nombre[LARGO_NOMBRE_COMBUSTIBLE];
    double precioGalon;
    int codigoCreado = 0;
    int estado;

    if (!leerTextoObligatorio(padre, hNombreCombustible, "Nombre", nombre, sizeof(nombre))) {
        return;
    }
    if (!leerDecimalControl(padre, hPrecioCombustible, "Precio por galon", &precioGalon)) {
        return;
    }
    if (codigoCombustibleOriginal == 0) {
        estado = combustible_crear(nombre, precioGalon, &codigoCreado);
    } else {
        estado = combustible_editar(codigoCombustibleOriginal, nombre, precioGalon);
    }
    if (estado != COMB_OK) {
        mostrarErrorCombustible(padre, estado);
        return;
    }
    limpiarFormularioCombustible();
    refrescarListas();
}

static void borrarCombustible(HWND padre)
{
    int estado;

    if (codigoCombustibleOriginal == 0) {
        mostrarMensajeError(padre, "Seleccione un combustible de la lista.");
        return;
    }
    if (vehiculo_usa_combustible(codigoCombustibleOriginal)) {
        mostrarMensajeError(padre, "Ese combustible esta en uso por al menos un vehiculo y no puede borrarse.");
        return;
    }
    if (MessageBoxA(padre, "Borrar el combustible seleccionado?", "Confirmar",
                    MB_YESNO | MB_ICONQUESTION) != IDYES) {
        return;
    }
    estado = combustible_borrar(codigoCombustibleOriginal);
    if (estado != COMB_OK) {
        mostrarErrorCombustible(padre, estado);
        return;
    }
    limpiarFormularioCombustible();
    refrescarListas();
}

static void alSeleccionarCombustible(int indice)
{
    Combustible copia;

    if (indice < 0 || indice >= combustible_cantidad()) {
        return;
    }
    copia = *combustible_obtener(indice);
    codigoCombustibleOriginal = copia.codigo;
    SetWindowTextA(hNombreCombustible, copia.nombre);
    fijarDecimal(hPrecioCombustible, copia.precioGalon);
}

/* ---------- Seccion de vehiculos ---------- */

static void limpiarFormularioVehiculo(void)
{
    editandoVehiculo = 0;
    placaOriginal[0] = '\0';
    SetWindowTextA(hPlaca, "");
    SetWindowTextA(hMarca, "");
    SetWindowTextA(hModelo, "");
    SetWindowTextA(hAnio, "");
    SendMessageA(hComboCombustible, CB_SETCURSEL, (WPARAM)-1, 0);
    SetWindowTextA(hRendimientoCiudad, "");
    SetWindowTextA(hRendimientoCarretera, "");
    SetWindowTextA(hKmAnuales, "");
    SetWindowTextA(hSeguro, "");
    SetWindowTextA(hMatricula, "");
    SetWindowTextA(hPrecioCompra, "");
    SetWindowTextA(hValorResidual, "");
    SetWindowTextA(hAniosVida, "");
    SetWindowTextA(hLimpieza, "");
    SetWindowTextA(hMantenimiento, "");
    SetWindowTextA(hImprevistos, "");
    SetWindowTextA(hNeumaticos, "");
    SetWindowTextA(hPesado, "");
}

static void cargarFormularioVehiculo(const Vehiculo *copia)
{
    SetWindowTextA(hPlaca, copia->placa);
    SetWindowTextA(hMarca, copia->marca);
    SetWindowTextA(hModelo, copia->modelo);
    fijarEntero(hAnio, copia->anio);
    seleccionarComboPorCodigoCombustible(copia->codigoCombustible);
    fijarDecimal(hRendimientoCiudad, copia->rendimientoCiudad);
    fijarDecimal(hRendimientoCarretera, copia->rendimientoCarretera);
    fijarDecimal(hKmAnuales, copia->kmAnualesEsperados);
    fijarDecimal(hSeguro, copia->seguroAnual);
    fijarDecimal(hMatricula, copia->matriculaImpuestosAnual);
    fijarDecimal(hPrecioCompra, copia->precioCompra);
    fijarDecimal(hValorResidual, copia->valorResidual);
    fijarEntero(hAniosVida, copia->aniosVidaUtil);
    fijarDecimal(hLimpieza, copia->limpiezaMensual);
    fijarDecimal(hMantenimiento, copia->mantenimientoKm);
    fijarDecimal(hImprevistos, copia->imprevistosAnual);
    fijarDecimal(hNeumaticos, copia->neumaticosKm);
    fijarDecimal(hPesado, copia->mantenimientoPesado100k);
}

static void guardarVehiculo(HWND padre)
{
    Vehiculo nuevo;
    int seleccion;
    int codigoCombustible;
    int estado;

    memset(&nuevo, 0, sizeof(nuevo));
    if (!leerTextoObligatorio(padre, hPlaca, "Placa", nuevo.placa, sizeof(nuevo.placa))) return;
    if (!leerTextoObligatorio(padre, hMarca, "Marca", nuevo.marca, sizeof(nuevo.marca))) return;
    if (!leerTextoObligatorio(padre, hModelo, "Modelo", nuevo.modelo, sizeof(nuevo.modelo))) return;
    if (!leerEnteroControl(padre, hAnio, "Anio", &nuevo.anio)) return;

    seleccion = (int)SendMessageA(hComboCombustible, CB_GETCURSEL, 0, 0);
    if (seleccion == CB_ERR) {
        mostrarMensajeError(padre, "Debe seleccionar un combustible. Si no hay ninguno, cree uno primero.");
        SetFocus(hComboCombustible);
        return;
    }
    codigoCombustible = (int)SendMessageA(hComboCombustible, CB_GETITEMDATA, (WPARAM)seleccion, 0);
    if (combustible_buscar_por_codigo(codigoCombustible) == NULL) {
        mostrarMensajeError(padre, "El combustible seleccionado no existe.");
        return;
    }
    nuevo.codigoCombustible = codigoCombustible;

    if (!leerDecimalControl(padre, hRendimientoCiudad, "Rendimiento en ciudad", &nuevo.rendimientoCiudad)) return;
    if (!leerDecimalControl(padre, hRendimientoCarretera, "Rendimiento en carretera", &nuevo.rendimientoCarretera)) return;
    if (!leerDecimalControl(padre, hKmAnuales, "Km anuales esperados", &nuevo.kmAnualesEsperados)) return;
    if (!leerDecimalControl(padre, hSeguro, "Seguro anual", &nuevo.seguroAnual)) return;
    if (!leerDecimalControl(padre, hMatricula, "Matricula e impuestos", &nuevo.matriculaImpuestosAnual)) return;
    if (!leerDecimalControl(padre, hPrecioCompra, "Precio de compra", &nuevo.precioCompra)) return;
    if (!leerDecimalControl(padre, hValorResidual, "Valor residual", &nuevo.valorResidual)) return;
    if (!leerEnteroControl(padre, hAniosVida, "Anios de vida util", &nuevo.aniosVidaUtil)) return;
    if (!leerDecimalControl(padre, hLimpieza, "Limpieza mensual", &nuevo.limpiezaMensual)) return;
    if (!leerDecimalControl(padre, hMantenimiento, "Mantenimiento por km", &nuevo.mantenimientoKm)) return;
    if (!leerDecimalControl(padre, hImprevistos, "Imprevistos anual", &nuevo.imprevistosAnual)) return;
    if (!leerDecimalControl(padre, hNeumaticos, "Neumaticos por km", &nuevo.neumaticosKm)) return;
    if (!leerDecimalControl(padre, hPesado, "Mantenimiento pesado cada 100000 km", &nuevo.mantenimientoPesado100k)) return;

    if (editandoVehiculo) {
        estado = vehiculo_editar(placaOriginal, &nuevo);
    } else {
        estado = vehiculo_crear(&nuevo);
    }
    if (estado != VEH_OK) {
        mostrarErrorVehiculo(padre, estado);
        return;
    }
    limpiarFormularioVehiculo();
    refrescarListas();
}

static void borrarVehiculo(HWND padre)
{
    char mensaje[128];
    int estado;

    if (!editandoVehiculo || placaOriginal[0] == '\0') {
        mostrarMensajeError(padre, "Seleccione un vehiculo de la lista.");
        return;
    }
    snprintf(mensaje, sizeof(mensaje), "Borrar el vehiculo de placa %s?", placaOriginal);
    if (MessageBoxA(padre, mensaje, "Confirmar", MB_YESNO | MB_ICONQUESTION) != IDYES) {
        return;
    }
    estado = vehiculo_borrar(placaOriginal);
    if (estado != VEH_OK) {
        mostrarErrorVehiculo(padre, estado);
        return;
    }
    limpiarFormularioVehiculo();
    refrescarListas();
}

static void alSeleccionarVehiculo(int indice)
{
    Vehiculo copia;

    if (indice < 0 || indice >= vehiculo_cantidad()) {
        return;
    }
    copia = *vehiculo_obtener(indice);
    snprintf(placaOriginal, sizeof(placaOriginal), "%s", copia.placa);
    editandoVehiculo = 1;
    cargarFormularioVehiculo(&copia);
}

/* ---------- Seccion de calculo ---------- */

static void limpiarResultados(void)
{
    ListView_DeleteAllItems(hListaResultados);
    SetWindowTextA(hEtiquetaContexto, "");
    SetWindowTextA(hEtiquetaCostoKm, "Costo por km: -");
    SetWindowTextA(hEtiquetaCostoViaje, "Costo total del viaje: -");
}

static void agregarFilaResultado(int fila, const char *rubro, double porKm, double montoViaje)
{
    char textoPorKm[64];
    char textoViaje[64];

    insertarFila(hListaResultados, fila, rubro);
    snprintf(textoPorKm, sizeof(textoPorKm), "%.2f", porKm);
    snprintf(textoViaje, sizeof(textoViaje), "%.2f", montoViaje);
    fijarCelda(hListaResultados, fila, 1, textoPorKm);
    fijarCelda(hListaResultados, fila, 2, textoViaje);
}

static void calcularViaje(HWND padre)
{
    Vehiculo vehiculo;
    Combustible combustible;
    const Combustible *combustibleEncontrado;
    ResultadoCalculo resultado;
    char texto[LARGO_TEXTO_CONTROL];
    double kmViaje;
    double porcentajeCiudad;
    double porcentajeCarretera;
    int seleccion;
    int indiceVehiculo;
    int estado;
    int fila = 0;

    limpiarResultados();

    seleccion = (int)SendMessageA(hComboVehiculo, CB_GETCURSEL, 0, 0);
    if (seleccion == CB_ERR) {
        mostrarMensajeError(padre, "Seleccione un vehiculo para calcular el viaje.");
        return;
    }
    indiceVehiculo = (int)SendMessageA(hComboVehiculo, CB_GETITEMDATA, (WPARAM)seleccion, 0);
    if (indiceVehiculo < 0 || indiceVehiculo >= vehiculo_cantidad()) {
        mostrarMensajeError(padre, "Seleccione un vehiculo para calcular el viaje.");
        return;
    }
    vehiculo = *vehiculo_obtener(indiceVehiculo);
    combustibleEncontrado = combustible_buscar_por_codigo(vehiculo.codigoCombustible);
    if (combustibleEncontrado == NULL) {
        mostrarMensajeError(padre, "El combustible asignado a este vehiculo no existe en el catalogo.");
        return;
    }
    combustible = *combustibleEncontrado;

    if (!leerDecimalControl(padre, hKmViaje, "Kilometros del viaje", &kmViaje)) return;
    if (!leerDecimalControl(padre, hPorcentajeCiudad, "Porcentaje en ciudad", &porcentajeCiudad)) return;
    if (!leerDecimalControl(padre, hPorcentajeCarretera, "Porcentaje en carretera", &porcentajeCarretera)) return;

    memset(&resultado, 0, sizeof(resultado));
    estado = calculo_calcular(&vehiculo, &combustible, kmViaje,
                              porcentajeCiudad, porcentajeCarretera, &resultado);
    if (estado != CALC_OK) {
        mostrarErrorCalculo(padre, estado);
        limpiarResultados();
        return;
    }

    snprintf(texto, sizeof(texto),
             "Combustible: %s a %.2f por galon\r\n"
             "Rendimiento: ciudad %.2f km/gal (%.2f por km), carretera %.2f km/gal (%.2f por km)\r\n"
             "Depreciacion anual: %.2f",
             combustible.nombre, resultado.precioGalon,
             vehiculo.rendimientoCiudad, resultado.combustibleCiudadNominalKm,
             vehiculo.rendimientoCarretera, resultado.combustibleCarreteraNominalKm,
             resultado.depreciacionAnual);
    SetWindowTextA(hEtiquetaContexto, texto);

    agregarFilaResultado(fila++, "Seguro", resultado.seguroKm, resultado.seguroViaje);
    agregarFilaResultado(fila++, "Matricula e impuestos", resultado.matriculaKm, resultado.matriculaViaje);
    agregarFilaResultado(fila++, "Depreciacion", resultado.depreciacionKm, resultado.depreciacionViaje);
    agregarFilaResultado(fila++, "Limpieza", resultado.limpiezaKm, resultado.limpiezaViaje);
    agregarFilaResultado(fila++, "Imprevistos", resultado.imprevistosKm, resultado.imprevistosViaje);
    agregarFilaResultado(fila++, "Combustible en ciudad", resultado.combustibleCiudadKm, resultado.combustibleCiudadViaje);
    agregarFilaResultado(fila++, "Combustible en carretera", resultado.combustibleCarreteraKm, resultado.combustibleCarreteraViaje);
    agregarFilaResultado(fila++, "Mantenimiento", resultado.mantenimientoKm, resultado.mantenimientoViaje);
    agregarFilaResultado(fila++, "Neumaticos", resultado.neumaticosKm, resultado.neumaticosViaje);
    agregarFilaResultado(fila++, "Mantenimiento pesado", resultado.mantenimientoPesadoKm, resultado.mantenimientoPesadoViaje);

    snprintf(texto, sizeof(texto), "Costo por km: %.2f  (fijo %.2f + variable %.2f)",
             resultado.costoKm, resultado.fijoKm, resultado.variableKm);
    SetWindowTextA(hEtiquetaCostoKm, texto);
    snprintf(texto, sizeof(texto), "Costo total del viaje: %.2f", resultado.costoViaje);
    SetWindowTextA(hEtiquetaCostoViaje, texto);
}

/* ---------- Visibilidad de secciones ---------- */

static void mostrarControles(HWND *controles, int cantidad, int mostrar)
{
    int i;

    for (i = 0; i < cantidad; i++) {
        if (controles[i] != NULL) {
            ShowWindow(controles[i], mostrar ? SW_SHOW : SW_HIDE);
        }
    }
}

static void mostrarSeccion(int seccion)
{
    mostrarControles(controlesVehiculos, cantidadControlesVehiculos, seccion == SEC_VEHICULOS);
    mostrarControles(controlesCombustibles, cantidadControlesCombustibles, seccion == SEC_COMBUSTIBLES);
    mostrarControles(controlesCalculo, cantidadControlesCalculo, seccion == SEC_CALCULO);
}

/* ---------- Creacion de controles ---------- */

static void crearSeccionCombustibles(HWND padre)
{
    hListaCombustibles = crearControl(padre, SEC_COMBUSTIBLES, WC_LISTVIEWA, "",
                                      WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP |
                                      LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                                      10, 60, 700, 320, IDC_COMB_LISTA);
    if (hListaCombustibles != NULL) {
        ListView_SetExtendedListViewStyle(hListaCombustibles, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        agregarColumna(hListaCombustibles, 0, "Codigo", 90);
        agregarColumna(hListaCombustibles, 1, "Nombre", 280);
        agregarColumna(hListaCombustibles, 2, "Precio/gal", 160);
    }

    hNombreCombustible = crearCampo(padre, SEC_COMBUSTIBLES, "Nombre", IDC_COMB_NOMBRE,
                                    LARGO_NOMBRE_COMBUSTIBLE - 1, 10, 150, 400, 130, 320);
    hPrecioCombustible = crearCampo(padre, SEC_COMBUSTIBLES, "Precio por galon", IDC_COMB_PRECIO,
                                    40, 10, 150, 440, 130, 180);

    crearBoton(padre, SEC_COMBUSTIBLES, "Nuevo", IDC_COMB_NUEVO, 10, 490, 120);
    crearBoton(padre, SEC_COMBUSTIBLES, "Guardar", IDC_COMB_GUARDAR, 140, 490, 120);
    crearBoton(padre, SEC_COMBUSTIBLES, "Borrar", IDC_COMB_BORRAR, 270, 490, 120);
    crearEtiqueta(padre, SEC_COMBUSTIBLES, "Seleccione una fila para editarla.", 400, 298, 360, 20);
}

static void crearSeccionVehiculos(HWND padre)
{
    hListaVehiculos = crearControl(padre, SEC_VEHICULOS, WC_LISTVIEWA, "",
                                   WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP |
                                   LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                                   10, 60, 430, 315, IDC_VEH_LISTA);
    if (hListaVehiculos != NULL) {
        ListView_SetExtendedListViewStyle(hListaVehiculos, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        agregarColumna(hListaVehiculos, 0, "Placa", 80);
        agregarColumna(hListaVehiculos, 1, "Marca", 100);
        agregarColumna(hListaVehiculos, 2, "Modelo", 100);
        agregarColumna(hListaVehiculos, 3, "Anio", 55);
        agregarColumna(hListaVehiculos, 4, "Combustible", 85);
    }

    crearBoton(padre, SEC_VEHICULOS, "Nuevo", IDC_VEH_NUEVO, 10, 385, 120);
    crearBoton(padre, SEC_VEHICULOS, "Guardar", IDC_VEH_GUARDAR, 140, 385, 120);
    crearBoton(padre, SEC_VEHICULOS, "Borrar", IDC_VEH_BORRAR, 270, 385, 120);
    crearEtiqueta(padre, SEC_VEHICULOS, "Seleccione una fila para editarla.", 10, 430, 380, 20);

    /* Datos generales. */
    crearGrupo(padre, SEC_VEHICULOS, "Datos generales", 455, 58, 515, 150);
    hPlaca = crearCampo(padre, SEC_VEHICULOS, "Placa", IDC_VEH_PLACA, LARGO_PLACA - 1,
                        470, 525, 78, 50, 150);
    hMarca = crearCampo(padre, SEC_VEHICULOS, "Marca", IDC_VEH_MARCA, LARGO_MARCA - 1,
                        690, 745, 78, 50, 215);
    hModelo = crearCampo(padre, SEC_VEHICULOS, "Modelo", IDC_VEH_MODELO, LARGO_MODELO - 1,
                         470, 525, 108, 55, 150);
    hAnio = crearCampo(padre, SEC_VEHICULOS, "Anio", IDC_VEH_ANIO, 10,
                       690, 745, 108, 45, 90);
    crearEtiqueta(padre, SEC_VEHICULOS, "Combustible", 470, 141, 90, 20);
    hComboCombustible = crearControl(padre, SEC_VEHICULOS, "COMBOBOX", "",
                                     WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP |
                                     CBS_DROPDOWNLIST | CBS_HASSTRINGS,
                                     565, 138, 300, 120, IDC_VEH_COMBO_COMBUSTIBLE);

    /* Rendimiento y uso. */
    crearGrupo(padre, SEC_VEHICULOS, "Rendimiento y uso", 455, 218, 515, 95);
    hRendimientoCiudad = crearCampo(padre, SEC_VEHICULOS, "Km/gal ciudad", IDC_VEH_RENDIMIENTO_CIUDAD, 40,
                                    470, 570, 240, 95, 135);
    hRendimientoCarretera = crearCampo(padre, SEC_VEHICULOS, "Km/gal carretera", IDC_VEH_RENDIMIENTO_CARRETERA, 40,
                                       720, 820, 240, 95, 140);
    hKmAnuales = crearCampo(padre, SEC_VEHICULOS, "Km anuales esperados", IDC_VEH_KM_ANUALES, 40,
                            470, 570, 273, 95, 180);

    /* Costos fijos. */
    crearGrupo(padre, SEC_VEHICULOS, "Costos fijos", 455, 323, 515, 170);
    hSeguro = crearCampo(padre, SEC_VEHICULOS, "Seguro/ano", IDC_VEH_SEGURO, 40,
                         470, 555, 345, 80, 140);
    hMatricula = crearCampo(padre, SEC_VEHICULOS, "Matricula/ano", IDC_VEH_MATRICULA, 40,
                            710, 800, 345, 85, 160);
    hPrecioCompra = crearCampo(padre, SEC_VEHICULOS, "Precio compra", IDC_VEH_PRECIO_COMPRA, 40,
                               470, 570, 375, 95, 135);
    hValorResidual = crearCampo(padre, SEC_VEHICULOS, "Valor residual", IDC_VEH_VALOR_RESIDUAL, 40,
                                720, 805, 375, 80, 155);
    hAniosVida = crearCampo(padre, SEC_VEHICULOS, "Vida util", IDC_VEH_ANIOS_VIDA, 10,
                            470, 555, 405, 80, 80);
    hLimpieza = crearCampo(padre, SEC_VEHICULOS, "Limpieza/mes", IDC_VEH_LIMPIEZA, 40,
                           710, 800, 405, 85, 160);
    hImprevistos = crearCampo(padre, SEC_VEHICULOS, "Imprevistos/ano", IDC_VEH_IMPREVISTOS, 40,
                              470, 565, 435, 90, 200);

    /* Costos variables. */
    crearGrupo(padre, SEC_VEHICULOS, "Costos variables", 455, 503, 515, 115);
    hMantenimiento = crearCampo(padre, SEC_VEHICULOS, "Mantenimiento/km", IDC_VEH_MANTENIMIENTO, 40,
                                470, 580, 525, 105, 125);
    hNeumaticos = crearCampo(padre, SEC_VEHICULOS, "Neumaticos/km", IDC_VEH_NEUMATICOS, 40,
                             715, 810, 525, 90, 150);
    hPesado = crearCampo(padre, SEC_VEHICULOS, "Pesado cada 100000 km", IDC_VEH_PESADO, 40,
                         470, 655, 558, 180, 300);
}

static void crearSeccionCalculo(HWND padre)
{
    crearEtiqueta(padre, SEC_CALCULO, "Vehiculo", 10, 63, 120, 20);
    hComboVehiculo = crearControl(padre, SEC_CALCULO, "COMBOBOX", "",
                                  WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP |
                                  CBS_DROPDOWNLIST | CBS_HASSTRINGS,
                                  150, 60, 320, 200, IDC_CALC_COMBO_VEHICULO);

    hKmViaje = crearCampo(padre, SEC_CALCULO, "Km totales del viaje", IDC_CALC_KM, 40,
                          10, 150, 100, 130, 180);
    hPorcentajeCiudad = crearCampo(padre, SEC_CALCULO, "Porcentaje en ciudad", IDC_CALC_PORCENTAJE_CIUDAD, 40,
                                   10, 150, 140, 130, 180);
    hPorcentajeCarretera = crearCampo(padre, SEC_CALCULO, "Porcentaje en carretera", IDC_CALC_PORCENTAJE_CARRETERA, 40,
                                      10, 180, 180, 130, 180);

    crearBoton(padre, SEC_CALCULO, "Calcular", IDC_CALC_CALCULAR, 10, 225, 180);

    hEtiquetaContexto = crearControl(padre, SEC_CALCULO, "STATIC", "",
                                     WS_CHILD | WS_VISIBLE | SS_LEFT,
                                     210, 225, 750, 50, IDC_CALC_CONTEXTO);

    hListaResultados = crearControl(padre, SEC_CALCULO, WC_LISTVIEWA, "",
                                    WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP |
                                    LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                                    10, 290, 960, 300, IDC_CALC_LISTA);
    if (hListaResultados != NULL) {
        ListView_SetExtendedListViewStyle(hListaResultados, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        agregarColumna(hListaResultados, 0, "Rubro", 400);
        agregarColumna(hListaResultados, 1, "$/km", 200);
        agregarColumna(hListaResultados, 2, "Viaje", 250);
    }

    hEtiquetaCostoKm = crearControl(padre, SEC_CALCULO, "STATIC", "Costo por km: -",
                                    WS_CHILD | WS_VISIBLE | SS_LEFT,
                                    10, 602, 500, 22, IDC_CALC_COSTO_KM);
    hEtiquetaCostoViaje = crearControl(padre, SEC_CALCULO, "STATIC", "Costo total del viaje: -",
                                       WS_CHILD | WS_VISIBLE | SS_LEFT,
                                       10, 628, 500, 22, IDC_CALC_COSTO_VIAJE);
}

static void crearControles(HWND padre)
{
    crearControl(padre, -1, "BUTTON", "Vehiculos", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                 10, 10, 150, 30, IDC_NAV_VEHICULOS);
    crearControl(padre, -1, "BUTTON", "Combustibles", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                 170, 10, 150, 30, IDC_NAV_COMBUSTIBLES);
    crearControl(padre, -1, "BUTTON", "Calcular viaje", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                 330, 10, 170, 30, IDC_NAV_CALCULO);
    crearControl(padre, -1, "STATIC", "", WS_CHILD | WS_VISIBLE | SS_ETCHEDHORZ,
                 10, 48, 960, 2, -1);

    crearSeccionVehiculos(padre);
    crearSeccionCombustibles(padre);
    crearSeccionCalculo(padre);

    limpiarFormularioCombustible();
    limpiarFormularioVehiculo();
    limpiarResultados();
    refrescarListas();
    mostrarSeccion(SEC_VEHICULOS);
}

/* ---------- Procedimiento de ventana y bucle ---------- */

static LRESULT CALLBACK VentanaProc(HWND hwnd, UINT mensaje, WPARAM wParam, LPARAM lParam)
{
    switch (mensaje) {
        case WM_CREATE:
            fuenteControles = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            crearControles(hwnd);
            return 0;

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int codigo = HIWORD(wParam);

            if (codigo != BN_CLICKED) {
                break;
            }
            switch (id) {
                case IDC_NAV_VEHICULOS:
                    mostrarSeccion(SEC_VEHICULOS);
                    break;
                case IDC_NAV_COMBUSTIBLES:
                    mostrarSeccion(SEC_COMBUSTIBLES);
                    break;
                case IDC_NAV_CALCULO:
                    mostrarSeccion(SEC_CALCULO);
                    break;
                case IDC_COMB_NUEVO:
                    limpiarFormularioCombustible();
                    SetFocus(hNombreCombustible);
                    break;
                case IDC_COMB_GUARDAR:
                    guardarCombustible(hwnd);
                    break;
                case IDC_COMB_BORRAR:
                    borrarCombustible(hwnd);
                    break;
                case IDC_VEH_NUEVO:
                    limpiarFormularioVehiculo();
                    SetFocus(hPlaca);
                    break;
                case IDC_VEH_GUARDAR:
                    guardarVehiculo(hwnd);
                    break;
                case IDC_VEH_BORRAR:
                    borrarVehiculo(hwnd);
                    break;
                case IDC_CALC_CALCULAR:
                    calcularViaje(hwnd);
                    break;
                default:
                    break;
            }
            break;
        }

        case WM_NOTIFY: {
            LPNMHDR cabecera = (LPNMHDR)lParam;
            LPNMLISTVIEW lista = (LPNMLISTVIEW)lParam;

            if (cabecera != NULL && cabecera->code == LVN_ITEMCHANGED &&
                (lista->uNewState & LVIS_SELECTED) != 0) {
                if (cabecera->idFrom == IDC_COMB_LISTA) {
                    alSeleccionarCombustible(lista->iItem);
                } else if (cabecera->idFrom == IDC_VEH_LISTA) {
                    alSeleccionarVehiculo(lista->iItem);
                }
            }
            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            break;
    }
    return DefWindowProcA(hwnd, mensaje, wParam, lParam);
}

int gui_ejecutar(HINSTANCE hInstance, int nCmdShow)
{
    INITCOMMONCONTROLSEX controlesComunes;
    WNDCLASSEXA clase;
    HWND ventana;
    MSG mensaje;

    inicializarLogGui();

    memset(&controlesComunes, 0, sizeof(controlesComunes));
    controlesComunes.dwSize = sizeof(controlesComunes);
    /* Sin manifest v6, las clases estandar fallan; ICC_WIN95_CLASSES incluye
       las clases Win95 (entre ellas ListView) y no requiere ese manifest.
       Si aun asi falla, se registra en gui_log.txt y se continua sin abortar. */
    controlesComunes.dwICC = ICC_WIN95_CLASSES;
    if (InitCommonControlsEx(&controlesComunes)) {
        registrarLogGui("OK    InitCommonControlsEx dwICC=ICC_WIN95_CLASSES (0x%08lX)",
                        (unsigned long)controlesComunes.dwICC);
    } else {
        registrarLogGui("FALLO InitCommonControlsEx dwICC=ICC_WIN95_CLASSES (0x%08lX) GetLastError=%lu (se continua sin abortar)",
                        (unsigned long)controlesComunes.dwICC, (unsigned long)GetLastError());
    }

    memset(&clase, 0, sizeof(clase));
    clase.cbSize = sizeof(clase);
    clase.style = CS_HREDRAW | CS_VREDRAW;
    clase.lpfnWndProc = VentanaProc;
    clase.hInstance = hInstance;
    clase.hCursor = LoadCursorA(NULL, IDC_ARROW);
    clase.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    clase.lpszClassName = "CostosVehiculoGui";
    if (RegisterClassExA(&clase) == 0) {
        registrarLogGui("FALLO RegisterClassExA clase=%s GetLastError=%lu",
                        clase.lpszClassName, (unsigned long)GetLastError());
        return -1;
    }

    ventana = CreateWindowExA(0, clase.lpszClassName, "Costos de vehiculo",
                              WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                              CW_USEDEFAULT, CW_USEDEFAULT, 996, 699,
                              NULL, NULL, hInstance, NULL);
    if (ventana == NULL) {
        registrarLogGui("FALLO CreateWindowExA ventana principal clase=%s GetLastError=%lu",
                        clase.lpszClassName, (unsigned long)GetLastError());
        return -1;
    }
    registrarLogGui("OK    CreateWindowExA ventana principal clase=%s hwnd=%p",
                    clase.lpszClassName, (void *)ventana);

    ShowWindow(ventana, nCmdShow);
    UpdateWindow(ventana);

    while (GetMessageA(&mensaje, NULL, 0, 0) > 0) {
        TranslateMessage(&mensaje);
        DispatchMessageA(&mensaje);
    }
    return (int)mensaje.wParam;
}
