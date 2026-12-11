# gestion-vehiculos Specification

## Purpose

Permite mantener el parque de vehículos del programa: crear, listar, editar y borrar vehículos identificados por placa única, cada uno con sus parámetros económicos, su rendimiento de combustible y su asignación de combustible.

## Requirements

### Requirement: Crear vehiculo con parametros completos
El sistema SHALL permitir crear un vehiculo indicando placa, marca, modelo, año, combustible asignado, rendimiento km/galon en ciudad y en carretera, km anuales esperados y los nueve rubros de costo (seguro anual, matricula e impuestos anuales, precio de compra, valor residual, años de vida util, limpieza mensual, mantenimiento por km, imprevistos anuales, neumaticos por km y mantenimiento pesado cada 100,000 km).

#### Scenario: Creacion valida
- **WHEN** el usuario ingresa una placa no repetida, un combustible existente y todos los valores dentro de las validaciones
- **THEN** el vehiculo queda registrado y aparece en el listado de vehiculos

#### Scenario: Creacion sin combustibles registrados
- **WHEN** no existe ningun combustible registrado
- **THEN** el sistema no permite asignar combustible y por tanto no completa la creacion del vehiculo, indicando que primero debe crearse un combustible

### Requirement: Validacion de datos del vehiculo
El sistema SHALL rechazar valores invalidos: costos y montos negativos, km anuales esperados menor o igual que cero, rendimiento menor o igual que cero, años de vida util menor o igual que cero (debe ser entero) y precio de compra menor que el valor residual.

#### Scenario: Km anuales esperados en cero
- **WHEN** el usuario ingresa km anuales esperados de 0
- **THEN** el sistema rechaza el dato sin registrar el vehiculo

#### Scenario: Precio de compra menor que el residual
- **WHEN** el precio de compra es menor que el valor residual
- **THEN** el sistema rechaza el vehiculo indicando el error

#### Scenario: Año de vida util no entero o no positivo
- **WHEN** los años de vida util ingresados son cero, negativos o no enteros
- **THEN** el sistema rechaza el dato sin registrar el vehiculo

### Requirement: Placa unica
La placa SHALL ser la identidad del vehiculo y no podra repetirse entre vehiculos, sin distinguir mayusculas/minusculas ni espacios al principio o al final. La placa puede editarse revalidando la unicidad contra los demas vehiculos.

#### Scenario: Placa duplicada al crear
- **WHEN** el usuario crea un vehiculo con una placa ya registrada (en cualquier combinacion de mayusculas)
- **THEN** el sistema rechaza la creacion informando que la placa ya existe

#### Scenario: Edicion de placa hacia una placa libre
- **WHEN** el usuario edita un vehiculo y cambia su placa por una no registrada por otro vehiculo
- **THEN** el cambio se guarda y el vehiculo se identifica por la nueva placa

#### Scenario: Edicion de placa hacia una placa ajena
- **WHEN** el usuario edita un vehiculo y cambia su placa por la de otro vehiculo existente
- **THEN** el sistema rechaza el cambio y conserva la placa original

### Requirement: Editar y borrar vehiculo
El sistema SHALL permitir editar cualquier vehiculo existente (incluida su placa, con revalidacion) y borrarlo por su placa, reflejando ambos cambios de forma inmediata.

#### Scenario: Borrar vehiculo existente
- **WHEN** el usuario borra un vehiculo por su placa
- **THEN** el vehiculo desaparece del listado y ya no puede seleccionarse para calcular viajes

#### Scenario: Borrar vehiculo inexistente
- **WHEN** el usuario indica una placa no registrada
- **THEN** el sistema informa que no existe y no modifica ningun vehiculo

### Requirement: Persistencia de vehiculos
Los vehiculos SHALL persistir entre ejecuciones del programa en el archivo binario vehiculos.dat, cargandose al iniciar y guardandose tras cada creacion, edicion o borrado.

#### Scenario: Vehiculos sobreviven al cierre
- **WHEN** el usuario cierra el programa tras crear un vehiculo y vuelve a iniciarlo
- **THEN** el vehiculo sigue disponible con sus parametros intactos

#### Scenario: Primera ejecucion sin archivo
- **WHEN** vehiculos.dat no existe al iniciar
- **THEN** el programa inicia con cero vehiculos sin error

### Requirement: Limite de capacidad de vehiculos
El sistema SHALL admitir como maximo 100 vehiculos definidos por la constante MAX_VEHICULOS en el encabezado del modulo vehiculo.

#### Scenario: Registro lleno
- **WHEN** ya existen 100 vehiculos y el usuario intenta crear otro
- **THEN** el sistema rechaza la creacion informando que se alcanzo el maximo
