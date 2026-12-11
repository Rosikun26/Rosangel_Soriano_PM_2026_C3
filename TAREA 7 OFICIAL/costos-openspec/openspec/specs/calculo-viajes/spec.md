# calculo-viajes Specification

## Purpose

Calcula el costo de un viaje concreto de un vehiculo elegido por placa a partir de sus kilometros totales y su reparto ciudad/carretera, entregando el costo total, el costo por kilometro y el desglose por rubro, sin guardar el viaje.

## Requirements

### Requirement: Entradas del viaje validadas
El calculo SHALL recibir el vehiculo (por placa), los kilometros totales (mayor que cero) y los porcentajes de ciudad y carretera (decimales entre 0 y 100, inclusive) cuya suma sea 100 dentro de una tolerancia de 0.01 puntos porcentuales. Toda entrada invalida SHALL rechazarse sin producir resultado.

#### Scenario: Porcentajes que no suman 100
- **WHEN** el usuario ingresa 60 % en ciudad y 30 % en carretera
- **THEN** el sistema rechaza el calculo indicando que los porcentajes deben sumar 100

#### Scenario: Porcentajes decimales validos dentro de tolerancia
- **WHEN** el usuario ingresa 62.5 % en ciudad y 37.5 % en carretera
- **THEN** el sistema acepta el reparto y calcula sobre el 100 %

#### Scenario: Kilometraje invalido
- **WHEN** los kilometros totales son cero o negativos
- **THEN** el sistema rechaza el calculo sin mostrar resultado

#### Scenario: Vehiculo inexistente
- **WHEN** la placa indicada no corresponde a ningun vehiculo registrado
- **THEN** el sistema informa que el vehiculo no existe y no calcula

### Requirement: Prorrateo de costos fijos
El calculo SHALL determinar la depreciacion anual lineal por tiempo `(precio de compra - valor residual) / años de vida util`, sumar los costos fijos anuales (seguro + matricula e impuestos + imprevistos + limpieza mensual x 12 + depreciacion anual) y dividirlos entre los km anuales esperados del vehiculo para obtener el costo fijo por kilometro de cada rubro.

#### Scenario: Prorrateo con depreciacion lineal
- **WHEN** un vehiculo tiene seguro 30,000, matricula 5,000, imprevistos 10,000, limpieza 2,000/mes, compra 1,000,000, residual 200,000, vida util 10 años y 20,000 km anuales esperados
- **THEN** la depreciacion anual es 80,000, los fijos anuales suman 149,000 y el costo fijo por kilometro es 7.45

### Requirement: Costo de combustible ponderado por ruta
El calculo SHALL obtener el costo por km en ciudad como precio por galon del combustible asignado dividido entre el rendimiento en ciudad del vehiculo, y analogamente en carretera, ponderando ambos valores por los porcentajes del viaje.

#### Scenario: Combustible segun reparto
- **WHEN** el precio del combustible es 290/gal, el rendimiento es 29 km/gal en ciudad y 58 km/gal en carretera, y el viaje es 60 % ciudad / 40 % carretera
- **THEN** el costo de combustible es 10.00/km en ciudad, 5.00/km en carretera y 8.00/km ponderado

### Requirement: Costos variables por kilometro
El calculo SHALL sumar como costos variables por kilometro el combustible ponderado, el mantenimiento por km, los neumaticos por km y el mantenimiento pesado convertido a costo por km (`costo cada 100,000 km / 100,000`).

#### Scenario: Conversion del mantenimiento pesado
- **WHEN** el mantenimiento pesado cuesta 200,000 cada 100,000 km
- **THEN** su aporte es 2.00 por kilometro al costo variable

### Requirement: Resultado con desglose por rubro
El resultado SHALL mostrar por cada rubro su aporte en costo por km y su monto en el viaje, ademas del costo total del viaje y el costo por km. La suma de los rubros SHALL igualar ambos totales, calculando sin redondear y presentando a 2 decimales.

#### Scenario: Ejemplo completo verificable
- **WHEN** con los datos de los escenarios anteriores se calcula un viaje de 150 km con 60 % ciudad y 40 % carretera, mantenimiento 2.00/km, neumaticos 1.50/km y mantenimiento pesado 200,000 cada 100,000 km
- **THEN** el costo por kilometro es 20.95 (7.45 fijo + 13.50 variable) y el costo total del viaje es 3,142.50

#### Scenario: Aportes de combustible ponderados por el reparto
- **WHEN** el costo de combustible es 10.00/km en ciudad y 5.00/km en carretera, y el viaje es 60 % ciudad / 40 % carretera
- **THEN** la fila de combustible en ciudad aporta 6.00/km y la de carretera 2.00/km al costo por km del desglose, sumando 8.00/km

#### Scenario: El viaje no se guarda
- **WHEN** se realiza un calculo y se cierra el programa
- **THEN** el viaje realizado no aparece en ninguna ejecucion posterior: solo vehiculos y combustibles persisten

### Requirement: Independencia de la interfaz y del almacenamiento
El calculo SHALL ser una operacion pura sobre los datos del vehiculo, su combustible y las entradas del viaje: no leera teclado, no escribira en consola ni tocara archivos, de modo que pueda reutilizarse sin cambios desde una futura interfaz grafica.

#### Scenario: Calculo reutilizable fuera de la consola
- **WHEN** el modulo de calculo recibe el mismo vehiculo, combustible y entradas
- **THEN** devuelve siempre el mismo desglose numerico, independientemente de quien lo invoque (menu de consola o futura GUI)
