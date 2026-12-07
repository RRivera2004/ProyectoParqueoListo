#pragma once

#include <string>

class ColaEstatica {
public:
    static const int CAPACIDAD = 100;

    ColaEstatica();
    ~ColaEstatica();

    bool estaVacia() const;
    bool estaLlena() const;
    int tamano() const;

    bool enqueue(const std::string& placa);
    bool dequeue(std::string& placa);
    bool frente(std::string& placa) const;
    bool final(std::string& placa) const;
    void mostrar() const;

private:
    std::string arreglo[CAPACIDAD];
    int frenteIndex;
    int finalIndex;
    int contador;
};
