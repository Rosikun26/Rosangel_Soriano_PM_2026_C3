# ajedrez-tablero Specification

## Purpose

Define el tablero de ajedrez en la terminal, la disposición inicial de las piezas, el cursor navegable y el movimiento básico de piezas entre dos jugadores locales alternando turnos.

## Requirements

### Requirement: Dibujo del tablero

El sistema SHALL dibujar un tablero de 8x8 en la terminal con casillas claras y oscuras alternadas y SHALL mostrar coordenadas en los bordes: columnas `a`-`h` y filas `1`-`8`. Las casillas claras SHALL ser de tono arena/beige y las oscuras marrón oscuro, usando la paleta de 256 colores de ncurses, con contraste suficiente respecto a las piezas.

#### Scenario: Tablero visible al iniciar

- **WHEN** el juego arranca
- **THEN** se muestra un tablero 8x8 con las casillas alternando color
- **AND** se muestran las etiquetas `a`-`h` en las columnas y `1`-`8` en las filas

#### Scenario: Colores de las casillas

- **WHEN** se observa el tablero en un terminal con soporte de 256 colores
- **THEN** las casillas claras se ven en tono arena/beige y las oscuras en marrón oscuro
- **AND** las piezas resultan legibles sobre ambos tonos

#### Scenario: Orientación del tablero

- **WHEN** se observa el tablero
- **THEN** la fila `1` (blancas) aparece en la parte inferior y la fila `8` (negras) en la superior
- **AND** la columna `a` aparece a la izquierda y la `h` a la derecha

### Requirement: Posición inicial de las piezas

El sistema SHALL colocar las 32 piezas en su posición inicial estándar de ajedrez, mostrando los símbolos Unicode reales del ajedrez (rey, dama, torre, alfil, caballo y peón). SHALL usar los glifos rellenos para ambos bandos, mostrando las piezas blancas en color blanco y las negras en color negro.

#### Scenario: Disposición inicial

- **WHEN** el juego arranca
- **THEN** la fila `1` contiene torres, caballos, alfiles, dama y rey en las columnas correctas, y la fila `2` ocho peones
- **AND** la fila `8` contiene la disposición simétrica en negras y la fila `7` ocho peones
- **AND** las filas `3` a `6` están vacías

#### Scenario: Símbolos y colores de las piezas

- **WHEN** se observan las piezas en pantalla
- **THEN** cada tipo de pieza muestra su símbolo Unicode de ajedrez
- **AND** las piezas blancas se ven en color blanco y las negras en color negro, usando los glifos rellenos para ambos bandos

### Requirement: Turnos alternados entre dos jugadores

El sistema SHALL permitir que dos jugadores jueguen en el mismo teclado, empezando por las blancas, y SHALL alternar el turno después de cada movimiento válido.

#### Scenario: Inicio con blancas

- **WHEN** el juego arranca
- **THEN** se indica que el turno es de las blancas

#### Scenario: Alternancia tras mover

- **WHEN** un jugador mueve una pieza
- **THEN** el turno pasa al otro jugador
- **AND** la pantalla indica el nuevo turno

### Requirement: Cursor navegable

El sistema SHALL mostrar un cursor sobre el tablero que se desplaza con las flechas del teclado y SHALL limitar su movimiento a las casillas del tablero.

#### Scenario: Movimiento del cursor

- **WHEN** el jugador presiona una flecha
- **THEN** el cursor se mueve una casilla en esa dirección si la casilla destino está dentro del tablero

#### Scenario: Límite del tablero

- **WHEN** el cursor está en el borde y el jugador presiona la flecha hacia afuera
- **THEN** el cursor permanece en su casilla sin salir del tablero

### Requirement: Selección y movimiento básico

El sistema SHALL permitir seleccionar una pieza propia con `Enter`, resaltar la casilla seleccionada, moverla a una casilla destino vacía o ocupada por una pieza rival con otro `Enter`, y cancelar la selección con `Esc`. El sistema SHALL impedir mover una pieza del rival o capturar una pieza propia.

#### Scenario: Seleccionar y mover

- **WHEN** el cursor está sobre una pieza del jugador en turno y presiona `Enter`
- **THEN** la pieza queda seleccionada y su casilla se resalta
- **AND** al mover el cursor a una casilla vacía o con pieza rival y presionar `Enter`, la pieza se mueve a esa casilla

#### Scenario: Captura de pieza rival

- **WHEN** una pieza seleccionada se mueve a una casilla ocupada por una pieza del rival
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

### Requirement: Información en pantalla

El sistema SHALL mostrar de quién es el turno y los controles disponibles durante la partida.

#### Scenario: Indicadores visibles

- **WHEN** el juego está en curso
- **THEN** se muestra el turno actual
- **AND** se muestran los controles: flechas para mover el cursor, `Enter` para seleccionar/mover, `Esc` para cancelar y `Q` para salir

### Requirement: Salida del juego

El sistema SHALL terminar la partida cuando el jugador presione `Q` y SHALL restaurar la terminal a su estado anterior.

#### Scenario: Salir con Q

- **WHEN** el jugador presiona `Q`
- **THEN** el juego termina
- **AND** la terminal queda restaurada a su estado normal

### Requirement: Estructura del proyecto y compilación

El sistema SHALL organizarse en varios archivos dentro de `src/` y SHALL compilarse con un `Makefile` que use `gcc` y enlace `ncursesw` (`-lncursesw`), con comentarios en español, funcionando en Ubuntu (WSL).

#### Scenario: Compilar con make

- **WHEN** el usuario ejecuta `make` en la raíz del proyecto
- **THEN** se genera un ejecutable a partir de los archivos de `src/` usando `gcc` con `-lncursesw`

### Requirement: Soporte de caracteres anchos

El sistema SHALL llamar a `setlocale` al inicializar para habilitar la configuración regional y SHALL usar la biblioteca `ncursesw`, de modo que los símbolos Unicode de las piezas se dibujen correctamente.

#### Scenario: Inicialización de la configuración regional

- **WHEN** el juego arranca
- **THEN** se llama a `setlocale` antes de inicializar ncurses
- **AND** los símbolos Unicode de las piezas se muestran correctamente en el terminal
