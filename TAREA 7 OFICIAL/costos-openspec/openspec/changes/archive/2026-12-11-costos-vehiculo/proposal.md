# Proposal

## Why

No existe una herramienta para conocer el costo real de usar un vehículo: los gastos se conocen por separado (seguro, combustible, mantenimiento) pero nunca se combinan en dos cifras útiles, el **costo total de un viaje** y el **costo por kilómetro**. Este programa en C los calcula a partir de los parámetros económicos de cada vehículo, separando costos fijos anuales prorrateados por kilómetro de costos variables por kilómetro, y persiste vehículos y combustibles entre ejecuciones.

## What Changes

- Nuevo programa de consola en C, con menús en español (sin tildes, para evitar problemas de codificación en la consola de Windows).
- Gestión de vehículos (crear, listar, editar, borrar) parametrizados por los 9 rubros de costo: seguro anual, matrícula e impuestos anuales, depreciación lineal por tiempo, limpieza mensual, combustible ciudad/carretera, mantenimiento por km, imprevistos anuales, neumáticos por km y mantenimiento pesado cada 100,000 km.
- Gestión de combustibles (crear, listar, editar, borrar): tipo con precio por galón. Cada combustible tiene un código interno inmutable y un nombre único editable; el precio por galón es global a todos los vehículos que usan ese tipo.
- Cálculo de viaje: recibe kilometraje total y porcentajes de ciudad y carretera (decimales, deben sumar 100 con tolerancia pequeña), y entrega costo total del viaje y costo por kilómetro con desglose por rubro ($/km y $ del viaje).
- Prorrateo de costos fijos: cada vehículo declara sus **km anuales esperados**, denominador del costo fijo por km. La depreciación (método lineal por tiempo: `(precio de compra - valor residual) / años de vida útil`, años como entero) forma parte de los fijos anuales aunque el vehículo no se use.
- Persistencia en archivos binarios `.dat` (`fread`/`fwrite`): `vehiculos.dat` y `combustibles.dat` sobreviven al cierre del programa. Los viajes **no** se guardan; el resultado solo se muestra.
- Identidad del vehículo por **placa única** (editable, revalidando unicidad contra los demás). Un combustible en uso por algún vehículo **no puede borrarse**.
- Código separado en módulos (`main`, `menu`, `vehiculo`, `combustible`, `calculo`) para que una futura interfaz gráfica reutilice la lógica sin tocar el cálculo. Límites: 100 vehículos y 20 combustibles como constantes en los `.h`.

## Capabilities

### New Capabilities

- `gestion-vehiculos`: alta, edición, baja, listado y búsqueda de vehículos por placa, con sus 9 parámetros de costo, rendimiento km/galón, combustible asignado y km anuales esperados, persistidos en `vehiculos.dat`.
- `gestion-combustibles`: alta, edición, baja y listado de tipos de combustible con precio por galón, código interno inmutable, nombre único y protección contra borrado cuando está en uso, persistidos en `combustibles.dat`.
- `calculo-viajes`: cálculo de un viaje (km totales, % ciudad y % carretera) que devuelve costo total, costo por kilómetro y desglose por rubro, prorrateando los costos fijos anuales entre los km anuales esperados del vehículo.

### Modified Capabilities

- Ninguna. No existen specs previas en el proyecto.

## Impact

- Proyecto nuevo: no hay código previo que se rompa. Se crearán los módulos C (`main.c`, `menu.c/h`, `vehiculo.c/h`, `combustible.c/h`, `calculo.c/h`) y los archivos de datos en tiempo de ejecución (`vehiculos.dat`, `combustibles.dat`).
- Sin dependencias externas: C estándar, consola. Compilable con un compilador C habitual en Windows.
- Fuera de alcance: interfaz gráfica (solo se deja la separación de módulos preparada), registro/historial de viajes, monedas distintas de la configurada por los montos ingresados, concurrencia o red.
