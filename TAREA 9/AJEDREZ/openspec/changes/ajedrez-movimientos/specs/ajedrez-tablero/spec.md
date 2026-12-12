# Spec Delta

## ADDED Requirements

### Requirement: Movimiento del peón

El sistema SHALL mover el peón una casilla hacia adelante si la casilla está vacía, SHALL permitir avanzar dos casillas desde su casilla inicial si ambas están vacías, y SHALL permitir capturar en diagonal hacia adelante. El peón MUST NOT capturar hacia adelante ni retroceder.

#### Scenario: Avance simple

- **WHEN** el peón se mueve a la casilla inmediata de enfrente y está vacía
- **THEN** el movimiento es válido

#### Scenario: Avance doble inicial

- **WHEN** el peón está en su casilla inicial y las dos casillas de enfrente están vacías
- **THEN** puede avanzar una o dos casillas

#### Scenario: Captura diagonal

- **WHEN** el peón intenta moverse en diagonal hacia adelante y hay una pieza rival en la casilla destino
- **THEN** el movimiento es válido y captura la pieza

#### Scenario: Sin captura frontal ni retroceso

- **WHEN** el peón intenta capturar la pieza situada justo enfrente o moverse hacia atrás
- **THEN** el movimiento no es válido

### Requirement: Movimiento de la torre

El sistema SHALL mover la torre en línea recta por filas o columnas, cualquier número de casillas, sin saltar sobre piezas.

#### Scenario: Desplazamiento en línea

- **WHEN** la torre se mueve por su fila o columna y no hay piezas entre origen y destino
- **THEN** el movimiento es válido hasta la casilla libre o la primera pieza rival

#### Scenario: Casillas bloqueadas

- **WHEN** hay una pieza entre la torre y la casilla destino
- **THEN** el movimiento no es válido

### Requirement: Movimiento del alfil

El sistema SHALL mover el alfil en diagonal cualquier número de casillas, sin saltar sobre piezas.

#### Scenario: Desplazamiento en diagonal

- **WHEN** el alfil se mueve en diagonal y no hay piezas entre origen y destino
- **THEN** el movimiento es válido hasta la casilla libre o la primera pieza rival

#### Scenario: Casillas bloqueadas en diagonal

- **WHEN** hay una pieza entre el alfil y la casilla destino
- **THEN** el movimiento no es válido

### Requirement: Movimiento de la dama

El sistema SHALL mover la dama combinando los movimientos de torre y alfil (filas, columnas y diagonales), sin saltar sobre piezas.

#### Scenario: Desplazamiento combinado

- **WHEN** la dama se mueve en línea recta o en diagonal y no hay piezas entre origen y destino
- **THEN** el movimiento es válido hasta la casilla libre o la primera pieza rival

#### Scenario: Dama bloqueada

- **WHEN** hay una pieza entre la dama y la casilla destino
- **THEN** el movimiento no es válido

### Requirement: Movimiento del rey

El sistema SHALL mover el rey una sola casilla en cualquier dirección (horizontal, vertical o diagonal).

#### Scenario: Un paso en cualquier dirección

- **WHEN** el rey se mueve a una casilla adyacente libre o con pieza rival
- **THEN** el movimiento es válido

#### Scenario: Más de una casilla

- **WHEN** el rey intenta moverse más de una casilla
- **THEN** el movimiento no es válido

### Requirement: Movimiento del caballo

El sistema SHALL mover el caballo en L (dos casillas en una dirección y una en perpendicular) y SHALL permitirle saltar sobre otras piezas.

#### Scenario: Salto en L

- **WHEN** el caballo se mueve en L a una casilla libre o con pieza rival, aunque haya piezas en el camino
- **THEN** el movimiento es válido

#### Scenario: Movimiento que no es en L

- **WHEN** el caballo intenta un desplazamiento que no tiene forma de L
- **THEN** el movimiento no es válido

### Requirement: Captura y ocupación de casillas

El sistema SHALL impedir que cualquier pieza caiga en una casilla ocupada por una pieza propia, y SHALL permitir capturar una pieza rival si la casilla está dentro del alcance de la pieza.

#### Scenario: No capturar pieza propia

- **WHEN** una pieza intenta moverse a una casilla ocupada por otra pieza propia
- **THEN** el movimiento no es válido

#### Scenario: Captura en alcance

- **WHEN** una pieza intenta moverse a una casilla con pieza rival dentro de su alcance de movimiento
- **THEN** el movimiento es válido y captura la pieza rival

### Requirement: Resaltado de casillas alcanzables

El sistema SHALL resaltar, al seleccionar una pieza propia con `Enter`, todas las casillas a las que puede moverse, y SHALL resaltar de forma distinta las casillas con una pieza rival capturable respecto de las casillas vacías.

#### Scenario: Resaltar al seleccionar

- **WHEN** el jugador selecciona una pieza propia con `Enter`
- **THEN** se resaltan todas las casillas alcanzables por esa pieza

#### Scenario: Capturas distinguidas

- **WHEN** una pieza seleccionada tiene movimientos a casillas vacías y capturas posibles
- **THEN** las casillas con pieza rival capturable se resaltan de forma distinta a las vacías

### Requirement: Restricción del movimiento a casillas resaltadas

El sistema SHALL permitir mover la pieza seleccionada solo a una de las casillas resaltadas. Si el jugador presiona `Enter` en otra casilla, MUST NOT ocurrir ningún movimiento y SHALL mostrarse un aviso breve.

#### Scenario: Mover a casilla resaltada

- **WHEN** la pieza está seleccionada y el jugador presiona `Enter` en una casilla resaltada
- **THEN** la pieza se mueve a esa casilla

#### Scenario: Enter en casilla no resaltada

- **WHEN** la pieza está seleccionada y el jugador presiona `Enter` en una casilla no resaltada
- **THEN** no ocurre ningún movimiento
- **AND** se muestra un aviso breve

### Requirement: Pieza sin movimientos posibles

El sistema SHALL avisar cuando la pieza seleccionada no tiene ningún movimiento posible y SHALL permitir elegir otra pieza. `Esc` SHALL cancelar la selección.

#### Scenario: Aviso sin movimientos

- **WHEN** el jugador selecciona una pieza propia que no tiene movimientos posibles
- **THEN** se muestra un aviso
- **AND** el jugador puede seleccionar otra pieza

#### Scenario: Cancelar con Esc

- **WHEN** hay una pieza seleccionada y el jugador presiona `Esc`
- **THEN** la selección se cancela y se limpian los resaltados

## MODIFIED Requirements

### Requirement: Turnos alternados entre dos jugadores

El sistema SHALL permitir que dos jugadores jueguen en el mismo teclado, empezando por las blancas, y SHALL alternar el turno después de cada movimiento válido. Al cambiar el turno, el cursor SHALL saltar automáticamente a `e2` cuando juegan las blancas y a `e7` cuando juegan las negras.

#### Scenario: Inicio con blancas

- **WHEN** el juego arranca
- **THEN** se indica que el turno es de las blancas

#### Scenario: Alternancia tras mover

- **WHEN** un jugador mueve una pieza
- **THEN** el turno pasa al otro jugador
- **AND** la pantalla indica el nuevo turno

#### Scenario: El cursor salta al lado del jugador en turno

- **WHEN** termina un movimiento y pasa el turno
- **THEN** el cursor se coloca en `e2` si el turno es de las blancas o en `e7` si es de las negras

### Requirement: Selección y movimiento básico

El sistema SHALL permitir seleccionar una pieza propia con `Enter`, resaltar la casilla seleccionada y las casillas alcanzables, moverla a una casilla alcanzable con otro `Enter`, y cancelar la selección con `Esc`. El sistema SHALL impedir mover una pieza del rival, capturar una pieza propia o mover a una casilla no alcanzable según las reglas de la pieza.

#### Scenario: Seleccionar y mover

- **WHEN** el cursor está sobre una pieza del jugador en turno y presiona `Enter`
- **THEN** la pieza queda seleccionada y su casilla se resalta
- **AND** al mover el cursor a una casilla alcanzable y presionar `Enter`, la pieza se mueve a esa casilla

#### Scenario: Captura de pieza rival

- **WHEN** una pieza seleccionada se mueve a una casilla alcanzable ocupada por una pieza del rival
- **THEN** la pieza rival se elimina y la pieza seleccionada ocupa esa casilla

#### Scenario: Cancelar selección

- **WHEN** hay una pieza seleccionada y el jugador presiona `Esc`
- **THEN** la selección se cancela y la pieza permanece en su casilla original

#### Scenario: No mover pieza rival

- **WHEN** el cursor está sobre una pieza del rival y el jugador presiona `Enter`
- **THEN** la pieza no se selecciona

#### Scenario: No capturar pieza propia

- **WHEN** una pieza está seleccionada y el jugador intenta moverla a una casilla con otra pieza propia
- **THEN** el movimiento no se realiza

#### Scenario: Movimiento ilegal según la pieza

- **WHEN** una pieza está seleccionada y el jugador intenta moverla a una casilla que no está dentro de su alcance legal
- **THEN** el movimiento no se realiza

### Requirement: Información en pantalla

El sistema SHALL mostrar de quién es el turno de forma destacada y los controles disponibles durante la partida.

#### Scenario: Indicadores visibles

- **WHEN** el juego está en curso
- **THEN** se muestra el turno actual destacado
- **AND** se muestran los controles: flechas para mover el cursor, `Enter` para seleccionar/mover, `Esc` para cancelar y `Q` para salir
