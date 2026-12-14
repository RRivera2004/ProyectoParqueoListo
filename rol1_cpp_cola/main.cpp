#include "ColaEstatica.h"
#include "ColaEnlazada.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

typedef std::chrono::steady_clock::time_point Instante;

struct TiempoPromedio {
    double segundosAcumulados;
    int atendidos;

    TiempoPromedio() : segundosAcumulados(0.0), atendidos(0) {}
};

std::string buscarArchivo(const std::string& nombre) {
    const std::string rutas[] = {
        "datos/" + nombre,
        "../datos/" + nombre,
        nombre
    };

    for (const std::string& ruta : rutas) {
        std::ifstream archivo(ruta.c_str());
        if (archivo.is_open()) {
            return ruta;
        }
    }

    return "datos/" + nombre;
}

std::string quitarEspacios(const std::string& texto) {
    const std::string espacios = " \t\r\n";
    const std::size_t inicio = texto.find_first_not_of(espacios);
    if (inicio == std::string::npos) {
        return "";
    }

    const std::size_t final = texto.find_last_not_of(espacios);
    return texto.substr(inicio, final - inicio + 1);
}

bool horaValida(const std::string& hora) {
    if (hora.size() != 5 || hora[2] != ':') {
        return false;
    }

    if (hora[0] < '0' || hora[0] > '9' ||
        hora[1] < '0' || hora[1] > '9' ||
        hora[3] < '0' || hora[3] > '9' ||
        hora[4] < '0' || hora[4] > '9') {
        return false;
    }

    const int horas = (hora[0] - '0') * 10 + (hora[1] - '0');
    const int minutos = (hora[3] - '0') * 10 + (hora[4] - '0');
    return horas < 24 && minutos < 60;
}

bool leerLlegada(const std::string& linea,
                 std::string& placa,
                 std::string& horaSalida) {
    const std::size_t separador = linea.find(';');
    if (separador == std::string::npos) {
        return false;
    }

    placa = quitarEspacios(linea.substr(0, separador));
    horaSalida = quitarEspacios(linea.substr(separador + 1));
    return !placa.empty() && horaValida(horaSalida);
}

bool guardarLinea(const std::string& nombre, const std::string& linea) {
    const std::string ruta = buscarArchivo(nombre);
    std::ofstream archivo(ruta.c_str(), std::ios::app);
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir " << ruta << " para escritura.\n";
        return false;
    }

    archivo << linea << '\n';
    archivo.flush();
    if (!archivo) {
        std::cerr << "No se pudo guardar el registro en " << ruta << ".\n";
        return false;
    }

    return true;
}

int cargarLlegadas(ColaEstatica& llegadas,
                   std::vector<Instante>& tiemposPendientes) {
    const std::string ruta = buscarArchivo("llegadas.txt");
    std::ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir " << ruta << " para lectura.\n";
        return -1;
    }

    int cargados = 0;
    int invalidos = 0;
    int excedentes = 0;
    std::string linea;
    while (std::getline(archivo, linea)) {
        linea = quitarEspacios(linea);
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        std::string placa;
        std::string horaSalida;
        if (!leerLlegada(linea, placa, horaSalida)) {
            ++invalidos;
            continue;
        }

        if (llegadas.estaLlena()) {
            ++excedentes;
            continue;
        }

        if (llegadas.enqueue(placa)) {
            tiemposPendientes.push_back(std::chrono::steady_clock::now());
            ++cargados;
        }
    }

    std::cout << "Llegadas cargadas: " << cargados << ".\n";
    if (invalidos > 0) {
        std::cout << "Registros de llegada ignorados por formato invalido: "
                  << invalidos << ".\n";
    }
    if (excedentes > 0) {
        std::cout << "Registros que exceden la capacidad de la cola estatica: "
                  << excedentes << ".\n";
    }
    return cargados;
}

int cargarSolicitudes(ColaEnlazada& solicitudes,
                      std::vector<Instante>& tiemposPendientes) {
    const std::string ruta = buscarArchivo("solicitudes_salida.txt");
    std::ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir " << ruta << " para lectura.\n";
        return -1;
    }

    int cargados = 0;
    std::string linea;
    while (std::getline(archivo, linea)) {
        linea = quitarEspacios(linea);
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        const std::size_t separador = linea.find_first_of(";|");
        const std::string placa = quitarEspacios(linea.substr(0, separador));
        if (placa.empty()) {
            continue;
        }

        if (solicitudes.enqueue(placa)) {
            tiemposPendientes.push_back(std::chrono::steady_clock::now());
            ++cargados;
        }
    }

    std::cout << "Solicitudes de salida cargadas: " << cargados << ".\n";
    return cargados;
}

void registrarLlegada(ColaEstatica& llegadas,
                      std::vector<Instante>& tiemposPendientes) {
    std::string placa;
    std::string horaSalida;

    std::cout << "Placa del vehiculo: ";
    std::getline(std::cin, placa);
    placa = quitarEspacios(placa);
    std::cout << "Hora estimada de salida (HH:MM): ";
    std::getline(std::cin, horaSalida);
    horaSalida = quitarEspacios(horaSalida);

    if (placa.empty() || !horaValida(horaSalida)) {
        std::cout << "Registro invalido. Revise la placa y la hora HH:MM.\n";
        return;
    }

    if (llegadas.estaLlena()) {
        std::cout << "No se registro: la cola de llegadas esta llena.\n";
        return;
    }

    if (!guardarLinea("llegadas.txt", placa + ";" + horaSalida)) {
        return;
    }

    if (llegadas.enqueue(placa)) {
        tiemposPendientes.push_back(std::chrono::steady_clock::now());
        std::cout << "Llegada registrada y guardada para el Rol 2.\n";
    }
}

void registrarSolicitud(ColaEnlazada& solicitudes,
                        std::vector<Instante>& tiemposPendientes) {
    std::string placa;
    std::cout << "Placa que solicita salir: ";
    std::getline(std::cin, placa);
    placa = quitarEspacios(placa);

    if (placa.empty()) {
        std::cout << "La placa no puede estar vacia.\n";
        return;
    }

    if (!guardarLinea("solicitudes_salida.txt", placa)) {
        return;
    }

    if (solicitudes.enqueue(placa)) {
        tiemposPendientes.push_back(std::chrono::steady_clock::now());
        std::cout << "Solicitud registrada y guardada para el Rol 2.\n";
    }
}

void atenderLlegada(ColaEstatica& llegadas,
                    std::vector<Instante>& tiemposPendientes,
                    TiempoPromedio& espera) {
    std::string placa;
    if (!llegadas.dequeue(placa)) {
        return;
    }

    if (!tiemposPendientes.empty()) {
        const Instante ahora = std::chrono::steady_clock::now();
        const std::chrono::duration<double> transcurrido =
            ahora - tiemposPendientes.front();
        espera.segundosAcumulados += transcurrido.count();
        ++espera.atendidos;
        tiemposPendientes.erase(tiemposPendientes.begin());
    }

    std::cout << "Llegada atendida: " << placa << ".\n";
}

void atenderSolicitud(ColaEnlazada& solicitudes,
                      std::vector<Instante>& tiemposPendientes,
                      TiempoPromedio& espera) {
    std::string placa;
    if (!solicitudes.dequeue(placa)) {
        return;
    }

    if (!tiemposPendientes.empty()) {
        const Instante ahora = std::chrono::steady_clock::now();
        const std::chrono::duration<double> transcurrido =
            ahora - tiemposPendientes.front();
        espera.segundosAcumulados += transcurrido.count();
        ++espera.atendidos;
        tiemposPendientes.erase(tiemposPendientes.begin());
    }

    std::cout << "Solicitud de salida atendida: " << placa << ".\n";
}

void mostrarColas(const ColaEstatica& llegadas,
                  const ColaEnlazada& solicitudes) {
    std::cout << "\nLlegadas pendientes (" << llegadas.tamano() << "):\n";
    llegadas.mostrar();

    std::cout << "\nSolicitudes de salida pendientes ("
              << solicitudes.tamano() << "):\n";
    solicitudes.mostrar();

    std::string placa;
    if (llegadas.frente(placa)) {
        std::cout << "Siguiente llegada: " << placa << ".\n";
    }
    if (solicitudes.frente(placa)) {
        std::cout << "Siguiente solicitud: " << placa << ".\n";
    }
}

void mostrarPromedio(const std::string& nombre, const TiempoPromedio& espera) {
    std::cout << nombre << ": ";
    if (espera.atendidos == 0) {
        std::cout << "sin atenciones registradas todavia.\n";
        return;
    }

    std::cout << espera.segundosAcumulados / espera.atendidos
              << " segundos (" << espera.atendidos << " atenciones).\n";
}

void mostrarReporte(const ColaEstatica& llegadas,
                    const ColaEnlazada& solicitudes,
                    const TiempoPromedio& esperaLlegadas,
                    const TiempoPromedio& esperaSalidas) {
    std::cout << "\n=== REPORTE DE ESPERA ===\n";
    std::cout << "Vehiculos pendientes de llegada: " << llegadas.tamano()
              << ".\n";
    std::cout << "Solicitudes de salida pendientes: " << solicitudes.tamano()
              << ".\n";
    mostrarPromedio("Espera promedio de entrada", esperaLlegadas);
    mostrarPromedio("Espera promedio de salida", esperaSalidas);
    std::cout << "Los promedios se calculan desde que cada registro se cargo "
                 "o ingreso al programa hasta su atencion.\n";
}

bool probarCasosLimite() {
    bool correcto = true;
    std::string valor;

    ColaEstatica estatica;
    correcto = !estatica.dequeue(valor) && correcto;
    correcto = !estatica.frente(valor) && correcto;
    correcto = !estatica.final(valor) && correcto;

    for (int i = 1; i <= estatica.CAPACIDAD; ++i) {
        correcto = estatica.enqueue("PRUEBA-" + std::to_string(i)) && correcto;
    }
    correcto = estatica.estaLlena() && correcto;
    correcto = !estatica.enqueue("EXTRA") && correcto;
    correcto = estatica.frente(valor) && valor == "PRUEBA-1" && correcto;
    correcto = estatica.final(valor) &&
               valor == "PRUEBA-100" && correcto;
    while (estatica.dequeue(valor)) {
    }
    correcto = estatica.estaVacia() && correcto;

    ColaEnlazada enlazada;
    correcto = !enlazada.dequeue(valor) && correcto;
    correcto = !enlazada.frente(valor) && correcto;
    correcto = enlazada.enqueue("UNICO") && correcto;
    correcto = enlazada.frente(valor) && valor == "UNICO" && correcto;
    correcto = enlazada.final(valor) && valor == "UNICO" && correcto;
    correcto = enlazada.dequeue(valor) && valor == "UNICO" && correcto;
    correcto = enlazada.estaVacia() && correcto;
    correcto = !enlazada.dequeue(valor) && correcto;

    std::cout << (correcto ? "Pruebas de casos limite: APROBADAS.\n" :
                              "Pruebas de casos limite: FALLARON.\n");
    return correcto;
}

void mostrarMenu() {
    std::cout << "\n=== PARQUEOLISTO: ENTRADA Y SALIDA ===\n";
    std::cout << "1. Cargar llegadas y solicitudes existentes\n";
    std::cout << "2. Registrar llegada de vehiculo\n";
    std::cout << "3. Atender siguiente llegada\n";
    std::cout << "4. Registrar solicitud de salida\n";
    std::cout << "5. Atender siguiente solicitud de salida\n";
    std::cout << "6. Mostrar colas y siguiente turno\n";
    std::cout << "7. Mostrar reporte de espera\n";
    std::cout << "8. Probar casos limite\n";
    std::cout << "0. Salir\n";
    std::cout << "Seleccione una opcion: ";
}

}

int main() {
    ColaEstatica llegadas;
    ColaEnlazada solicitudes;
    std::vector<Instante> tiemposLlegadas;
    std::vector<Instante> tiemposSolicitudes;
    TiempoPromedio esperaLlegadas;
    TiempoPromedio esperaSalidas;
    bool llegadasCargadas = false;
    bool solicitudesCargadas = false;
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

        switch (opcion) {
        case 1:
            if (!llegadasCargadas) {
                if (llegadas.estaVacia()) {
                    llegadasCargadas =
                        cargarLlegadas(llegadas, tiemposLlegadas) >= 0;
                } else {
                    std::cout << "Cargue las llegadas antes de registrar "
                                 "vehiculos nuevos.\n";
                }
            } else {
                std::cout << "Las llegadas ya fueron cargadas en esta sesion.\n";
            }
            if (!solicitudesCargadas) {
                if (solicitudes.estaVacia()) {
                    solicitudesCargadas =
                        cargarSolicitudes(solicitudes, tiemposSolicitudes) >= 0;
                } else {
                    std::cout << "Cargue las solicitudes antes de registrar "
                                 "solicitudes nuevas.\n";
                }
            } else {
                std::cout << "Las solicitudes ya fueron cargadas en esta sesion.\n";
            }
            break;
        case 2:
            registrarLlegada(llegadas, tiemposLlegadas);
            break;
        case 3:
            atenderLlegada(llegadas, tiemposLlegadas, esperaLlegadas);
            break;
        case 4:
            registrarSolicitud(solicitudes, tiemposSolicitudes);
            break;
        case 5:
            atenderSolicitud(solicitudes, tiemposSolicitudes, esperaSalidas);
            break;
        case 6:
            mostrarColas(llegadas, solicitudes);
            break;
        case 7:
            mostrarReporte(llegadas, solicitudes, esperaLlegadas, esperaSalidas);
            break;
        case 8:
            probarCasosLimite();
            break;
        case 0:
            std::cout << "Saliendo del programa...\n";
            break;
        default:
            std::cout << "Opcion no valida.\n";
            break;
        }
    } while (opcion != 0);

    return 0;
}
