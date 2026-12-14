# Informe tecnico - Rol 1: Entrada y salida

## Datos del integrante

- Proyecto: ParqueoListo, valet parking inteligente.
- Integrante y autor de esta seccion: Icker Omar Hernandez Escobar.
- Area de responsabilidad: registro de llegadas y solicitudes de salida.
- Lenguaje: C++.

## Objetivo del modulo

Registrar los vehiculos que llegan, conservar su orden de atencion, organizar
las solicitudes de salida y compartir los registros con el Rol 2. El menu
tambien informa el tiempo promedio que los registros atendidos permanecieron
esperando durante la sesion actual.

## Estructuras implementadas

### Cola estatica

`ColaEstatica` guarda placas en un arreglo circular de capacidad 100. Mantiene
indices para el frente y el final, ademas de un contador. En el programa se usa
para la cola de llegadas.

Operaciones disponibles: `enqueue`, `dequeue`, `frente`, `final`, `estaVacia`,
`estaLlena`, `tamano` y `mostrar`. El destructor no necesita liberar memoria
dinamica porque la estructura usa un arreglo propio.

### Cola enlazada

`ColaEnlazada` utiliza nodos con un enlace al siguiente nodo y referencias al
primer y ultimo nodo. En el programa se usa para la cola de solicitudes de
salida. El destructor recorre y libera todos los nodos.

Operaciones disponibles: `enqueue`, `dequeue`, `frente`, `final`, `estaVacia`,
`tamano` y `mostrar`.

## Complejidad Big O

| Operacion | Cola estatica | Cola enlazada |
|---|---:|---:|
| `enqueue` | O(1) | O(1) |
| `dequeue` | O(1) | O(1) |
| `frente` | O(1) | O(1) |
| `final` | O(1) | O(1) |
| `estaVacia` / `estaLlena` | O(1) | O(1) para `estaVacia` |
| `tamano` | O(1) | O(1) |
| `mostrar` | O(n) | O(n) |
| Liberar memoria al destruir | No aplica | O(n) |

`n` representa la cantidad de elementos de la cola. La cola estatica tiene
capacidad fija de 100; la enlazada crece dinamicamente mientras haya memoria.
El programa mantiene aparte una lista de instantes de espera; retirar el
instante procesado desplaza las marcas pendientes (O(k)), sin cambiar la
complejidad O(1) de las operaciones de las colas.

## Decisiones de implementacion

- Se eligio una cola estatica para llegadas porque el proyecto requiere
  representar la fila de entrada y demostrar el caso de capacidad alcanzada.
- Se eligio una cola enlazada para las solicitudes de salida, que no tienen
  una capacidad fija en el modulo.
- Ambos tipos de cola conservan el orden FIFO: primero en entrar, primero en
  salir.
- Los metodos informan cuando una cola esta vacia o llena y no realizan la
  operacion invalida.
- El reporte calcula el promedio desde que cada registro se carga o ingresa
  durante esta ejecucion hasta que se atiende. Los registros importados empiezan
  a contar al momento de cargarse; no se presenta como un promedio historico.

## Menu de consola

El programa permite:

1. Cargar llegadas y solicitudes de los archivos compartidos.
2. Registrar una llegada con placa y hora estimada de salida.
3. Atender la siguiente llegada.
4. Registrar una solicitud de salida.
5. Atender la siguiente solicitud.
6. Mostrar las colas y el siguiente turno.
7. Consultar el reporte de espera.
8. Ejecutar pruebas de casos limite.

Para evitar cargar dos veces los mismos registros, iniciar la demostracion con
la opcion 1 antes de registrar nuevas llegadas o solicitudes.

## Archivos e integracion

Se conserva el formato que consume el Rol 2, documentado en
`docs/rol2_cpp_pila.md`. El programa busca `datos/` desde la raiz del
repositorio o desde la carpeta del Rol 1.

| Archivo | Formato | Rol 1 | Rol 2 |
|---|---|---|---|
| `datos/llegadas.txt` | `placa;HH:MM`, un registro por linea | Lee y agrega llegadas | Lee llegadas y las estaciona |
| `datos/solicitudes_salida.txt` | Una placa por linea | Lee y agrega solicitudes | Lee solicitudes y procesa salidas |
| `datos/movimientos.txt` | Texto de resultados producido por el modulo | No lo modifica | Escribe resultados del estacionamiento |

Los archivos de entrada pueden contener lineas vacias o comentarios que
comienzan con `#`. La hora de salida estimada se valida con formato `HH:MM`.
Las llegadas se leen y escriben como `placa;HH:MM`, que es el formato requerido
por el Rol 2.

Ejemplo de llegada:

```text
HAA101;18:00
```

Ejemplo de solicitud:

```text
HAA101
```

Al registrar datos desde el menu, el programa los agrega al archivo
correspondiente para que el Rol 2 pueda leerlos. Antes de repetir una
demostracion integrada, el equipo debe acordar y preparar los datos de entrada
para evitar reprocesar registros de una ejecucion anterior.

## Pruebas de casos limite

La opcion de pruebas verifica:

- `dequeue`, `frente` y `final` en cola estatica vacia.
- Llenar la cola estatica hasta 100 elementos y rechazar un elemento adicional.
- Orden correcto del frente y final de la cola estatica.
- Vaciar por completo la cola estatica.
- `dequeue` y `frente` en cola enlazada vacia.
- Insertar y retirar un solo elemento enlazado, verificando frente y final.
- Intentar retirar de nuevo cuando la cola enlazada queda vacia.

## Evidencia para el informe

Agregar capturas reales de la ejecucion antes de entregar:

1. Menu y carga de `llegadas.txt` y `solicitudes_salida.txt`.
2. Registro y atencion de una llegada y una solicitud de salida.
3. Reporte de espera promedio.
4. Resultado de las pruebas de casos limite.
5. Archivos compartidos despues de registrar datos nuevos.

## Integracion del escenario final

El Rol 1 produce `llegadas.txt` y `solicitudes_salida.txt`. El Rol 2 consume
ambos archivos para estacionar vehiculos y procesar las salidas; luego genera
`movimientos.txt`. Las aplicaciones de los Roles 3 y 4 usan los archivos reales
del proyecto para mostrar el mapa y comunicar el estado al usuario. Para la
demostracion se deben coordinar los datos y ejecutar el escenario completo de
principio a fin.

## Compilacion y ejecucion

Desde la raiz del repositorio, con un compilador C++14:

```text
g++ -std=c++14 rol1_cpp_cola\main.cpp rol1_cpp_cola\ColaEstatica.cpp rol1_cpp_cola\ColaEnlazada.cpp -o rol1_cpp_cola\parqueolisto.exe
rol1_cpp_cola\parqueolisto.exe
```
