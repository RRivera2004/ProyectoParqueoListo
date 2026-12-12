# Rol 2 - Callejones C++ con pilas

## Responsabilidad

El modulo `rol2_cpp_pila` simula el estacionamiento en callejones con salida
restringida y entrega `datos/movimientos.txt` para los otros roles.

## Estructuras

- Cada callejon usa una `PilaEstatica` de capacidad fija de 5 carros.
- La zona de desborde usa una `PilaEnlazada`, sin capacidad fija.
- Cada carro guarda su placa y su hora estimada de salida como minutos desde
  medianoche.

Al llegar un carro, se elige el primer callejon vacio o cuyo carro superior
tenga una hora de salida posterior. Si ninguno cumple la regla o los callejones
estan llenos, el carro queda en la zona de desborde.

Al retirar un carro que no esta arriba de la pila, los carros que lo bloquean se
trasladan a una pila auxiliar y se devuelven despues de la salida. Cada
traslado de un carro cuenta como un movimiento.

## Archivos de entrada y salida

El programa busca la carpeta `datos` en el directorio actual y luego en el
directorio padre, de modo que puede ejecutarse desde la raiz del proyecto o
desde `rol2_cpp_pila`.

- `datos/zonas.txt`: acepta nombres simples, uno por linea, y el formato
  compartido `id|nombre|tipo|capacidad|ocupados`. En el formato compartido solo
  se crean pilas para las filas cuyo tipo sea `Callejon`; la capacidad del rol
  es fija y no se toma del campo de capacidad.
- `datos/llegadas.txt`: una llegada por linea con formato `placa;HH:MM`.
- `datos/solicitudes_salida.txt`: una placa por linea.
- `datos/movimientos.txt`: resultado de cada llegada y salida, movimientos por
  solicitud y total acumulado.

Las lineas vacias y las que comienzan con `#` se ignoran.

## Compilacion y ejecucion

Desde la raiz del proyecto, con un compilador C++14:

```text
g++ -std=c++14 rol2_cpp_pila\main.cpp rol2_cpp_pila\PilaEstatica.cpp rol2_cpp_pila\PilaEnlazada.cpp -o rol2_cpp_pila\parqueo.exe
rol2_cpp_pila\parqueo.exe
```

El programa ejecuta primero pruebas de casos limite para las pilas, el
desborde, el retiro con movimientos auxiliares y la lectura del formato
compartido de zonas.
