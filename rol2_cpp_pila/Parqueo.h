#pragma once

#include "Carro.h"
#include "PilaEnlazada.h"
#include "PilaEstatica.h"

#include <string>
#include <vector>

// El parqueo completo: un arreglo de callejones (cada uno una PilaEstatica)
// y una zona de desborde en la calle (PilaEnlazada sin limite).
class Parqueo {
public:
    // Crea un parqueo sin callejones. usarRegla indica si se estaciona con la
    // regla de la hora de salida (true) o en el primer callejon con espacio (false).
    explicit Parqueo(bool usarRegla = true);

    // Borra todo y crea un callejon vacio por cada nombre recibido.
    void reiniciar(const std::vector<std::string>& nombresCallejones,
                   int capacidadCallejon = PilaEstatica::CAPACIDAD_POR_DEFECTO);

    // Estaciona el carro y devuelve el nombre del lugar donde quedo
    // (nombre del callejon o "Desborde").
    std::string estacionar(const Carro& carro);

    // Retira la placa. Devuelve false si no esta en el parqueo.
    // En ubicacion deja donde estaba, en carroRetirado sus datos, y en
    // movimientosRetiro cuantos carros hubo que mover para sacarlo.
    // Si pasos no es nullptr, ahi se anota cada movimiento en texto.
    bool retirar(const std::string& placa, std::string& ubicacion,
                 Carro& carroRetirado, int& movimientosRetiro,
                 std::vector<std::string>* pasos = nullptr);

    // Total de movimientos acumulados desde que se reinicio el parqueo.
    int totalMovimientos() const;

    // Cuantos carros hay en la zona de desborde.
    int cantidadDesborde() const;

    // Cuantos callejones tiene el parqueo.
    int cantidadCallejones() const;

    // Indica si una placa ya esta estacionada en algun lugar.
    bool contiene(const std::string& placa) const;

    // Imprime cada callejon y la zona de desborde.
    void mostrar() const;

private:
    // Une el nombre de una zona con la pila de carros que le corresponde.
    struct Callejon {
        std::string nombre;
        PilaEstatica carros;
    };

    // Saca la placa de un callejon usando una pila auxiliar; devuelve los movimientos.
    static int sacarDeCallejon(PilaEstatica& pila, const std::string& nombre,
                               const std::string& placa, Carro& carroRetirado,
                               std::vector<std::string>* pasos);

    // Saca la placa del desborde usando una pila auxiliar; devuelve los movimientos.
    static int sacarDeDesborde(PilaEnlazada& pila, const std::string& placa,
                               Carro& carroRetirado,
                               std::vector<std::string>* pasos);

    std::vector<Callejon> callejones;  // El arreglo de pilas del parqueo.
    PilaEnlazada desborde;             // Zona en la calle, sin capacidad fija.
    bool usarRegla;                    // true = regla de la hora de salida.
    int movimientos;                   // Carros apartados o devueltos.
};
