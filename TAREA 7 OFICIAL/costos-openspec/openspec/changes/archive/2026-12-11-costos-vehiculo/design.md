# Design

## Context

Proyecto nuevo en C de consola para Windows, sin código ni datos previos (ver `proposal.md` para el porqué). Restricciones que moldean el diseño: persistencia en archivos binarios `.dat` con `fread`/`fwrite`, menús en español **sin tildes** para no depender de la codificación de la consola, código separado en módulos para una futura GUI, y que los cálculos se apoyan en el prorrateo de costos fijos sobre los km anuales esperados de cada vehículo (decisión confirmada).

## Goals / Non-Goals

**Goals:**

- Que el cálculo sea una función pura reutilizable: misma lógica hoy desde consola y mañana desde una GUI.
- Que vehículos y combustibles se carguen al arrancar y se guarden tras cada cambio, sin que el menú conozca los archivos.
- Que las validaciones de dominio (placa única, combustible en uso, textos y rangos) vivan en los módulos dueños de los datos, no en el menú.

**Non-Goals:**

- Historial de viajes, reportes, concurrencia, red o portabilidad de los `.dat` entre compiladores/arquitecturas.
- Interfaz gráfica (solo se prepara la separación de responsabilidades).
- Validación de formato oficial de placa dominicana: la placa es una llave única de texto, sin patrón impuesto.

## Decisions

### 1. Separación en módulos con dependencias en un solo sentido

```
main.c --arranca--> menu.c --pide I/O y orquesta--> vehiculo.c/h
                                              |---> combustible.c/h
                                              |---> calculo.c/h
vehiculo.c/h y combustible.c/h: NO dependen entre si (el vehiculo guarda solo el codigo del combustible)
calculo.c/h: incluye vehiculo.h y combustible.h solo por las estructuras; no imprime, no lee archivos
```

- `main.c`: inicia la carga de datos y entrega el control al menú.
- `menu.c/h`: único módulo con `printf`/`scanf`; menús principal y por entidad, captura de datos, repetición ante errores y presentación del desglose.
- `vehiculo.c/h` y `combustible.c/h`: cada uno es dueño de su arreglo en memoria, su conteo, su archivo `.dat` y sus validaciones; exponen crear, editar, borrar, buscar y guardar.
- `calculo.c/h`: función pura de cálculo y las constantes de tolerancia.

Alternativa descartada: un único `main.c` monolítico. Cumple el alcance académico, pero viola el requisito de reutilizar la lógica desde una GUI.

### 2. Modelo de datos (estructuras en los `.h`)

`Combustible`: código interno (entero positivo, inmutable), nombre (`char[32]`), precio por galón (`double`, RD$/gal).

`Vehiculo`: placa (`char[16]`, llave), marca y modelo (`char[32]`), año (entero), código del combustible asignado (entero), rendimiento ciudad y carretera (km/galón, `double`), km anuales esperados (`double`), y los parámetros económicos: seguro anual, matrícula e impuestos anuales, precio de compra, valor residual (montos `double`), años de vida útil (entero), limpieza mensual, mantenimiento por km, imprevistos anuales, neumáticos por km y mantenimiento pesado cada 100,000 km (montos `double`).

Los valores derivados (depreciación anual, fijos por km, aportes del combustible) **no se almacenan**: se calculan en cada viaje, para que un cambio de precio de combustible se refleje sin tocar vehículos.

### 3. Identidad y referencias entre entidades

- La placa identifica al vehículo. Las comparaciones se hacen con una copia **normalizada** (recorte de espacios extremos y conversión a mayúsculas); se almacena la placa recortada tal como se ingresó. La edición de placa revalida unicidad excluyendo al propio vehículo.
- El combustible se identifica por **código interno inmutable**, no por nombre. Al crearse recibe `max(códigos existentes) + 1` (1 si el catálogo está vacío); como un combustible en uso no puede borrarse, ningún código vivo queda huérfano y el nombre puede editarse libremente revalidando unicidad.
- El borrado de combustible verifica primero si algún vehículo usa su código; si es así, se bloquea con mensaje.

Alternativa descartada: referenciar el combustible por nombre. Renombrar un tipo rompería silenciosamente las asignaciones.

### 4. Persistencia binaria con reescritura completa

Cada módulo guarda su arreglo completo en su archivo (`vehiculos.dat`, `combustibles.dat` en el directorio de trabajo): al cargar, `fread` lee registros hasta agotar el archivo o el tope; al guardar, se abre en modo escritura binaria y `fwrite` escribe los registros actuales. Se guarda **después de cada crear/editar/borrar**, nunca al salir. Borrar = desplazar el arreglo y reescribir el archivo sin el registro (sin tumbas ni archivos temporales, innecesarios a esta escala).

Consecuencias aceptadas: el `.dat` solo es válido para esta estructura compilada en esta máquina; si cambia una estructura, los `.dat` viejos deben borrarse. Archivo ausente al inicio = cero registros, sin error.

### 5. Validación en dos capas

- **Dominio** (en `vehiculo`/`combustible`/`calculo`, devuelve código de error): placa y nombre únicos, precio de galón > 0, costos >= 0, precio de compra >= valor residual, años de vida útil entero > 0, rendimientos > 0, km anuales esperados > 0, y en el cálculo: km del viaje > 0, porcentajes entre 0 y 100 con suma 100 ± tolerancia de 0.01 (constante `TOLERANCIA_PORCENTAJE` en `calculo.h`).
- **Presentación** (en `menu`): que la entrada sea numérica/texto válido; ante basura se descarta la línea y se vuelve a pedir, sin llamar al dominio.

### 6. Cálculo puro con resultado desglosado

`calculo` expone una operación que recibe el vehículo, su combustible ya resuelto por el menú, los km del viaje y ambos porcentajes, y devuelve una estructura de resultado (o código de error) con, por rubro, aporte $/km y monto del viaje: seguro, matrícula e impuestos, depreciación, limpieza, imprevistos, combustible ciudad, combustible carretera, mantenimiento, neumáticos y mantenimiento pesado; más costo fijo/km, costo variable/km, costo/km total y costo total del viaje, y los datos de contexto para la presentación (precio por galón, rendimientos, depreciación anual).

Fórmulas (montos sin redondear internamente; el redondeo a 2 decimales es solo de presentación):

```
depreciacion_anual   = (precio_compra - valor_residual) / anios_vida_util
fijo_km_rubro        = monto_anual_rubro / km_anuales_esperados      (limpieza: mensual x 12)
comb_km_ciudad       = precio_galon / rendimiento_ciudad            (nominal, para contexto)
comb_km_carretera    = precio_galon / rendimiento_carretera
aporte_km_ciudad     = comb_km_ciudad x %ciudad / 100               (ponderado, para el desglose)
aporte_km_carretera  = comb_km_carretera x %carretera / 100
variable_km          = aporte_km_ciudad + aporte_km_carretera
                     + mantenimiento_km + neumaticos_km
                     + mantenimiento_pesado / 100000
costo_km_total       = fijo_km_total + variable_km
monto_viaje_rubro    = aporte_km_rubro x km_del_viaje
costo_total_viaje    = costo_km_total x km_del_viaje
```

El menú resuelve el combustible del vehículo (por código) antes de llamar al cálculo y muestra el desglose: las columnas $/km y $ viaje de los rubros suman, salvo redondeo de presentación, los totales.

### 7. Capacidades y constantes en los encabezados

`MAX_VEHICULOS 100` en `vehiculo.h` y `MAX_COMBUSTIBLES 20` en `combustible.h`, junto a los largos de texto y los nombres de archivo `.dat` de cada módulo. Los arreglos son estáticos (sin memoria dinámica): con 100 registros el costo es despreciable y el código es más simple y robusto para el nivel del proyecto.

### 8. Textos de consola sin tildes

Todas las literales visibles al usuario (menús, mensajes, encabezados del desglose) se escriben en ASCII sin tildes ni ñ. Los documentos del proyecto sí llevan ortografía completa; es solo la consola de Windows la que no garantiza la codificación.

## Risks / Trade-offs

- [Binario incompatible tras cambiar una estructura] → Los `.dat` dejan de servir. Mitigación: al cambiar un struct, borrar los `.dat` (solo hay datos de prueba); se asume en la documentación del módulo.
- [Archivos relativos al directorio de trabajo] → Lanzar el programa desde otra carpeta crearía otros `.dat`. Mitigación: ejecutar siempre desde la carpeta del proyecto; ruta configurable solo si se pide después.
- [Suma de porcentajes con decimales] → `62.5 + 37.5` y similares fluctúan en punto flotante. Mitigación: tolerancia de 0.01 sobre la suma 100.
- [Redondeo de presentación] → Las filas visibles pueden diferir en centavos de la suma de totales visibles. Mitigación: calcular todo en `double` sin redondear y aceptar la diferencia de ±0.01 en pantalla; los totales se calculan de los valores sin redondear.
- [Entrada de consola frágil (`scanf`)] → Una letra donde va un número puede ciclar el menú. Mitigación: la capa de presentación valida cada lectura, descarta la línea mala y repite la petición.
- [Archivo `.dat` truncado o corrupto] → `fread` devuelve menos registros. Mitigación: cargar solo registros completos y tratar el resto como inexistente; no se intentan reparaciones.

## Migration Plan

No aplica migración: es un proyecto nuevo sin datos previos. Puesta en marcha: compilar los cinco módulos, ejecutar una vez (se crean `vehiculos.dat` y `combustibles.dat` vacíos al primer guardado) y verificar con el ejemplo numérico de la spec `calculo-viajes` (costo/km 20.95; viaje de 150 km = 3,142.50). Rollback: basta borrar los fuentes y los `.dat`.
