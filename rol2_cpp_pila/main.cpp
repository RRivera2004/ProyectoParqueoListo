#include "Carro.h"
#include "PilaEnlazada.h"
#include "PilaEstatica.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Callejon {
    std::string nombre;
    PilaEstatica carros;
};

class Parqueo {
public:
    explicit Parqueo(const std::vector<std::string>& nombresZonas)
        : movimientos(0) {
        for (const std::string& nombre : nombresZonas) {
            callejones.push_back(Callejon{nombre, PilaEstatica{}});
        }
    }

    // Busca un callejon disponible o estaciona el carro en el desborde.
    bool estacionar(const Carro& carro, std::string& resultado) {
        for (Callejon& callejon : callejones) {
            Carro carroSuperior;

            bool puedeUsarse = callejon.carros.vacia();

            if (!puedeUsarse && callejon.carros.top(carroSuperior)) {
                puedeUsarse = carroSuperior.salidaMinutos > carro.salidaMinutos;
            }

            if (puedeUsarse && !callejon.carros.llena()) {
                callejon.carros.push(carro);
                resultado = "Estacionado en " + callejon.nombre;
                return true;
            }
        }

        desborde.push(carro);
        resultado = "Estacionado en la zona de desborde";
        return true;
    }

    // Retira un carro y cuenta cada carro movido hacia o desde la pila auxiliar.
    bool retirar(const std::string& placa, std::string& resultado) {
        for (Callejon& callejon : callejones) {
            PilaEstatica auxiliar;
            Carro actual;
            bool encontrado = false;

            while (callejon.carros.pop(actual)) {
                if (actual.placa == placa) {
                    encontrado = true;
                    break;
                }

                auxiliar.push(actual);
                ++movimientos;
            }

            while (auxiliar.pop(actual)) {
                callejon.carros.push(actual);
                ++movimientos;
            }

            if (encontrado) {
                resultado = "Retirado del callejon " + callejon.nombre;
                return true;
            }
        }

        PilaEnlazada auxiliarDesborde;
        Carro actual;
        bool encontrado = false;

        while (desborde.pop(actual)) {
            if (actual.placa == placa) {
                encontrado = true;
                break;
            }

            auxiliarDesborde.push(actual);
            ++movimientos;
        }

        while (auxiliarDesborde.pop(actual)) {
            desborde.push(actual);
            ++movimientos;
        }

        if (encontrado) {
            resultado = "Retirado de la zona de desborde";
            return true;
        }

        resultado = "No se encontro la placa " + placa;
        return false;
    }

    int totalMovimientos() const {
        return movimientos;
    }

    int cantidadDesborde() const {
        return desborde.tamano();
    }

private:
    std::vector<Callejon> callejones;
    PilaEnlazada desborde;
    int movimientos;
};

// Quita espacios al inicio y al final de una linea.
std::string recortar(const std::string& texto) {
    const std::string espacios = " \t\r\n";
    const std::size_t inicio = texto.find_first_not_of(espacios);

    if (inicio == std::string::npos) {
        return "";
    }

    const std::size_t final = texto.find_last_not_of(espacios);
    return texto.substr(inicio, final - inicio + 1);
}

// Convierte una hora HH:MM a minutos desde medianoche.
bool convertirHora(const std::string& texto, int& minutos) {
    std::istringstream entrada(texto);
    int horas;
    int mins;
    char separador;

    if (!(entrada >> horas >> separador >> mins) || separador != ':') {
        return false;
    }

    std::string sobrante;
    if (entrada >> sobrante) {
        return false;
    }

    if (horas < 0 || horas > 23 || mins < 0 || mins > 59) {
        return false;
    }

    minutos = horas * 60 + mins;
    return true;
}

// Verifica operaciones vacias, capacidad y retiro con movimientos auxiliares.
void ejecutarPruebas() {
    Carro carro;

    PilaEstatica estatica;
    assert(estatica.vacia());
    assert(!estatica.pop(carro));

    for (int indice = 0; indice < PilaEstatica::CAPACIDAD; ++indice) {
        assert(estatica.push(Carro{"TEST" + std::to_string(indice), 600}));
    }

    assert(estatica.llena());
    assert(!estatica.push(Carro{"LLENA", 700}));

    PilaEnlazada enlazada;
    assert(enlazada.vacia());
    assert(!enlazada.pop(carro));
    assert(enlazada.push(Carro{"ENLACE", 800}));
    assert(enlazada.pop(carro));
    assert(enlazada.vacia());

    Parqueo parqueoPrueba({"PRUEBA"});
    std::string resultado;

    assert(parqueoPrueba.estacionar(Carro{"CARRO-A", 15 * 60}, resultado));
    assert(parqueoPrueba.estacionar(Carro{"CARRO-B", 14 * 60}, resultado));
    assert(parqueoPrueba.retirar("CARRO-A", resultado));
    assert(parqueoPrueba.totalMovimientos() == 2);

    Parqueo parqueoDesborde({"UNICO"});
    for (int indice = 0; indice < PilaEstatica::CAPACIDAD + 1; ++indice) {
        const std::string placa = "AUTO" + std::to_string(indice);
        const int salida = 1000 - indice;
        assert(parqueoDesborde.estacionar(Carro{placa, salida}, resultado));
    }

    assert(parqueoDesborde.cantidadDesborde() == 1);

    std::cout << "Pruebas de casos limite: OK\n";
}

int main() {
    ejecutarPruebas();

    std::filesystem::create_directories("datos");

    std::ifstream archivoZonas("datos/zonas.txt");
    std::ifstream archivoLlegadas("datos/llegadas.txt");
    std::ifstream archivoSolicitudes("datos/solicitudes_salida.txt");
    std::ofstream archivoMovimientos("datos/movimientos.txt");

    if (!archivoZonas || !archivoLlegadas || !archivoSolicitudes ||
        !archivoMovimientos) {
        std::cerr << "No se pudieron abrir los archivos de datos.\n";
        return 1;
    }

    std::vector<std::string> zonas;
    std::string linea;

    while (std::getline(archivoZonas, linea)) {
        const std::string nombre = recortar(linea);

        if (!nombre.empty() && nombre[0] != '#') {
            zonas.push_back(nombre);
        }
    }

    if (zonas.empty()) {
        std::cerr << "datos/zonas.txt no contiene zonas.\n";
        return 1;
    }

    Parqueo parqueo(zonas);

    while (std::getline(archivoLlegadas, linea)) {
        linea = recortar(linea);
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        const std::size_t separador = linea.find(';');
        if (separador == std::string::npos) {
            archivoMovimientos << "Llegada invalida: " << linea << '\n';
            continue;
        }

        const std::string placa = recortar(linea.substr(0, separador));
        const std::string hora = recortar(linea.substr(separador + 1));
        int salidaMinutos;

        if (placa.empty() || !convertirHora(hora, salidaMinutos)) {
            archivoMovimientos << "Llegada invalida: " << linea << '\n';
            continue;
        }

        std::string resultado;
        parqueo.estacionar(Carro{placa, salidaMinutos}, resultado);
        archivoMovimientos << "Llegada " << placa << ": " << resultado << '\n';
    }

    while (std::getline(archivoSolicitudes, linea)) {
        const std::string placa = recortar(linea);

        if (placa.empty() || placa[0] == '#') {
            continue;
        }

        std::string resultado;
        const int movimientosAntes = parqueo.totalMovimientos();
        const bool encontrado = parqueo.retirar(placa, resultado);
        const int movimientosOperacion =
            parqueo.totalMovimientos() - movimientosAntes;

        archivoMovimientos << "Salida " << placa << ": " << resultado
                           << "; movimientos de carros: "
                           << movimientosOperacion << '\n';

        if (!encontrado) {
            std::cerr << "Aviso: no se encontro la placa " << placa << ".\n";
        }
    }

    archivoMovimientos << "Total de movimientos: "
                       << parqueo.totalMovimientos() << '\n';

    std::cout << "Proceso terminado. Revisa datos/movimientos.txt\n";
    return 0;
}