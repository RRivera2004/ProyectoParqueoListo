#pragma once

#include "Carro.h"

#include <string>

// Pila que crece con nodos y se usa para la zona de desborde (no tiene limite).
class PilaEnlazada {
public:
    // Inicia la pila sin nodos.
    PilaEnlazada();

    // Borra todos los nodos que sigan guardados al terminar de usar la pila.
    ~PilaEnlazada();

    // Impide copiar la pila para no compartir los mismos nodos por error.
    PilaEnlazada(const PilaEnlazada&) = delete;
    PilaEnlazada& operator=(const PilaEnlazada&) = delete;

    // Crea un nodo nuevo arriba de la pila.
    void push(const Carro& carro);

    // Quita el nodo de arriba y devuelve su carro. Si esta vacia lanza un error.
    Carro pop();

    // Devuelve el carro de arriba sin quitarlo. Si esta vacia devuelve un
    // carro vacio (placa "" y salida 0).
    Carro peek() const;

    // Indica si no hay nodos.
    bool estaVacia() const;

    // Devuelve cuantos nodos hay en la pila.
    int tamano() const;

    // Imprime la pila en consola, del tope al fondo.
    void mostrar() const;

    // Devuelve el mismo texto que imprime mostrar() (se usa en las pruebas).
    std::string aTexto() const;

    // Indica si una placa esta en la pila, sin sacar ningun nodo.
    bool contiene(const std::string& placa) const;

private:
    // Cada nodo guarda un carro y apunta al nodo que queda debajo.
    struct Nodo {
        Carro carro;
        Nodo* siguiente;
    };

    Nodo* cima;     // Nodo de arriba (nullptr si la pila esta vacia).
    int cantidad;   // Numero de carros guardados.
};
