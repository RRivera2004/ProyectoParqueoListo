#include "PilaEstatica.h"

#include <iostream>
#include <stdexcept>

// Pide el arreglo con la capacidad indicada y deja la pila vacia.
PilaEstatica::PilaEstatica(int capacidad)
    : datos(nullptr), capacidadMaxima(capacidad), cantidad(0) {
    if (capacidad <= 0) {
        throw std::invalid_argument("La capacidad debe ser mayor que cero");
    }
    datos = new Carro[capacidadMaxima];
}

// Devuelve al sistema la memoria del arreglo.
PilaEstatica::~PilaEstatica() {
    delete[] datos;
}

// Crea un arreglo nuevo y copia uno por uno los carros de la otra pila.
PilaEstatica::PilaEstatica(const PilaEstatica& otra)
    : datos(new Carro[otra.capacidadMaxima]),
      capacidadMaxima(otra.capacidadMaxima),
      cantidad(otra.cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        datos[i] = otra.datos[i];
    }
}

// Reemplaza el contenido de esta pila por una copia de la otra.
PilaEstatica& PilaEstatica::operator=(const PilaEstatica& otra) {
    if (this == &otra) {
        return *this;  // Asignarse a si misma no cambia nada.
    }

    Carro* nuevos = new Carro[otra.capacidadMaxima];
    for (int i = 0; i < otra.cantidad; ++i) {
        nuevos[i] = otra.datos[i];
    }

    delete[] datos;  // Se libera el arreglo viejo antes de usar el nuevo.
    datos = nuevos;
    capacidadMaxima = otra.capacidadMaxima;
    cantidad = otra.cantidad;
    return *this;
}

// Guarda el carro en el siguiente espacio libre: O(1).
void PilaEstatica::push(const Carro& carro) {
    if (estaLlena()) {
        throw std::overflow_error("push con la pila estatica llena");
    }

    datos[cantidad] = carro;
    ++cantidad;
}

// Baja el contador y devuelve el carro que estaba arriba: O(1).
Carro PilaEstatica::pop() {
    if (estaVacia()) {
        throw std::underflow_error("pop con la pila vacia");
    }

    --cantidad;
    return datos[cantidad];
}

// El carro de arriba esta en la posicion cantidad - 1: O(1).
Carro PilaEstatica::peek() const {
    if (estaVacia()) {
        return Carro{};  // Valor vacio: placa "" y salida 0.
    }

    return datos[cantidad - 1];
}

// Vacia cuando el contador esta en cero: O(1).
bool PilaEstatica::estaVacia() const {
    return cantidad == 0;
}

// Llena cuando el contador alcanzo la capacidad: O(1).
bool PilaEstatica::estaLlena() const {
    return cantidad == capacidadMaxima;
}

// El contador es el numero de carros: O(1).
int PilaEstatica::tamano() const {
    return cantidad;
}

// Espacios totales del arreglo: O(1).
int PilaEstatica::capacidad() const {
    return capacidadMaxima;
}

// Imprime la pila: O(n).
void PilaEstatica::mostrar() const {
    std::cout << aTexto() << '\n';
}

// Recorre el arreglo desde el tope (cantidad - 1) hasta el fondo (0): O(n).
std::string PilaEstatica::aTexto() const {
    if (estaVacia()) {
        return "(vacia) 0/" + std::to_string(capacidadMaxima);
    }

    std::string texto = "[tope] ";
    for (int i = cantidad - 1; i >= 0; --i) {
        texto += datos[i].placa + "(" + horaTexto(datos[i].salidaMinutos) + ")";
        if (i > 0) {
            texto += " > ";
        }
    }
    texto += " [fondo] " + std::to_string(cantidad) + "/" +
             std::to_string(capacidadMaxima);
    return texto;
}

// Revisa las posiciones ocupadas buscando la placa: O(n).
bool PilaEstatica::contiene(const std::string& placa) const {
    for (int i = 0; i < cantidad; ++i) {
        if (datos[i].placa == placa) {
            return true;
        }
    }
    return false;
}
