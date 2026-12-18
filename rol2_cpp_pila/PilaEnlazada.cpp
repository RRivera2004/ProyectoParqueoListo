#include "PilaEnlazada.h"

#include <iostream>
#include <stdexcept>

// La pila empieza vacia y no apunta a ningun nodo.
PilaEnlazada::PilaEnlazada()
    : cima(nullptr), cantidad(0) {
}

// Recorre los nodos y libera cada uno para no dejar memoria ocupada: O(n).
PilaEnlazada::~PilaEnlazada() {
    while (cima != nullptr) {
        Nodo* nodoEliminado = cima;
        cima = cima->siguiente;
        delete nodoEliminado;
    }
}

// Crea un nodo que apunta a la cima actual y lo vuelve la nueva cima: O(1).
void PilaEnlazada::push(const Carro& carro) {
    Nodo* nuevo = new Nodo{carro, cima};
    cima = nuevo;
    ++cantidad;
}

// Saca el nodo de arriba, devuelve su carro y libera su memoria: O(1).
Carro PilaEnlazada::pop() {
    if (estaVacia()) {
        throw std::underflow_error("pop con la pila vacia");
    }

    Nodo* nodoEliminado = cima;          // 1. Guardar el nodo de arriba.
    Carro carro = nodoEliminado->carro;  // 2. Copiar su carro.
    cima = nodoEliminado->siguiente;     // 3. Bajar la cima al siguiente.
    delete nodoEliminado;                // 4. Liberar el nodo viejo.
    --cantidad;
    return carro;
}

// Devuelve una copia del carro de arriba sin quitar el nodo: O(1).
Carro PilaEnlazada::peek() const {
    if (estaVacia()) {
        return Carro{};  // Valor vacio: placa "" y salida 0.
    }

    return cima->carro;
}

// No hay carros cuando no existe un nodo en la cima: O(1).
bool PilaEnlazada::estaVacia() const {
    return cima == nullptr;
}

// El contador guarda el total de nodos: O(1).
int PilaEnlazada::tamano() const {
    return cantidad;
}

// Imprime la pila: O(n).
void PilaEnlazada::mostrar() const {
    std::cout << aTexto() << '\n';
}

// Recorre los nodos desde la cima siguiendo los punteros: O(n).
std::string PilaEnlazada::aTexto() const {
    if (estaVacia()) {
        return "(vacia)";
    }

    std::string texto = "[tope] ";
    for (Nodo* actual = cima; actual != nullptr; actual = actual->siguiente) {
        texto += actual->carro.placa + "(" +
                 horaTexto(actual->carro.salidaMinutos) + ")";
        if (actual->siguiente != nullptr) {
            texto += " > ";
        }
    }
    texto += " [fondo] " + std::to_string(cantidad) + " carro(s)";
    return texto;
}

// Recorre los nodos buscando la placa: O(n).
bool PilaEnlazada::contiene(const std::string& placa) const {
    for (Nodo* actual = cima; actual != nullptr; actual = actual->siguiente) {
        if (actual->carro.placa == placa) {
            return true;
        }
    }
    return false;
}
