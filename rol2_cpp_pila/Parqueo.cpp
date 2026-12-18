#include "Parqueo.h"

#include <iostream>

namespace {

// Agrega un paso a la lista solo si quien llamo pidio ver los pasos.
void anotar(std::vector<std::string>* pasos, const std::string& texto) {
    if (pasos != nullptr) {
        pasos->push_back(texto);
    }
}

}  // namespace

Parqueo::Parqueo(bool usarRegla)
    : usarRegla(usarRegla), movimientos(0) {
}

// Vacia el desborde, quita los callejones viejos y crea los nuevos vacios.
void Parqueo::reiniciar(const std::vector<std::string>& nombresCallejones,
                        int capacidadCallejon) {
    callejones.clear();
    while (!desborde.estaVacia()) {
        desborde.pop();
    }
    movimientos = 0;

    for (const std::string& nombre : nombresCallejones) {
        callejones.push_back(Callejon{nombre, PilaEstatica(capacidadCallejon)});
    }
}

// CON regla: el primer callejon vacio, o cuyo carro de arriba sale MAS TARDE
// que el nuevo (asi el que sale primero queda arriba). Debe tener espacio.
// SIN regla: el primer callejon que tenga espacio, sin mirar horas.
// Si ningun callejon sirve, el carro va a la zona de desborde.
std::string Parqueo::estacionar(const Carro& carro) {
    for (Callejon& callejon : callejones) {
        if (callejon.carros.estaLlena()) {
            continue;  // Sin espacio, se revisa el siguiente callejon.
        }

        bool puedeUsarse = true;
        if (usarRegla && !callejon.carros.estaVacia()) {
            const Carro carroSuperior = callejon.carros.peek();
            puedeUsarse = carroSuperior.salidaMinutos > carro.salidaMinutos;
        }

        if (puedeUsarse) {
            callejon.carros.push(carro);
            return callejon.nombre;
        }
    }

    desborde.push(carro);
    return "Desborde";
}

// Primero se averigua en que pila esta la placa (con contiene, sin mover
// carros). Solo en esa pila se hace el procedimiento con la pila auxiliar,
// asi no se cuentan movimientos de callejones donde el carro no estaba.
bool Parqueo::retirar(const std::string& placa, std::string& ubicacion,
                      Carro& carroRetirado, int& movimientosRetiro,
                      std::vector<std::string>* pasos) {
    movimientosRetiro = 0;

    for (Callejon& callejon : callejones) {
        if (callejon.carros.contiene(placa)) {
            movimientosRetiro = sacarDeCallejon(callejon.carros, callejon.nombre,
                                                placa, carroRetirado, pasos);
            movimientos += movimientosRetiro;
            ubicacion = callejon.nombre;
            return true;
        }
    }

    if (desborde.contiene(placa)) {
        movimientosRetiro = sacarDeDesborde(desborde, placa, carroRetirado, pasos);
        movimientos += movimientosRetiro;
        ubicacion = "Desborde";
        return true;
    }

    ubicacion = "";
    return false;
}

// 1. Mientras el de arriba no sea el buscado, pasarlo a la auxiliar (+1).
// 2. Sacar el carro buscado (no cuenta como movimiento: es el que se va).
// 3. Devolver los de la auxiliar al callejon (+1 cada uno). Como la auxiliar
//    tambien es pila, quedan en el mismo orden que tenian.
int Parqueo::sacarDeCallejon(PilaEstatica& pila, const std::string& nombre,
                             const std::string& placa, Carro& carroRetirado,
                             std::vector<std::string>* pasos) {
    PilaEstatica auxiliar(pila.capacidad());
    int movidos = 0;

    while (pila.peek().placa != placa) {
        const Carro estorbo = pila.pop();
        auxiliar.push(estorbo);
        ++movidos;
        anotar(pasos, std::to_string(movidos) + ". Mover " + estorbo.placa +
                          " de " + nombre + " a la pila auxiliar");
    }

    carroRetirado = pila.pop();
    anotar(pasos, "   Sacar " + carroRetirado.placa + " de " + nombre +
                      " y llevarlo a la puerta");

    while (!auxiliar.estaVacia()) {
        const Carro regresa = auxiliar.pop();
        pila.push(regresa);
        ++movidos;
        anotar(pasos, std::to_string(movidos) + ". Regresar " + regresa.placa +
                          " de la pila auxiliar a " + nombre);
    }

    return movidos;
}

// Mismo procedimiento, pero en el desborde la auxiliar es una PilaEnlazada
// porque el desborde no tiene limite de carros.
int Parqueo::sacarDeDesborde(PilaEnlazada& pila, const std::string& placa,
                             Carro& carroRetirado,
                             std::vector<std::string>* pasos) {
    PilaEnlazada auxiliar;
    int movidos = 0;

    while (pila.peek().placa != placa) {
        const Carro estorbo = pila.pop();
        auxiliar.push(estorbo);
        ++movidos;
        anotar(pasos, std::to_string(movidos) + ". Mover " + estorbo.placa +
                          " del desborde a la pila auxiliar");
    }

    carroRetirado = pila.pop();
    anotar(pasos, "   Sacar " + carroRetirado.placa +
                      " del desborde y llevarlo a la puerta");

    while (!auxiliar.estaVacia()) {
        const Carro regresa = auxiliar.pop();
        pila.push(regresa);
        ++movidos;
        anotar(pasos, std::to_string(movidos) + ". Regresar " + regresa.placa +
                          " de la pila auxiliar al desborde");
    }

    return movidos;
}

int Parqueo::totalMovimientos() const {
    return movimientos;
}

int Parqueo::cantidadDesborde() const {
    return desborde.tamano();
}

int Parqueo::cantidadCallejones() const {
    return static_cast<int>(callejones.size());
}

bool Parqueo::contiene(const std::string& placa) const {
    for (const Callejon& callejon : callejones) {
        if (callejon.carros.contiene(placa)) {
            return true;
        }
    }
    return desborde.contiene(placa);
}

void Parqueo::mostrar() const {
    if (callejones.empty()) {
        std::cout << "  (el parqueo no tiene callejones cargados)\n";
        return;
    }

    for (const Callejon& callejon : callejones) {
        std::cout << "  " << callejon.nombre << ": ";
        callejon.carros.mostrar();
    }
    std::cout << "  Desborde: ";
    desborde.mostrar();
    std::cout << "  Movimientos acumulados: " << movimientos << '\n';
}
