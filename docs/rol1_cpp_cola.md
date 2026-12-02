# Rol 1 - Cola C++: Proyecto 5 ParqueoListo

## Integrante y responsabilidad

- Proyecto: 5, ParqueoListo: valet parking inteligente.
- Rol: 1, entrada y salida C++ con cola.
- Integrante: por completar.
- Entrega correspondiente: avance 1, sabado 28 de noviembre.

## Estructura del modulo

El modulo implementa una cola estatica con arreglo circular y dos contadores:

- arreglo de hasta 100 vehiculos;
- indice de frente;
- indice de final;
- contador de elementos.

Los registros almacenados son placas de vehiculos representadas como `string`.

## Operaciones obligatorias

- `estaVacia`: determina si no hay vehiculos.
- `estaLlena`: determina si se alcanzo la capacidad.
- `tamano`: devuelve el numero de vehiculos en espera.
- `enqueue`: agrega un vehiculo al final de la cola.
- `dequeue`: extrae el primer vehiculo y deja el turno siguiente.
- `frente`: consulta el siguiente vehiculo sin retirarlo.
- `final`: consulta el ultimo vehiculo sin retirarlo.
- `mostrar`: imprime la cola en el orden de llegada.

Los casos de cola llena y cola vacia generan un mensaje de error y no modifican el estado.

## Reglas de integracion

- Los datos se pasan mediante archivos de texto.
- El archivo compartido es `datos/llegadas.txt`.
- La primera linea contiene `#placa`.
- Cada linea siguiente contiene una sola placa.
- El programa C++ guarda las llegadas en la cola y puede atender al primer vehiculo.
- Los nombres de estructuras, archivos y operaciones no se cambian sin aviso al equipo.

## Pruebas del avance

1. Encolar un vehiculo.
2. Consultar frente y final.
3. Encolar hasta alcanzar la capacidad.
4. Intentar encolar con la cola llena.
5. Desencolar un vehiculo.
6. Desencolar todos los vehiculos.
7. Intentar desencolar con la cola vacia.
8. Leer el archivo de llegadas y conservar el orden de entrada.
