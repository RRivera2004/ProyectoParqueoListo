#include "ExperimentoBigO.h"

#include "PilaEnlazada.h"
#include "PilaEstatica.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

using Reloj = std::chrono::steady_clock;

// Nanosegundos transcurridos desde inicio.
double nanosDesde(Reloj::time_point inicio) {
    return std::chrono::duration<double, std::nano>(Reloj::now() - inicio).count();
}

struct Medicion {
    int n;
    double pushPorOperacion;   // ns por cada push (promedio de n push).
    double popPorOperacion;    // ns por cada pop (promedio de n pop).
    double contieneUnaVez;     // ns de UNA busqueda de una placa que no existe.
};

const int REPETICIONES = 5;  // Se repite cada medicion y se toma el promedio.

// Mide una estructura. Pila puede ser PilaEstatica o PilaEnlazada.
// crearPila recibe n y devuelve una pila nueva donde quepan n carros.
template <typename Pila, typename Crear>
Medicion medir(int n, const std::vector<Carro>& carros, Crear crearPila) {
    double totalPush = 0;
    double totalPop = 0;
    double totalContiene = 0;
    volatile bool encontrado = false;  // Evita que el compilador borre la busqueda.

    for (int r = 0; r < REPETICIONES; ++r) {
        Pila* pila = crearPila(n);

        Reloj::time_point inicio = Reloj::now();
        for (int i = 0; i < n; ++i) {
            pila->push(carros[i]);
        }
        totalPush += nanosDesde(inicio);

        // contiene con una placa que no existe recorre los n carros: peor caso.
        inicio = Reloj::now();
        encontrado = pila->contiene("NO-EXISTE");
        totalContiene += nanosDesde(inicio);

        inicio = Reloj::now();
        for (int i = 0; i < n; ++i) {
            pila->pop();
        }
        totalPop += nanosDesde(inicio);

        delete pila;
    }
    (void)encontrado;

    return Medicion{n,
                    totalPush / REPETICIONES / n,
                    totalPop / REPETICIONES / n,
                    totalContiene / REPETICIONES};
}

// Dibuja una barra proporcional al valor (maximo 50 caracteres).
std::string barra(double valor, double maximo) {
    const int largo = maximo > 0 ? static_cast<int>(valor / maximo * 50 + 0.5) : 0;
    return std::string(largo < 1 ? 1 : largo, '#');
}

void imprimirTabla(const std::string& nombre, const std::vector<Medicion>& datos) {
    std::cout << "\n" << nombre << "\n"
              << "  " << std::setw(9) << "n"
              << " | " << std::setw(16) << "push c/u (ns)"
              << " | " << std::setw(16) << "pop c/u (ns)"
              << " | " << std::setw(22) << "contiene 1 vez (us)" << '\n'
              << "  " << std::string(72, '-') << '\n';

    for (const Medicion& m : datos) {
        std::cout << "  " << std::setw(9) << m.n << std::fixed << std::setprecision(2)
                  << " | " << std::setw(16) << m.pushPorOperacion
                  << " | " << std::setw(16) << m.popPorOperacion
                  << " | " << std::setw(22) << m.contieneUnaVez / 1000.0 << '\n';
    }
}

void imprimirGrafica(const std::string& nombre, const std::vector<Medicion>& datos) {
    double maxContiene = 0;
    double maxPush = 0;
    for (const Medicion& m : datos) {
        if (m.contieneUnaVez > maxContiene) maxContiene = m.contieneUnaVez;
        if (m.pushPorOperacion > maxPush) maxPush = m.pushPorOperacion;
    }

    std::cout << "\n  Grafica " << nombre << " - contiene() [O(n): crece con n]\n";
    for (const Medicion& m : datos) {
        std::cout << "  n=" << std::setw(7) << m.n << " | "
                  << barra(m.contieneUnaVez, maxContiene) << '\n';
    }
    std::cout << "  Grafica " << nombre << " - push() por operacion [O(1): casi igual]\n";
    for (const Medicion& m : datos) {
        std::cout << "  n=" << std::setw(7) << m.n << " | "
                  << barra(m.pushPorOperacion, maxPush) << '\n';
    }
}

}  // namespace

void ejecutarExperimentoBigO(const std::string& archivoCsv) {
    const int tamanos[] = {1000, 10000, 100000};
    const int mayor = 100000;

    // Los carros se crean antes de medir para no contar ese tiempo.
    std::vector<Carro> carros;
    carros.reserve(mayor);
    for (int i = 0; i < mayor; ++i) {
        carros.push_back(Carro{"P" + std::to_string(i), i % 1440});
    }

    std::vector<Medicion> estatica;
    std::vector<Medicion> enlazada;

    std::cout << "\nMidiendo (cada valor es el promedio de " << REPETICIONES
              << " repeticiones)...\n";
    for (int n : tamanos) {
        estatica.push_back(medir<PilaEstatica>(
            n, carros, [](int cap) { return new PilaEstatica(cap); }));
        enlazada.push_back(medir<PilaEnlazada>(
            n, carros, [](int) { return new PilaEnlazada(); }));
    }

    imprimirTabla("PilaEstatica", estatica);
    imprimirTabla("PilaEnlazada", enlazada);
    imprimirGrafica("PilaEstatica", estatica);
    imprimirGrafica("PilaEnlazada", enlazada);

    std::cout << "\nComo leer el resultado:\n"
              << "  - push y pop: el tiempo POR OPERACION se mantiene casi igual aunque n\n"
              << "    crezca 100 veces -> O(1). Solo tocan el tope (cantidad o cima).\n"
              << "  - contiene: el tiempo de UNA busqueda crece mas o menos 10 veces cada\n"
              << "    vez que n crece 10 veces -> O(n). Debe revisar todos los carros.\n"
              << "  - La estatica suele ser mas rapida en push porque no pide memoria con\n"
              << "    new en cada operacion; la enlazada hace un new por nodo.\n";

    std::ofstream csv(archivoCsv);
    if (!csv) {
        std::cout << "\nNo se pudo escribir " << archivoCsv << '\n';
        return;
    }

    csv << "estructura,n,push_ns_por_op,pop_ns_por_op,contiene_ns_una_vez\n";
    for (const Medicion& m : estatica) {
        csv << "PilaEstatica," << m.n << ',' << m.pushPorOperacion << ','
            << m.popPorOperacion << ',' << m.contieneUnaVez << '\n';
    }
    for (const Medicion& m : enlazada) {
        csv << "PilaEnlazada," << m.n << ',' << m.pushPorOperacion << ','
            << m.popPorOperacion << ',' << m.contieneUnaVez << '\n';
    }
    std::cout << "\nDatos guardados en " << archivoCsv
              << " (se puede abrir en Excel para hacer la grafica del informe).\n";
}
