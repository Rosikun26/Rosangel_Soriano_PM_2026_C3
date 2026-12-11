# Spec Delta

## Purpose

Presenta el programa de costos de vehículo como una ventana gráfica de Windows con tres secciones —vehículos, combustibles y cálculo de viaje— que reemplaza al menú de consola reutilizando los mismos datos y resultados.

## ADDED Requirements

### Requirement: Ventana principal única y fija
El sistema SHALL iniciar mostrando una única ventana gráfica de tamaño fijo no redimensionable, sin ventana de consola visible, con acceso a las tres secciones: vehículos, combustibles y cálculo de viaje.

#### Scenario: Arranque del programa
- **WHEN** el usuario inicia el programa
- **THEN** ve una sola ventana con las tres secciones disponibles y ninguna consola

#### Scenario: Tamaño fijo
- **WHEN** el usuario intenta redimensionar la ventana
- **THEN** la ventana conserva su tamaño y sus controles no pierden su posición

### Requirement: Gestión de vehículos en ventana
La sección de vehículos SHALL mostrar en una lista cada vehículo con placa, marca, modelo, año y combustible, y al seleccionar una fila SHALL rellenar el formulario con todos sus datos y parámetros económicos.

#### Scenario: Seleccionar un vehículo
- **WHEN** el usuario hace clic en un vehículo de la lista
- **THEN** el formulario muestra su placa, marca, modelo, año, combustible asignado, rendimientos, km anuales esperados y los nueve rubros de costo

#### Scenario: Sin vehículos
- **WHEN** no hay vehículos registrados
- **THEN** la lista aparece vacía y el formulario no muestra datos de ningún vehículo

### Requirement: Crear y editar vehículo desde el formulario
El sistema SHALL permitir guardar un vehículo nuevo desde un formulario limpio y guardar los cambios de uno seleccionado, incluida la edición de su placa. Al guardar, SHALL aplicar las mismas validaciones de dominio que la versión de consola.

#### Scenario: Guardar vehículo nuevo
- **WHEN** el usuario completa el formulario con una placa no repetida y un combustible existente y pulsa Guardar
- **THEN** el vehículo aparece en la lista y persiste entre ejecuciones

#### Scenario: Editar la placa de un vehículo seleccionado
- **WHEN** el usuario cambia la placa en el formulario de un vehículo seleccionado y guarda
- **THEN** el vehículo queda identificado por la placa nueva, conservando el resto de sus datos

#### Scenario: Editar hacia una placa ocupada
- **WHEN** el usuario pone en el formulario la placa de otro vehículo existente y guarda
- **THEN** recibe un mensaje de error y el listado conserva ambas placas originales

#### Scenario: Guardar sin combustibles registrados
- **WHEN** no existe ningún combustible y el usuario intenta completar el alta de un vehículo
- **THEN** recibe un mensaje indicando que primero debe crear un combustible y ningún vehículo queda registrado

### Requirement: Borrar vehículo en ventana
El sistema SHALL permitir borrar el vehículo seleccionado de la lista previa confirmación del usuario.

#### Scenario: Borrado confirmado
- **WHEN** el usuario selecciona un vehículo, pulsa Borrar y confirma
- **THEN** el vehículo desaparece de la lista y persiste su ausencia al reiniciar

#### Scenario: Borrado cancelado
- **WHEN** el usuario pulsa Borrar y cancela la confirmación
- **THEN** el vehículo permanece en la lista sin cambios

### Requirement: Gestión de combustibles en ventana
La sección de combustibles SHALL mostrar en una lista cada tipo con su código, nombre y precio por galón, y al seleccionar una fila SHALL rellenar el formulario con su nombre y precio. Permitirá crear, editar y borrar tipos con las mismas validaciones y el mismo bloqueo de borrado en uso que la versión de consola.

#### Scenario: Crear y editar combustible
- **WHEN** el usuario guarda un tipo nuevo o edita el nombre o precio del seleccionado
- **THEN** la lista muestra el cambio y los vehículos asignados conservan su tipo

#### Scenario: Borrar combustible en uso
- **WHEN** el usuario intenta borrar un combustible asignado a algún vehículo
- **THEN** recibe un mensaje de que está en uso y el tipo permanece en la lista

#### Scenario: Borrar combustible sin uso
- **WHEN** el usuario borra un tipo que ningún vehículo usa y confirma
- **THEN** el tipo desaparece de la lista

### Requirement: Cálculo de viaje en ventana con desglose
La sección de cálculo SHALL permitir elegir un vehículo, ingresar los km totales y los porcentajes de ciudad y carretera, y mostrar el desglose por rubro en costo por km y en costo del viaje, además del costo por km total y el costo total del viaje, con los mismos valores que la versión de consola.

#### Scenario: Ejemplo completo verificable
- **WHEN** se elige un vehículo con seguro 30,000, matrícula 5,000, imprevistos 10,000, limpieza 2,000/mes, compra 1,000,000, residual 200,000, vida útil 10 años, 20,000 km anuales esperados, combustible a 290/gal con rendimientos de 29 km/gal en ciudad y 58 km/gal en carretera, mantenimiento 2.00/km, neumáticos 1.50/km y mantenimiento pesado 200,000 cada 100,000 km, y se calcula un viaje de 150 km al 60 % en ciudad y 40 % en carretera
- **THEN** la ventana muestra el desglose por rubro, un costo por km de 20.95 y un costo total del viaje de 3,142.50

#### Scenario: Porcentajes que no suman 100
- **WHEN** los porcentajes ingresados suman 90
- **THEN** la ventana muestra un mensaje de error y no presenta resultado, permaneciendo usable

#### Scenario: Cálculo sin vehículo seleccionado
- **WHEN** el usuario pulsa Calcular sin haber elegido un vehículo de la lista o del selector
- **THEN** la ventana muestra un mensaje de error y no presenta resultado

### Requirement: Errores visibles sin perder lo capturado
Toda validación de dominio o de captura numérica SHALL mostrarse como un mensaje comprensible dentro de la ventana, sin cerrar el programa ni borrar los datos ya ingresados en el formulario.

#### Scenario: Precio de combustible inválido
- **WHEN** el usuario guarda un combustible con precio cero o negativo
- **THEN** ve un mensaje de error y el nombre ingresado permanece en el formulario

#### Scenario: Número inválido en un campo
- **WHEN** el usuario escribe texto no numérico en un campo de costo o de km
- **THEN** ve un mensaje de error y el programa continúa abierto en la misma sección

### Requirement: Mismos datos persistentes junto al ejecutable
La interfaz SHALL seguir leyendo y escribiendo `vehiculos.dat` y `combustibles.dat` ubicados junto al ejecutable, cargándolos al iniciar, de modo que los datos creados con la versión de consola aparezcan en la ventana y viceversa.

#### Scenario: Datos de la consola visible en la ventana
- **WHEN** existen archivos `.dat` creados por la versión de consola y el usuario abre la GUI
- **THEN** vehículos y combustibles aparecen en sus listas con sus parámetros intactos

#### Scenario: Apertura desde otro directorio de trabajo
- **WHEN** el programa se inicia desde un acceso directo cuyo directorio de trabajo no es la carpeta del ejecutable
- **THEN** la ventana carga igualmente los `.dat` de la carpeta del ejecutable

### Requirement: Resultados idénticos a la versión de consola
Para los mismos vehículos, combustibles y entradas de viaje, la ventana SHALL producir el mismo costo por km, costo total y desglose por rubro que producía el menú de consola.

#### Scenario: Mismo viaje, mismo resultado
- **WHEN** se calcula en la ventana un viaje que antes se calculaba por consola con idénticos datos
- **THEN** el costo por km, el costo total y cada rubro del desglose coinciden con los de la consola
