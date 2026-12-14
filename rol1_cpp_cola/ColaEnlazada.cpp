#include "ColaEnlazada.h"

#include <iostream>

// Crea un nodo con el dato y sin sucesor.
ColaEnlazada::Nodo::Nodo(const std::string& valor)
    : dato(valor), siguiente(nullptr) {}

// Inicializa una cola sin nodos.
ColaEnlazada::ColaEnlazada()
    : primerNodo(nullptr), ultimoNodo(nullptr), contador(0) {}

// Libera todos los nodos pendientes antes de destruir la cola.
ColaEnlazada::~ColaEnlazada() {
    while (!estaVacia()) {
        std::string valor;
        dequeue(valor);
    }
}

// Indica si la cola no contiene nodos.
bool ColaEnlazada::estaVacia() const {
    return primerNodo == nullptr;
}

// Devuelve la cantidad de nodos almacenados.
int ColaEnlazada::tamano() const {
    return contador;
}

// Agrega un nodo despues del ultimo elemento actual.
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

// Retira el primer nodo y devuelve su dato.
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

// Consulta el dato del primer nodo sin retirarlo.
bool ColaEnlazada::frente(std::string& valor) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }
    valor = primerNodo->dato;
    return true;
}

// Consulta el dato del ultimo nodo sin retirarlo.
bool ColaEnlazada::final(std::string& valor) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }
    valor = ultimoNodo->dato;
    return true;
}

// Recorre e imprime los nodos desde el primero hasta el ultimo.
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
