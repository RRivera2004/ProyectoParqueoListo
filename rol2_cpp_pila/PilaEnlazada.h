#pragma once

#include "Carro.h"

// Pila que crece con nodos y se usa para la zona de desborde.
class PilaEnlazada {
public:
    // Inicia la pila sin nodos.
    PilaEnlazada();

    // Borra los nodos que sigan guardados al terminar de usar la pila.
    ~PilaEnlazada();

    // Impide copiar la pila para no compartir los mismos nodos por error.
    PilaEnlazada(const PilaEnlazada&) = delete;
    PilaEnlazada& operator=(const PilaEnlazada&) = delete;

    // Crea un nodo nuevo arriba de la pila.
    bool push(const Carro& carro);

    // Quita el nodo de arriba y devuelve el carro que tenia.
    bool pop(Carro& carro);

    // Consulta el carro de arriba sin quitar el nodo.
    bool top(Carro& carro) const;

    // Indica si no hay nodos.
    bool vacia() const;

    // Devuelve cuantos nodos hay en la pila.
    int tamano() const;

private:
    // Cada nodo guarda un carro y apunta al nodo que queda debajo.
    struct Nodo {
        Carro carro;
        Nodo* siguiente;
    };

    Nodo* cima;     // Primer nodo, es decir, el carro de arriba.
    int cantidad;   // Numero de carros guardados.
};