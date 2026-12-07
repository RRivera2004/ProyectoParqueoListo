#include "ColaEstatica.h"
#include "ColaEnlazada.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <string>

namespace {

std::string buscarArchivo(const std::string& nombre) {
    const std::string rutas[] = {
        nombre,
        "datos/" + nombre,
        "../datos/" + nombre
    };

    for (const std::string& ruta : rutas) {
        std::ifstream archivo(ruta);
        if (archivo.is_open()) {
            return ruta;
        }
    }

    return "datos/" + nombre;
}

bool extraerPlaca(const std::string& linea, std::string& placa) {
    if (linea.empty()) {
        return false;
    }

    const std::size_t separador = linea.find(';');
    placa = separador == std::string::npos ? linea : linea.substr(0, separador);
    return !placa.empty();
}

void cargarLlegadas(ColaEstatica& colaEstatica,
                    ColaEnlazada& colaEnlazada) {
    const std::string ruta = buscarArchivo("llegadas.txt");
    std::ifstream archivo(ruta);

    if (!archivo.is_open()) {
        std::cout << "No se pudo abrir datos/llegadas.txt\n";
        return;
    }

    std::string linea;
    int registros = 0;
    while (std::getline(archivo, linea)) {
        std::string placa;
        if (extraerPlaca(linea, placa)) {
            colaEstatica.enqueue(placa);
            colaEnlazada.enqueue(placa);
            ++registros;
        }
    }

    std::cout << "Se cargaron " << registros
              << " registros desde " << ruta << ".\n";
}

void mostrarMenu() {
    std::cout << "\n=== ROLE 1: ENTRADA Y SALIDA ===\n";
    std::cout << "1. Cargar datos de llegadas\n";
    std::cout << "2. Registrar una llegada\n";
    std::cout << "3. Atender la siguiente llegada\n";
    std::cout << "4. Consultar frente y final\n";
    std::cout << "5. Mostrar cola estatica\n";
    std::cout << "6. Mostrar cola enlazada\n";
    std::cout << "7. Probar casos limite\n";
    std::cout << "8. Limpiar pantalla\n";
    std::cout << "0. Salir\n";
    std::cout << "Seleccione una opcion: ";
}

void probarCasosLimite() {
    std::cout << "\nPrueba de cola estatica:\n";
    ColaEstatica estatica;
    std::string placa;

    estatica.dequeue(placa);
    estatica.frente(placa);

    for (int i = 1; i <= estatica.CAPACIDAD; ++i) {
        estatica.enqueue("TEST-" + std::to_string(i));
    }
    estatica.enqueue("EXTRA");

    while (!estatica.estaVacia()) {
        estatica.dequeue(placa);
    }
    estatica.dequeue(placa);

    std::cout << "\nPrueba de cola enlazada:\n";
    ColaEnlazada enlazada;
    enlazada.dequeue(placa);
    enlazada.enqueue("PRIMERA");
    enlazada.enqueue("SEGUNDA");

    std::string frente;
    std::string final;
    enlazada.frente(frente);
    enlazada.final(final);
    std::cout << "Frente: " << frente << ", final: " << final << "\n";
    enlazada.mostrar();

    enlazada.dequeue(placa);
    enlazada.dequeue(placa);
    enlazada.dequeue(placa);
}

}

int main() {
    ColaEstatica colaEstatica;
    ColaEnlazada colaEnlazada;
    bool datosCargados = false;
    int opcion = -1;

    do {
        mostrarMenu();

        if (!(std::cin >> opcion)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Opcion invalida.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (opcion == 1) {
            cargarLlegadas(colaEstatica, colaEnlazada);
            datosCargados = true;
        } else if (opcion == 2) {
            std::string placa;
            std::cout << "Ingrese la placa: ";
            std::getline(std::cin, placa);

            if (placa.empty()) {
                std::cout << "La placa no puede estar vacia.\n";
            } else if (colaEstatica.enqueue(placa) &&
                       colaEnlazada.enqueue(placa)) {
                std::cout << "Llegada registrada: " << placa << "\n";
            }
        } else if (opcion == 3) {
            std::string atendidoEstatico;
            std::string atendidoEnlazado;

            if (colaEstatica.dequeue(atendidoEstatico) &&
                colaEnlazada.dequeue(atendidoEnlazado)) {
                std::cout << "Vehiculo atendido: " << atendidoEstatico << "\n";
            }
        } else if (opcion == 4) {
            std::string frente;
            std::string final;

            if (colaEstatica.frente(frente) &&
                colaEstatica.final(final)) {
                std::cout << "Frente: " << frente
                          << ", final: " << final << "\n";
            }
        } else if (opcion == 5) {
            colaEstatica.mostrar();
        } else if (opcion == 6) {
            colaEnlazada.mostrar();
        } else if (opcion == 7) {
            probarCasosLimite();
        } else if (opcion == 8) {
            system("cls");
        } else if (opcion == 0) {
            std::cout << "Saliendo del programa...\n";
        } else {
            std::cout << "Opcion no valida.\n";
        }

        if (datosCargados && opcion >= 1 && opcion <= 6) {
            std::cout << "Vehiculos en cola estatica: "
                      << colaEstatica.tamano() << "\n";
        }
    } while (opcion != 0);

    return 0;
}
