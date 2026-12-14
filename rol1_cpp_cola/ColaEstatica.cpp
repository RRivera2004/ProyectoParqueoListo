#include "ColaEstatica.h"

#include <iostream>

// Inicializa la cola circular sin elementos.
ColaEstatica::ColaEstatica()
    : frenteIndex(0), finalIndex(-1), contador(0) {}

// No requiere liberar memoria dinamica porque usa un arreglo propio.
ColaEstatica::~ColaEstatica() {}

// Indica si el contador de elementos esta en cero.
bool ColaEstatica::estaVacia() const {
    return contador == 0;
}

// Comprueba si el arreglo alcanzo su capacidad fija.
bool ColaEstatica::estaLlena() const {
    return contador == CAPACIDAD;
}

// Devuelve la cantidad de elementos en la cola.
int ColaEstatica::tamano() const {
    return contador;
}

// Agrega una placa al final del arreglo circular.
bool ColaEstatica::enqueue(const std::string& placa) {
    if (estaLlena()) {
        std::cout << "Error: la cola esta llena.\n";
        return false;
    }

    finalIndex = (finalIndex + 1) % CAPACIDAD;
    arreglo[finalIndex] = placa;
    ++contador;
    return true;
}

// Retira y devuelve la placa ubicada al frente.
bool ColaEstatica::dequeue(std::string& placa) {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }

    placa = arreglo[frenteIndex];
    frenteIndex = (frenteIndex + 1) % CAPACIDAD;
    --contador;

    if (estaVacia()) {
        frenteIndex = 0;
        finalIndex = -1;
    }

    return true;
}

// Consulta la primera placa sin retirarla.
bool ColaEstatica::frente(std::string& placa) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }

    placa = arreglo[frenteIndex];
    return true;
}

// Consulta la ultima placa sin retirarla.
bool ColaEstatica::final(std::string& placa) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }

    placa = arreglo[finalIndex];
    return true;
}

// Imprime las placas respetando el orden de llegada.
void ColaEstatica::mostrar() const {
    if (estaVacia()) {
        std::cout << "La cola esta vacia.\n";
        return;
    }

    int indice = frenteIndex;
    for (int i = 0; i < contador; ++i) {
        std::cout << arreglo[indice] << "\n";
        indice = (indice + 1) % CAPACIDAD;
    }
}
