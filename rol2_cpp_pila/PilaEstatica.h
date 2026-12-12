#pragma once

#include "Carro.h"

// Pila de carros que guarda sus datos en un arreglo de tamano fijo.
class PilaEstatica {
public:
    static constexpr int CAPACIDAD = 5;  // Maximo de carros por callejon.

    // Crea una pila vacia.
    PilaEstatica();

    // No hay memoria dinamica que liberar en esta pila.
    ~PilaEstatica();

    // Agrega un carro arriba; devuelve false si la pila esta llena.
    bool push(const Carro& carro);

    // Quita el carro de arriba y lo guarda en carro; false si esta vacia.
    bool pop(Carro& carro);

    // Copia el carro de arriba sin quitarlo; false si esta vacia.
    bool top(Carro& carro) const;

    // Indica si no hay carros guardados.
    bool vacia() const;

    // Indica si ya se ocuparon los espacios disponibles.
    bool llena() const;

    // Devuelve cuantos carros hay en la pila.
    int tamano() const;

private:
    Carro datos[CAPACIDAD];  // Arreglo que contiene los carros.
    int cantidad;            // Posicion siguiente y cantidad de carros.
};