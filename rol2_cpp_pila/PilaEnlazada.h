#pragma once

#include "Carro.h"

class PilaEnlazada {
public:
    PilaEnlazada();
    ~PilaEnlazada();

    // Evita copias superficiales que dejarian punteros duplicados.
    PilaEnlazada(const PilaEnlazada&) = delete;
    PilaEnlazada& operator=(const PilaEnlazada&) = delete;

    bool push(const Carro& carro);
    bool pop(Carro& carro);
    bool top(Carro& carro) const;

    bool vacia() const;
    int tamano() const;

private:
    struct Nodo {
        Carro carro;
        Nodo* siguiente;
    };

    Nodo* cima;
    int cantidad;
};