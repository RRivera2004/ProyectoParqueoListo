#include "PilaEstatica.h"

PilaEstatica::PilaEstatica()
    : datos{}, cantidad(0) {
}

// No requiere liberar memoria dinamica: sus datos estan en un arreglo.
PilaEstatica::~PilaEstatica() = default;

bool PilaEstatica::push(const Carro& carro) {
    if (llena()) {
        return false;
    }

    datos[cantidad] = carro;
    ++cantidad;
    return true;
}

bool PilaEstatica::pop(Carro& carro) {
    if (vacia()) {
        return false;
    }

    --cantidad;
    carro = datos[cantidad];
    return true;
}

bool PilaEstatica::top(Carro& carro) const {
    if (vacia()) {
        return false;
    }

    carro = datos[cantidad - 1];
    return true;
}

bool PilaEstatica::vacia() const {
    return cantidad == 0;
}

bool PilaEstatica::llena() const {
    return cantidad == CAPACIDAD;
}

int PilaEstatica::tamano() const {
    return cantidad;
}