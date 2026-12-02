#include "ColaEstatica.h"

#include <fstream>
#include <iostream>
#include <string>

int main() {
    ColaEstatica llegada;
    std::ifstream archivo("datos/llegadas.txt");

    if (!archivo.is_open()) {
        archivo.open("../datos/llegadas.txt");
    }

    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir datos/llegadas.txt\n";
        return 1;
    }

    std::string linea;
    std::getline(archivo, linea);

    while (std::getline(archivo, linea)) {
        if (!linea.empty()) {
            llegada.enqueue(linea);
        }
    }
    archivo.close();

    std::cout << "Estado de entrada/salida\n";
    std::cout << "Vehiculos en espera: " << llegada.tamano() << "\n";
    llegada.mostrar();

    std::string atendido;
    if (llegada.dequeue(atendido)) {
        std::cout << "Primer vehiculo atendido: " << atendido << "\n";
    }

    std::cout << "Vehiculos restantes: " << llegada.tamano() << "\n";
    return 0;
}
