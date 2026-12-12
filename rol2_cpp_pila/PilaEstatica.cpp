#include "PilaEstatica.h"

// Al comenzar, el arreglo queda limpio y no hay carros en la pila.
PilaEstatica::PilaEstatica()
    : datos{}, cantidad(0) {
}

// No requiere liberar memoria dinamica porque usa un arreglo propio.
PilaEstatica::~PilaEstatica() = default;

// Guarda el nuevo carro en el siguiente espacio libre del arreglo.
bool PilaEstatica::push(const Carro& carro) {
    if (llena()) {
        return false;
    }

    datos[cantidad] = carro;
    ++cantidad;
    return true;
}

// Quita el ultimo carro agregado, que es el que esta arriba de la pila.
bool PilaEstatica::pop(Carro& carro) {
    if (vacia()) {
        return false;
    }

    --cantidad;
    carro = datos[cantidad];
    return true;
}

// Consulta el carro de arriba sin cambiar la pila.
bool PilaEstatica::top(Carro& carro) const {
    if (vacia()) {
        return false;
    }

    carro = datos[cantidad - 1];
    return true;
}

// Una pila esta vacia cuando su contador esta en cero.
bool PilaEstatica::vacia() const {
    return cantidad == 0;
}

// Una pila esta llena cuando ya tiene cinco carros.
bool PilaEstatica::llena() const {
    return cantidad == CAPACIDAD;
}

// El contador tambien indica el numero de carros guardados.
int PilaEstatica::tamano() const {
    return cantidad;
}