#include "ColaEnlazada.h"

#include <iostream>

ColaEnlazada::Nodo::Nodo(const std::string& valor)
    : dato(valor), siguiente(nullptr) {}

ColaEnlazada::ColaEnlazada()
    : primerNodo(nullptr), ultimoNodo(nullptr), contador(0) {}

ColaEnlazada::~ColaEnlazada() {
    while (!estaVacia()) {
        std::string valor;
        dequeue(valor);
    }
}

bool ColaEnlazada::estaVacia() const {
    return primerNodo == nullptr;
}

int ColaEnlazada::tamano() const {
    return contador;
}

bool ColaEnlazada::enqueue(const std::string& valor) {
    Nodo* nuevoNodo = new Nodo(valor);
    if (estaVacia()) {
        primerNodo = nuevoNodo;
        ultimoNodo = nuevoNodo;
    } else {
        ultimoNodo->siguiente = nuevoNodo;
        ultimoNodo = nuevoNodo;
    }
    ++contador;
    return true;
}

bool ColaEnlazada::dequeue(std::string& valor) {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }

    Nodo* nodoEliminado = primerNodo;
    valor = nodoEliminado->dato;
    primerNodo = primerNodo->siguiente;
    delete nodoEliminado;
    --contador;

    if (estaVacia()) {
        ultimoNodo = nullptr;
    }

    return true;
}

bool ColaEnlazada::frente(std::string& valor) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }
    valor = primerNodo->dato;
    return true;
}

bool ColaEnlazada::final(std::string& valor) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }
    valor = ultimoNodo->dato;
    return true;
}

void ColaEnlazada::mostrar() const {
    if (estaVacia()) {
        std::cout << "La cola esta vacia.\n";
        return;
    }

    const Nodo* actual = primerNodo;
    while (actual != nullptr) {
        std::cout << actual->dato << "\n";
        actual = actual->siguiente;
    }
}
