#include "PilaEnlazada.h"

PilaEnlazada::PilaEnlazada()
    : cima(nullptr), cantidad(0) {
}

// Libera todos los nodos reservados por push.
PilaEnlazada::~PilaEnlazada() {
    Carro descartado;

    while (pop(descartado)) {
    }
}

bool PilaEnlazada::push(const Carro& carro) {
    Nodo* nuevo = new Nodo{carro, cima};
    cima = nuevo;
    ++cantidad;
    return true;
}

bool PilaEnlazada::pop(Carro& carro) {
    if (vacia()) {
        return false;
    }

    Nodo* nodoEliminado = cima;
    carro = nodoEliminado->carro;
    cima = nodoEliminado->siguiente;

    delete nodoEliminado;
    --cantidad;
    return true;
}

bool PilaEnlazada::top(Carro& carro) const {
    if (vacia()) {
        return false;
    }

    carro = cima->carro;
    return true;
}

bool PilaEnlazada::vacia() const {
    return cima == nullptr;
}

int PilaEnlazada::tamano() const {
    return cantidad;
}