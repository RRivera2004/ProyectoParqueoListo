#pragma once

#include "Carro.h"

class PilaEstatica {
public:
    static constexpr int CAPACIDAD = 5;

    PilaEstatica();
    ~PilaEstatica();

    bool push(const Carro& carro);
    bool pop(Carro& carro);
    bool top(Carro& carro) const;

    bool vacia() const;
    bool llena() const;
    int tamano() const;

private:
    Carro datos[CAPACIDAD];
    int cantidad;
};