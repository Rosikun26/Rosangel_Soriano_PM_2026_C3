# Tasks

## 1. Encabezados y modulo de combustibles

- [x] 1.1 Crear `vehiculo.h`, `combustible.h`, `calculo.h` y `menu.h` con estructuras, constantes (`MAX_VEHICULOS 100`, `MAX_COMBUSTIBLES 20`, largos de texto, nombres de archivo `.dat`, `TOLERANCIA_PORCENTAJE 0.01`) y prototipos segun design.md; verificar que compilan junto a un `main.c` minimo sin errores.
- [x] 1.2 Implementar en `combustible.c` la carga con `fread` al iniciar (archivo ausente = cero registros) y el guardado con `fwrite` del arreglo completo tras cada cambio; verificar creando dos tipos, reiniciando la carga y comprobando que persisten con su codigo, nombre y precio.
- [x] 1.3 Implementar en `combustible.c` crear (codigo = maximo existente + 1, nombre unico normalizado sin espacios extremos y sin distinguir mayusculas, precio > 0), editar nombre/precio conservando el codigo y borrar; verificar que nombre duplicado y precio cero/negativo se rechazan y que el renombre no altera el codigo.

## 2. Modulo de vehiculos

- [x] 2.1 Implementar en `vehiculo.c` la carga desde `vehiculos.dat` y el guardado del arreglo completo tras cada cambio; verificar que un vehiculo creado sobrevive a una recarga y que sin archivo se inicia con cero vehiculos.
- [x] 2.2 Implementar crear vehiculo con placa unica normalizada, combustible asignado por codigo, rendimientos > 0, km anuales esperados > 0, años de vida util entero > 0, precio de compra >= valor residual y costos >= 0; verificar el rechazo de placa duplicada en cualquier combinacion de mayusculas y de cada dato invalido de la spec `gestion-vehiculos`.
- [x] 2.3 Implementar editar vehiculo (incluida la placa, revalidando unicidad contra los demas), borrar por placa, busqueda por placa y la consulta "usa este codigo de combustible"; verificar que editar hacia placa ajena se rechaza conservando la original y que la consulta refleja correctamente los codigos en uso.
- [x] 2.4 Verificar el limite `MAX_VEHICULOS`: con 100 vehiculos registrados la creacion de otro es rechazada informando el maximo.

## 3. Modulo de calculo puro

- [x] 3.1 Implementar en `calculo.c` la validacion del viaje (km > 0; porcentajes decimales entre 0 y 100 cuya suma sea 100 ± `TOLERANCIA_PORCENTAJE`) sin leer consola ni archivos; verificar que 60 + 30 se rechaza y que 62.5 + 37.5 se acepta.
- [x] 3.2 Implementar las formulas del design.md (depreciacion anual lineal, prorrateo de fijos entre km anuales esperados con limpieza mensual x 12, combustible por km ciudad/carretera ponderado, mantenimiento pesado / 100000, totales) devolviendo la estructura de desglose por rubro en $/km y $ del viaje; verificar con el ejemplo de la spec `calculo-viajes`: costo/km 20.95 y viaje de 150 km = 3,142.50.
- [x] 3.3 Confirmar que `calculo.c` no contiene `printf`/`scanf` ni acceso a archivos (revision de includes y simbolos); verificar que repetir la misma llamada produce el mismo desglose.

## 4. Menu de consola e integracion

- [x] 4.1 Implementar `main.c` (carga de ambos modulos al iniciar) y `menu.c` con menu principal (Vehiculos, Combustibles, Calcular viaje, Salir) y submenus crear/listar/editar/borrar, todo en español y **sin tildes**; verificar navegacion completa sin mensajes de error y textos visibles solo ASCII.
- [x] 4.2 Endurecer la entrada del menu: lecturas numericas y de texto validadas, descarte de la linea invalida y repeticion de la peticion; verificar que teclear letras en un campo numerico no bloquea ni entra en bucle.
- [x] 4.3 Implementar en el menu las validaciones cruzadas: asignar solo combustibles existentes al crear/editar vehiculo, bloquear el borrado de un combustible en uso consultando al modulo vehiculo, y resolver el combustible por codigo antes de calcular; verificar ambos bloqueos con mensajes claros.
- [x] 4.4 Implementar la opcion de calcular viaje: pide placa, km totales y ambos porcentajes, invoca a `calculo` y presenta el desglose por rubro ($/km y $ del viaje, 2 decimales) con costo total y costo por km, sin guardar el viaje; verificar en pantalla el ejemplo 20.95/km y 3,142.50 del viaje de 150 km.

## 5. Verificacion integral

- [x] 5.1 Prueba de persistencia extremo a extremo: crear combustible y vehiculo, cerrar el programa, reiniciarlo y comprobar que ambos siguen disponibles y que el calculo usa el precio por galon actual del catalogo.
- [x] 5.2 Comprobar los escenarios de las tres specs no cubiertos arriba: limite de 20 combustibles, edicion de placa valida e invalida, borrado de vehiculo y de combustible sin uso, y que un viaje calculado no persiste tras reiniciar.
- [x] 5.3 Compilar los cinco modulos sin advertencias y ejecutar el ejemplo completo de la spec `calculo-viajes` a traves del menu; verificar costo/km 20.95 y total 3,142.50 en la salida final.

## Workflow follow-up

- La implementacion se ejecuta fuera de explore con `/opsx-apply` una vez revisadas estas tareas.
- Archivar el cambio con `/opsx-archive` cuando la implementacion este verificada y revisada.
