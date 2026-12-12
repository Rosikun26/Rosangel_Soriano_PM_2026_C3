# pingpong-game Specification

## Purpose

Define el comportamiento observable del juego de ping pong en terminal: modos de juego, controles, física de rebote, marcador, pausa, condición de victoria y reinicio, para que pueda jugarse en Ubuntu/WSL con una interfaz de texto.

## Requirements

### Requirement: Menú de inicio con selección de modo
Al iniciar, el juego SHALL mostrar un menú que permita elegir entre jugar en modo de 1 jugador contra la computadora o en modo de 2 jugadores en el mismo teclado.

#### Scenario: Elegir modo de un jugador
- **WHEN** el jugador selecciona la opción de 1 jugador en el menú
- **THEN** comienza una partida contra la pala controlada por la computadora

#### Scenario: Elegir modo de dos jugadores
- **WHEN** el jugador selecciona la opción de 2 jugadores en el menú
- **THEN** comienza una partida con dos palas controladas por el teclado local

### Requirement: Controles de teclado
Durante la partida, el sistema SHALL responder a `w`/`s` para mover la pala del jugador 1, flecha arriba/abajo para la del jugador 2, `p` para pausar o reanudar y `q` para salir.

#### Scenario: Mover la pala del jugador 1
- **WHEN** el jugador 1 pulsa `w` o `s`
- **THEN** su pala se mueve hacia arriba o hacia abajo respectivamente, sin salir de la pantalla

#### Scenario: Mover la pala del jugador 2
- **WHEN** el jugador 2 pulsa la flecha arriba o abajo
- **THEN** su pala se mueve hacia arriba o hacia abajo respectivamente, sin salir de la pantalla

#### Scenario: Salir de la partida con q
- **WHEN** el jugador pulsa `q`
- **THEN** el juego termina y se cierra la interfaz de terminal limpiamente

### Requirement: Pausa
El sistema SHALL permitir pausar la partida con `p`, deteniendo el movimiento de la pelota y de las palas hasta reanudarla.

#### Scenario: Pausar y reanudar
- **WHEN** el jugador pulsa `p` durante la partida
- **THEN** la partida se pausa y permanece detenida hasta que se vuelva a pulsar `p`, momento en que continúa

### Requirement: Rebote de la pelota
La pelota SHALL rebotar al chocar con las paredes superior e inferior de la cancha y al golpear las palas, invirtiendo su dirección horizontal al golpear una pala.

#### Scenario: Rebote en pared horizontal
- **WHEN** la pelota alcanza la pared superior o inferior
- **THEN** su dirección vertical se invierte y permanece dentro de la cancha

#### Scenario: Rebote en una pala
- **WHEN** la pelota choca con la pala de un jugador
- **THEN** su dirección horizontal se invierte y sigue en juego

### Requirement: Incremento de velocidad por golpe
Cada vez que la pelota golpea una pala, su velocidad SHALL aumentar ligeramente.

#### Scenario: Velocidad tras un golpe
- **WHEN** la pelota rebota en una pala
- **THEN** su velocidad es mayor que antes del golpe, dentro de un límite máximo que mantiene el juego jugable

### Requirement: Marcador y puntuación
El sistema SHALL mostrar un marcador visible con los puntos de cada jugador y SHALL otorgar un punto al jugador contrario cuando la pelota sale por el lado de la cancha de un jugador.

#### Scenario: Punto al jugador contrario
- **WHEN** la pelota sale por el lado izquierdo o derecho de la cancha
- **THEN** se otorga un punto al jugador del lado opuesto y el marcador en pantalla se actualiza

### Requirement: Condición de victoria
La partida SHALL terminar cuando un jugador alcanza 7 puntos, y ese jugador SHALL ser declarado ganador.

#### Scenario: Ganar con 7 puntos
- **WHEN** un jugador llega a 7 puntos
- **THEN** la partida termina y se muestra una pantalla indicando que ese jugador ganó

### Requirement: Fin de partida con reinicio o salida
Al terminar la partida, la pantalla de resultados SHALL permitir reiniciar una nueva partida o salir del juego.

#### Scenario: Reiniciar tras la victoria
- **WHEN** el jugador elige reiniciar en la pantalla de resultados
- **THEN** el marcador vuelve a cero y comienza una nueva partida (regresando al menú o al mismo modo, según se implemente)

#### Scenario: Salir tras la victoria
- **WHEN** el jugador elige salir en la pantalla de resultados
- **THEN** el juego se cierra limpiamente y la terminal queda en su estado normal

### Requirement: Controles visibles en pantalla
Durante la partida, el sistema SHALL mostrar en pantalla un recordatorio de los controles de cada jugador, la pausa y la salida.

#### Scenario: Controles durante la partida
- **WHEN** hay una partida en curso
- **THEN** la pantalla muestra los controles disponibles junto a la cancha

### Requirement: Pausa breve tras cada punto
Tras anotarse un punto, el sistema SHALL mantener la pelota detenida durante una pausa breve antes del siguiente saque.

#### Scenario: Pausa después de un punto
- **WHEN** un jugador anota un punto
- **THEN** la pelota queda detenida una breve pausa, el marcador actualizado permanece visible y después se reanuda el juego con un nuevo saque

### Requirement: Compilación con Makefile
El proyecto SHALL compilarse con `make` usando `gcc` y enlazando la biblioteca ncurses (`-lncurses`), y SHALL ejecutarse en Ubuntu (incluido WSL).

#### Scenario: Compilar el proyecto
- **WHEN** se ejecuta `make` en la raíz del proyecto
- **THEN** se genera un ejecutable del juego sin errores

#### Scenario: Ejecutar en Ubuntu/WSL
- **WHEN** se ejecuta el binario compilado en una terminal de Ubuntu o WSL con ncurses instalado
- **THEN** el juego muestra el menú de inicio y es jugable con el teclado
