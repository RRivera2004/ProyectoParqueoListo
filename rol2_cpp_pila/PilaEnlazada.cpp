#include "PilaEnlazada.h"

// La pila empieza vacia y no apunta a ningun nodo.
PilaEnlazada::PilaEnlazada()
    : cima(nullptr), cantidad(0) {
}

// Quita y libera cada nodo para no dejar memoria ocupada.
PilaEnlazada::~PilaEnlazada() {
    Carro descartado;

    while (pop(descartado)) {
    }
}

// Crea un nodo y lo conecta antes del que era la cima.
bool PilaEnlazada::push(const Carro& carro) {
    Nodo* nuevo = new Nodo{carro, cima};
    cima = nuevo;
    ++cantidad;
    return true;
}

// Saca el nodo de arriba, devuelve su carro y libera su memoria.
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

// Devuelve una copia del carro de arriba sin quitar el nodo.
bool PilaEnlazada::top(Carro& carro) const {
    if (vacia()) {
        return false;
    }

    carro = cima->carro;
    return true;
}

// No hay carros cuando no existe un nodo en la cima.
bool PilaEnlazada::vacia() const {
    return cima == nullptr;
}

// El contador guarda el total de nodos de la pila.
int PilaEnlazada::tamano() const {
    return cantidad;
}