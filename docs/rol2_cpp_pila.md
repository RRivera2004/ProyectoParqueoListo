# Rol 2 - Callejones (C++, consola)

## Responsabilidad

El modulo `rol2_cpp_pila` simula el estacionamiento en callejones de una sola
entrada. Cada callejon es una `PilaEstatica` de capacidad fija y el parqueo es
un arreglo de pilas. La zona de desborde en la calle es una `PilaEnlazada`.
Entrega `datos/movimientos.txt` para los otros roles.

## Archivos del modulo

| Archivo | Contenido |
|---|---|
| `Carro.h` | `struct Carro` (placa y hora de salida en minutos) y `horaTexto()` |
| `PilaEstatica.h/.cpp` | Pila con arreglo de capacidad fija (callejones) |
| `PilaEnlazada.h/.cpp` | Pila con nodos, punteros y destructor (desborde) |
| `Parqueo.h/.cpp` | Arreglo de callejones, regla de estacionar y retiro con pila auxiliar |
| `Archivos.h/.cpp` | Lectura de `zonas.txt`, `llegadas.txt` y `solicitudes_salida.txt` |
| `Pruebas.h/.cpp` | Programa de pruebas: salida esperada al lado de la obtenida |
| `ExperimentoBigO.h/.cpp` | Experimento con n = 1 000, 10 000 y 100 000 |
| `main.cpp` | Menu de consola |
| `compilar.bat` | Compila con el g++ de MSYS2 |

## TDA (nombres del contrato)

**PilaEstatica** - atributos privados: `datos` (arreglo), `capacidadMaxima`, `cantidad`.

| Operacion | Comportamiento | Big O |
|---|---|---|
| `push(x)` | Agrega arriba; si esta llena lanza `overflow_error` | O(1) |
| `pop()` | Quita y devuelve el de arriba; si esta vacia lanza `underflow_error` | O(1) |
| `peek()` | Devuelve el de arriba; si esta vacia devuelve un `Carro` vacio | O(1) |
| `estaVacia()`, `estaLlena()`, `tamano()`, `capacidad()` | Consultas | O(1) |
| `mostrar()` | Imprime del tope al fondo | O(n) |
| `contiene(placa)` | Busca sin sacar carros (operacion extra) | O(n) |

Destructor: `delete[] datos`. Constructor de copia y `operator=` hacen copia
profunda (cada copia tiene su propio arreglo).

**PilaEnlazada** - atributos privados: `cima` (puntero al nodo de arriba), `cantidad`.
`Nodo` guarda un `Carro` y el puntero `siguiente` (el nodo de abajo).

| Operacion | Comportamiento | Big O |
|---|---|---|
| `push(x)` | `new Nodo{x, cima}` y la cima pasa a ser el nodo nuevo | O(1) |
| `pop()` | Guarda la cima, la baja a `siguiente`, hace `delete`; vacia lanza `underflow_error` | O(1) |
| `peek()` | Carro de la cima; vacia devuelve un `Carro` vacio | O(1) |
| `estaVacia()`, `tamano()` | Consultas | O(1) |
| `mostrar()`, `contiene(placa)` | Recorren los nodos | O(n) |

Destructor: recorre y libera todos los nodos, O(n). La copia esta prohibida
(`= delete`) para que dos pilas no compartan los mismos nodos.

## Reglas del negocio

- **Estacionar (con la regla):** el primer callejon con espacio que este vacio
  o cuyo carro de arriba salga mas tarde que el nuevo. Si ninguno sirve, el
  carro va al desborde.
- **Estacionar (sin la regla):** el primer callejon con espacio. Solo se usa
  para la comparacion.
- **Retirar:** se busca con `contiene` en que pila esta la placa. En esa pila,
  los carros de encima pasan a una pila auxiliar (+1 movimiento cada uno), se
  saca el carro y se regresan los de la auxiliar (+1 cada uno).

## Archivos de intercambio

El programa busca `datos/` en el directorio actual y luego en `../datos/`.

| Archivo | Quien lo escribe | Formato que acepta / escribe |
|---|---|---|
| `datos/zonas.txt` | Rol 3 | `id\|nombre\|tipo\|capacidad\|ocupados` (solo filas tipo `Callejon`) o un nombre por linea |
| `datos/llegadas.txt` | Rol 1 | `placa;HH:MM` o `placa\|HH:MM` |
| `datos/solicitudes_salida.txt` | Rol 1 | una placa por linea |
| `datos/movimientos.txt` | **Rol 2** | `# tipo\|placa\|hora_salida\|ubicacion\|movimientos` |

Ejemplo de `movimientos.txt`:

```text
# tipo|placa|hora_salida|ubicacion|movimientos
LLEGADA|HAA101|18:00|A1|0
SALIDA|HAA101|18:00|A1|8
TOTAL|-|-|-|12
```

Las lineas vacias y las que comienzan con `#` se ignoran al leer.

## Menu

1. Cargar `zonas.txt` y `llegadas.txt` y estacionar
2. Estacionar un carro (manual)
3. Retirar un carro (manual), mostrando cada movimiento
4. Atender `solicitudes_salida.txt`
5. Mostrar el parqueo (`mostrar()` de cada pila)
6. Comparar con la regla vs sin la regla
7. Programa de pruebas (vacia, llena, un elemento, valor que no existe)
8. Experimento Big O (genera `experimento_bigo.csv`)
9. Escenario completo de la demostracion

## Compilacion

Doble clic en `rol2_cpp_pila\compilar.bat`, o desde la raiz:

```text
g++ -std=c++17 -O2 -static rol2_cpp_pila\main.cpp rol2_cpp_pila\Parqueo.cpp rol2_cpp_pila\PilaEstatica.cpp rol2_cpp_pila\PilaEnlazada.cpp rol2_cpp_pila\Archivos.cpp rol2_cpp_pila\Pruebas.cpp rol2_cpp_pila\ExperimentoBigO.cpp -o rol2_cpp_pila\parqueo.exe
```
