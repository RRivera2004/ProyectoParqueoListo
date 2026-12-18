#pragma once

#include "Carro.h"

#include <string>

// Pila de carros guardada en un arreglo de capacidad fija.
// La capacidad se decide al crear la pila y ya no cambia (un callejon
// tiene 5 espacios). Si se llena, no acepta mas carros.
class PilaEstatica {
public:
    static const int CAPACIDAD_POR_DEFECTO = 5;  // Espacios de un callejon.

    // Crea una pila vacia con la capacidad indicada (5 si no se indica).
    explicit PilaEstatica(int capacidad = CAPACIDAD_POR_DEFECTO);

    // Libera el arreglo que se pidio con new[].
    ~PilaEstatica();

    // Copia profunda: la copia recibe su propio arreglo, no comparte el original.
    PilaEstatica(const PilaEstatica& otra);
    PilaEstatica& operator=(const PilaEstatica& otra);

    // Agrega un carro arriba. Si la pila esta llena lanza un error.
    void push(const Carro& carro);

    // Quita y devuelve el carro de arriba. Si la pila esta vacia lanza un error.
    Carro pop();

    // Devuelve el carro de arriba sin quitarlo. Si esta vacia devuelve un
    // carro vacio (placa "" y salida 0).
    Carro peek() const;

    // Indica si no hay carros guardados.
    bool estaVacia() const;

    // Indica si ya se ocuparon todos los espacios.
    bool estaLlena() const;

    // Devuelve cuantos carros hay en la pila.
    int tamano() const;

    // Devuelve cuantos carros caben en total.
    int capacidad() const;

    // Imprime la pila en consola, del tope al fondo.
    void mostrar() const;

    // Devuelve el mismo texto que imprime mostrar() (se usa en las pruebas).
    std::string aTexto() const;

    // Indica si una placa esta en la pila, sin sacar ningun carro.
    bool contiene(const std::string& placa) const;

private:
    Carro* datos;         // Arreglo de tamano fijo con los carros.
    int capacidadMaxima;  // Cuantos espacios tiene el arreglo.
    int cantidad;         // Cuantos carros hay; tambien es el siguiente espacio libre.
};
