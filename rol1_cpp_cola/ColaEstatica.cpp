#include "ColaEstatica.h"

#include <iostream>

ColaEstatica::ColaEstatica()
    : frenteIndex(0), finalIndex(-1), contador(0) {}

ColaEstatica::~ColaEstatica() {}

bool ColaEstatica::estaVacia() const {
    return contador == 0;
}

bool ColaEstatica::estaLlena() const {
    return contador == CAPACIDAD;
}

int ColaEstatica::tamano() const {
    return contador;
}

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

bool ColaEstatica::frente(std::string& placa) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }

    placa = arreglo[frenteIndex];
    return true;
}

bool ColaEstatica::final(std::string& placa) const {
    if (estaVacia()) {
        std::cout << "Error: la cola esta vacia.\n";
        return false;
    }

    placa = arreglo[finalIndex];
    return true;
}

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
