#pragma once

#include <string>

class ColaEnlazada {
private:
    struct Nodo {
        std::string dato;
        Nodo* siguiente;

        explicit Nodo(const std::string& valor);
    };

public:
    ColaEnlazada();
    ~ColaEnlazada();

    bool estaVacia() const;
    int tamano() const;
    bool enqueue(const std::string& valor);
    bool dequeue(std::string& valor);
    bool frente(std::string& valor) const;
    bool final(std::string& valor) const;
    void mostrar() const;

private:
    Nodo* primerNodo;
    Nodo* ultimoNodo;
    int contador;
};
