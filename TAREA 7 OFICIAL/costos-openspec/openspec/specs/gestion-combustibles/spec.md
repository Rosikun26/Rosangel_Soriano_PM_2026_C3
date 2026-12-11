# gestion-combustibles Specification

## Purpose

Permite mantener el catalogo global de tipos de combustible y su precio por galon, del cual dependen los vehiculos: un cambio de precio actualiza el costo de todos los vehiculos que usan ese tipo, y un tipo en uso no puede borrarse.

## Requirements

### Requirement: Crear tipo de combustible
El sistema SHALL permitir crear un tipo de combustible con un nombre unico (sin distinguir mayusculas/minusculas ni espacios al principio o al final) y un precio por galon mayor que cero. Cada tipo recibe un codigo interno unico e inmutable que lo identifica frente a los vehiculos.

#### Scenario: Creacion valida
- **WHEN** el usuario ingresa un nombre no repetido y un precio por galon mayor que cero
- **THEN** el tipo queda registrado con su codigo interno y el precio indicado

#### Scenario: Nombre duplicado
- **WHEN** el usuario crea un tipo cuyo nombre ya existe en cualquier combinacion de mayusculas
- **THEN** el sistema rechaza la creacion informando que el nombre ya existe

#### Scenario: Precio invalido
- **WHEN** el precio por galon ingresado es cero o negativo
- **THEN** el sistema rechaza el tipo sin registrarlo

### Requirement: Editar tipo de combustible
El sistema SHALL permitir editar el nombre y el precio por galon de un tipo existente. El codigo interno SHALL permanecer inmutable, de modo que los vehiculos asignados sigan apuntando al mismo tipo tras la edicion.

#### Scenario: Cambio de precio global
- **WHEN** el usuario edita el precio por galon de un tipo
- **THEN** los calculos posteriores de todo vehiculo que usa ese tipo usan el nuevo precio sin tocar los vehiculos

#### Scenario: Cambio de nombre
- **WHEN** el usuario renombra un tipo a un nombre libre
- **THEN** el nuevo nombre se aplica y los vehiculos asignados conservan su asignacion

#### Scenario: Renombre hacia nombre ocupado
- **WHEN** el usuario renombra un tipo a un nombre ya usado por otro tipo
- **THEN** el sistema rechaza el cambio y conserva el nombre original

### Requirement: Bloqueo de borrado en uso
El sistema SHALL impedir borrar un tipo de combustible mientras al menos un vehiculo lo tenga asignado.

#### Scenario: Borrado bloqueado por uso
- **WHEN** el usuario intenta borrar un tipo asignado a un vehiculo
- **THEN** el sistema rechaza el borrado e informa que el combustible esta en uso

#### Scenario: Borrado de tipo sin uso
- **WHEN** el usuario borra un tipo que ningun vehiculo usa
- **THEN** el tipo desaparece del catalogo y su nombre queda libre para un uso futuro

### Requirement: Persistencia de combustibles
Los combustibles SHALL persistir entre ejecuciones del programa en el archivo binario combustibles.dat, cargandose al iniciar y guardandose tras cada creacion, edicion o borrado.

#### Scenario: Combustibles sobreviven al cierre
- **WHEN** el usuario cierra el programa tras crear un tipo y vuelve a iniciarlo
- **THEN** el tipo sigue disponible con su codigo interno, nombre y precio intactos

#### Scenario: Primera ejecucion sin archivo
- **WHEN** combustibles.dat no existe al iniciar
- **THEN** el programa inicia con cero combustibles sin error

### Requirement: Limite de capacidad de combustibles
El sistema SHALL admitir como maximo 20 tipos de combustible definidos por la constante MAX_COMBUSTIBLES en el encabezado del modulo combustible.

#### Scenario: Catalogo lleno
- **WHEN** ya existen 20 tipos y el usuario intenta crear otro
- **THEN** el sistema rechaza la creacion informando que se alcanzo el maximo
