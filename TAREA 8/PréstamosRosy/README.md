# Préstamos Rosy

Programa de consola en C para gestionar préstamos de vehículos con amortización
francesa (cuota fija mensual), listas enlazadas, memoria dinámica y persistencia
en archivos JSON mediante cJSON.

## Funcionalidades

- **Vehículos**: agregar (marca, modelo, año, precio), listar, buscar y eliminar.
- **Clientes**: agregar (nombre, cédula, teléfono), listar, buscar y eliminar.
- **Préstamos**: crear con valor del vehículo, avance, interés anual y plazo en
  meses. Calcula la cuota fija y genera el cronograma completo de pagos.
- **Abonos a capital**: reducen el saldo pendiente y recalculan el cronograma
  manteniendo la misma cuota (se acorta el plazo).
- **Pagos mensuales**: marcan la próxima cuota como pagada y permiten anular el
  último pago.
- **Reportes**: estado de pago de un préstamo (meses, cuotas, intereses, capital,
  saldo y estado; desde el mismo reporte se puede marcar la próxima cuota como
  pagada o anular el último pago) y cartera general (activos, finalizados,
  capital pendiente, intereses y total cobrado).
- **Persistencia**: todo se guarda automáticamente en `data/*.json`.

## Requisitos

- Windows (probado con MinGW-w64 / gcc 14).
- gcc, por ejemplo el que incluye Code::Blocks, MSYS2 o MinGW-w64.
- No requiere instalar cJSON: ya está incluido en `third_party/`.

## Compilación

### Opción 1: script

```bat
build.bat
```

El script busca `gcc` en el `PATH` y en rutas comunes de Code::Blocks, MSYS2,
MinGW y w64devkit. Si lo encuentra, genera `prestamos_rosy.exe`.

### Opción 2: manual

```bat
gcc -std=c11 -O2 -Wall -Wextra -Isrc -Ithird_party ^
    -o prestamos_rosy.exe ^
    src\main.c src\model.c src\util.c src\vehicle.c src\client.c src\loan.c src\storage.c ^
    third_party\cJSON.c -lm
```

## Ejecución

```bat
prestamos_rosy.exe
```

Ejecute el programa desde la carpeta del proyecto para que use (o cree) la
carpeta `data/`.

## Estructura

```
PréstamosRosy/
├── build.bat
├── prestamos_rosy.exe
├── data/                 Base de datos JSON (se crea sola)
│   ├── vehicles.json
│   ├── clients.json
│   └── loans.json
├── src/
│   ├── main.c            Menús de la aplicación
│   ├── model.h/.c        Estructuras y liberación global
│   ├── util.h/.c         Validación, fechas y formato de dinero
│   ├── vehicle.h/.c      CRUD de vehículos
│   ├── client.h/.c       CRUD de clientes
│   ├── loan.h/.c         Préstamos, cuotas, abonos y reportes
│   └── storage.h/.c      Carga y guardado con cJSON
└── third_party/
    ├── cJSON.c
    └── cJSON.h
```

## Fórmulas

Sea:

- `P` = monto financiado = valor del vehículo − avance
- `i` = interés mensual = interés anual / 12
- `n` = plazo en meses

Cuota fija (sistema francés):

```
Cuota = P × i / (1 − (1 + i)^(−n))
```

Si el interés es 0: `Cuota = P / n`.

Cada mes del cronograma:

```
interés   = saldo × i
capital   = cuota − interés
nuevo saldo = saldo − capital
```

La última cuota se ajusta unos centavos para que el saldo termine exactamente
en cero.

### Ejemplo

Vehículo RD$1,200,000, avance RD$240,000, interés 18% anual, 60 meses:

- Financiado: RD$960,000
- Interés mensual: 1.5%
- Cuota: RD$24,377.69
- Interés total: RD$502,661.39
- Total a pagar: RD$1,702,661.39

## Reglas de negocio del programa

1. Las cuotas se pagan en orden: solo se puede marcar la próxima cuota pendiente.
2. Solo se puede anular el último pago registrado.
3. Un abono a capital mantiene la cuota y reduce la cantidad de meses restantes.
   Si el abono cubre todo el saldo, el préstamo queda liquidado.
4. No se puede eliminar un vehículo o cliente con préstamos asociados.
5. Los datos se guardan después de cada operación. Para respaldar, copie la
   carpeta `data/`.
6. Las fechas usan el formato `AAAA-MM-DD`; al presionar Enter se usa la fecha
   de hoy.

## Notas técnicas

- Cada entidad (vehículo, cliente, préstamo, cuota y abono) vive en una lista
  simplemente enlazada creada con `malloc`/`calloc` y liberada con `free`.
- La carga y el guardado usan cJSON (`cJSON_Parse`, `cJSON_Print`).
- Al salir o después de cada operación se escribe primero un archivo temporal y
  luego se reemplaza el original.
- El interés se calcula y redondea a centavos mes por mes; por eso el total
  puede diferir por centavos respecto a la fórmula cerrada.
