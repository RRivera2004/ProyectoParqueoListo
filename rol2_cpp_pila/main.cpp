// ParqueoListo - Rol 2: Callejones (C++, consola)
// Cada callejon es una PilaEstatica de capacidad fija y el parqueo es un
// arreglo de pilas. La zona de desborde en la calle es una PilaEnlazada.

#include "Archivos.h"
#include "Carro.h"
#include "ExperimentoBigO.h"
#include "Parqueo.h"
#include "Pruebas.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Todo lo que el programa recuerda mientras esta abierto.
struct Sesion {
    Parqueo parqueo{true};                // Parqueo real, con la regla.
    std::vector<std::string> callejones;  // Nombres leidos de zonas.txt.
    std::vector<Carro> llegadas;          // Carros que han llegado (para comparar).
    std::vector<std::string> registros;   // Lineas para datos/movimientos.txt.
    std::string directorio;               // "datos" o "../datos".
    bool cargado = false;
};

std::string leerLinea(const std::string& mensaje) {
    std::cout << mensaje;
    std::string linea;
    if (!std::getline(std::cin, linea)) {
        return "0";  // Si se acaba la entrada, se sale del programa.
    }
    return recortar(linea);
}

void encabezado(const std::string& texto) {
    std::cout << "\n=== " << texto << " ===\n";
}

// Escribe datos/movimientos.txt con ofstream, en el formato del contrato.
void guardarMovimientos(const Sesion& sesion) {
    const std::string ruta = sesion.directorio + "/movimientos.txt";
    std::ofstream archivo(ruta);
    if (!archivo) {
        std::cout << "No se pudo escribir " << ruta << '\n';
        return;
    }

    archivo << "# tipo|placa|hora_salida|ubicacion|movimientos\n";
    for (const std::string& registro : sesion.registros) {
        archivo << registro << '\n';
    }
    archivo << "TOTAL|-|-|-|" << sesion.parqueo.totalMovimientos() << '\n';
    std::cout << "(Se actualizo " << ruta << ")\n";
}

// Lee zonas.txt y crea un callejon vacio por cada zona de tipo Callejon.
bool cargarCallejones(Sesion& sesion) {
    sesion.directorio = buscarDirectorioDatos();
    if (sesion.directorio.empty()) {
        std::cout << "No se encontro datos/zonas.txt (ni ../datos/zonas.txt).\n";
        return false;
    }

    std::ifstream archivo(sesion.directorio + "/zonas.txt");
    std::vector<std::string> callejones;
    std::string error;
    if (!cargarZonas(archivo, callejones, error)) {
        std::cout << "Error en zonas.txt: " << error << '\n';
        return false;
    }

    sesion.callejones = callejones;
    sesion.parqueo.reiniciar(callejones);
    sesion.llegadas.clear();
    sesion.registros.clear();
    sesion.cargado = true;

    std::cout << "Callejones abiertos (" << callejones.size() << ", capacidad "
              << PilaEstatica::CAPACIDAD_POR_DEFECTO << " c/u):";
    for (const std::string& nombre : callejones) {
        std::cout << ' ' << nombre;
    }
    std::cout << '\n';
    return true;
}

// Si todavia no se leyo zonas.txt, lo lee.
bool asegurarCargado(Sesion& sesion) {
    return sesion.cargado || cargarCallejones(sesion);
}

// Estaciona un carro, lo anota y lo muestra.
void estacionarYRegistrar(Sesion& sesion, const Carro& carro) {
    if (sesion.parqueo.contiene(carro.placa)) {
        std::cout << "  " << carro.placa << " ya esta estacionado, se ignora.\n";
        return;
    }

    const std::string lugar = sesion.parqueo.estacionar(carro);
    sesion.llegadas.push_back(carro);
    sesion.registros.push_back("LLEGADA|" + carro.placa + "|" +
                               horaTexto(carro.salidaMinutos) + "|" + lugar + "|0");
    std::cout << "  " << std::left << std::setw(8) << carro.placa << " sale "
              << horaTexto(carro.salidaMinutos) << " -> " << lugar << '\n';
}

// Retira un carro, muestra cada movimiento y lo anota.
void retirarYRegistrar(Sesion& sesion, const std::string& placa) {
    std::string ubicacion;
    Carro carro;
    int movidos = 0;
    std::vector<std::string> pasos;

    if (!sesion.parqueo.retirar(placa, ubicacion, carro, movidos, &pasos)) {
        std::cout << "  " << placa << ": no se encontro en el parqueo.\n";
        return;
    }

    std::cout << "  Salida de " << placa << " (estaba en " << ubicacion << "):\n";
    for (const std::string& paso : pasos) {
        std::cout << "     " << paso << '\n';
    }
    std::cout << "     -> Movimientos de carros: " << movidos << "\n";

    sesion.registros.push_back("SALIDA|" + placa + "|" +
                               horaTexto(carro.salidaMinutos) + "|" + ubicacion +
                               "|" + std::to_string(movidos));
}

// Opcion 1: lee zonas.txt y llegadas.txt y estaciona todos los carros.
void opcionCargarYEstacionar(Sesion& sesion) {
    encabezado("Cargar zonas.txt y llegadas.txt");
    if (!cargarCallejones(sesion)) {
        return;
    }

    std::ifstream archivo(sesion.directorio + "/llegadas.txt");
    if (!archivo) {
        std::cout << "No se encontro " << sesion.directorio << "/llegadas.txt\n";
        return;
    }

    std::vector<Carro> llegadas;
    std::vector<std::string> invalidas;
    cargarLlegadas(archivo, llegadas, invalidas);

    std::cout << "Estacionando " << llegadas.size()
              << " carros con la regla de la hora de salida:\n";
    for (const Carro& carro : llegadas) {
        estacionarYRegistrar(sesion, carro);
    }
    for (const std::string& linea : invalidas) {
        std::cout << "  Linea invalida en llegadas.txt: " << linea << '\n';
    }
    guardarMovimientos(sesion);
}

// Opcion 2: estacionar un carro escrito a mano.
void opcionEstacionarManual(Sesion& sesion) {
    encabezado("Estacionar un carro");
    if (!asegurarCargado(sesion)) {
        return;
    }

    const std::string placa = leerLinea("Placa: ");
    if (placa.empty()) {
        std::cout << "La placa no puede estar vacia.\n";
        return;
    }

    int salida = 0;
    if (!convertirHora(leerLinea("Hora estimada de salida (HH:MM): "), salida)) {
        std::cout << "Hora invalida. Use el formato HH:MM, por ejemplo 18:30.\n";
        return;
    }

    estacionarYRegistrar(sesion, Carro{placa, salida});
    guardarMovimientos(sesion);
}

// Opcion 3: retirar un carro escrito a mano.
void opcionRetirarManual(Sesion& sesion) {
    encabezado("Retirar un carro");
    if (!asegurarCargado(sesion)) {
        return;
    }
    retirarYRegistrar(sesion, leerLinea("Placa a retirar: "));
    guardarMovimientos(sesion);
}

// Opcion 4: atiende cada placa de solicitudes_salida.txt.
void opcionAtenderSolicitudes(Sesion& sesion) {
    encabezado("Atender solicitudes_salida.txt");
    if (!asegurarCargado(sesion)) {
        return;
    }

    std::ifstream archivo(sesion.directorio + "/solicitudes_salida.txt");
    if (!archivo) {
        std::cout << "No se encontro " << sesion.directorio
                  << "/solicitudes_salida.txt\n";
        return;
    }

    std::vector<std::string> placas;
    cargarSolicitudes(archivo, placas);
    for (const std::string& placa : placas) {
        retirarYRegistrar(sesion, placa);
    }
    std::cout << "Total de movimientos: " << sesion.parqueo.totalMovimientos() << '\n';
    guardarMovimientos(sesion);
}

// Opcion 5: muestra cada callejon (mostrar de PilaEstatica) y el desborde
// (mostrar de PilaEnlazada).
void opcionMostrar(Sesion& sesion) {
    encabezado("Estado del parqueo (cada pila del tope al fondo)");
    sesion.parqueo.mostrar();
}

// Estaciona los mismos carros en un parqueo nuevo y retira las placas dadas.
// Devuelve los movimientos de cada retiro.
std::vector<int> simular(bool usarRegla, const std::vector<std::string>& callejones,
                         const std::vector<Carro>& llegadas,
                         const std::vector<std::string>& salidas) {
    Parqueo parqueo(usarRegla);
    parqueo.reiniciar(callejones);
    for (const Carro& carro : llegadas) {
        parqueo.estacionar(carro);
    }

    std::vector<int> resultado;
    for (const std::string& placa : salidas) {
        std::string ubicacion;
        Carro carro;
        int movidos = 0;
        parqueo.retirar(placa, ubicacion, carro, movidos);
        resultado.push_back(movidos);
    }
    return resultado;
}

void imprimirComparacion(const std::string& titulo,
                         const std::vector<std::string>& salidas,
                         const std::vector<int>& conRegla,
                         const std::vector<int>& sinRegla) {
    std::cout << "\n" << titulo << "\n  " << std::left << std::setw(10) << "Placa"
              << std::right << std::setw(12) << "Con regla" << std::setw(12)
              << "Sin regla" << "\n  " << std::string(34, '-') << '\n';

    int totalCon = 0;
    int totalSin = 0;
    for (std::size_t i = 0; i < salidas.size(); ++i) {
        std::cout << "  " << std::left << std::setw(10) << salidas[i] << std::right
                  << std::setw(12) << conRegla[i] << std::setw(12) << sinRegla[i] << '\n';
        totalCon += conRegla[i];
        totalSin += sinRegla[i];
    }
    std::cout << "  " << std::string(34, '-') << "\n  " << std::left << std::setw(10)
              << "TOTAL" << std::right << std::setw(12) << totalCon << std::setw(12)
              << totalSin << '\n';

    if (totalSin > totalCon) {
        std::cout << "  La regla ahorro " << (totalSin - totalCon)
                  << " movimientos de carros.\n";
    } else if (totalSin == totalCon) {
        std::cout << "  En este caso ambas formas necesitan los mismos movimientos.\n";
    } else {
        std::cout << "  En este caso la regla necesito " << (totalCon - totalSin)
                  << " movimientos mas.\n";
    }
}

// Opcion 6: compara estacionar con la regla contra estacionar sin la regla
// (en el primer callejon con espacio), con los mismos carros.
void opcionComparar(Sesion& sesion) {
    encabezado("Comparar: con la regla vs sin la regla");
    if (!asegurarCargado(sesion)) {
        return;
    }
    if (sesion.llegadas.empty()) {
        std::cout << "Primero estacione carros (opcion 1 o 2).\n";
        return;
    }

    // Como queda cada parqueo despues de estacionar los mismos carros.
    Parqueo conRegla(true);
    Parqueo sinRegla(false);
    conRegla.reiniciar(sesion.callejones);
    sinRegla.reiniciar(sesion.callejones);
    for (const Carro& carro : sesion.llegadas) {
        conRegla.estacionar(carro);
        sinRegla.estacionar(carro);
    }
    std::cout << "CON la regla (va encima solo si el de arriba sale mas tarde):\n";
    conRegla.mostrar();
    std::cout << "SIN la regla (primer callejon con espacio):\n";
    sinRegla.mostrar();

    // Escenario A: las solicitudes reales de solicitudes_salida.txt.
    std::ifstream archivo(sesion.directorio + "/solicitudes_salida.txt");
    std::vector<std::string> solicitudes;
    if (archivo) {
        cargarSolicitudes(archivo, solicitudes);
    }
    std::vector<std::string> validas;
    for (const std::string& placa : solicitudes) {
        for (const Carro& carro : sesion.llegadas) {
            if (carro.placa == placa) {
                validas.push_back(placa);
                break;
            }
        }
    }
    if (!validas.empty()) {
        imprimirComparacion("A) Solicitudes de solicitudes_salida.txt:", validas,
                            simular(true, sesion.callejones, sesion.llegadas, validas),
                            simular(false, sesion.callejones, sesion.llegadas, validas));
    }

    // Escenario B: todos los clientes salen a la hora que dijeron.
    std::vector<Carro> porHora = sesion.llegadas;
    std::stable_sort(porHora.begin(), porHora.end(),
                     [](const Carro& a, const Carro& b) {
                         return a.salidaMinutos < b.salidaMinutos;
                     });
    std::vector<std::string> salidas;
    for (const Carro& carro : porHora) {
        salidas.push_back(carro.placa);
    }
    imprimirComparacion("B) Todos salen en el orden de su hora de salida:", salidas,
                        simular(true, sesion.callejones, sesion.llegadas, salidas),
                        simular(false, sesion.callejones, sesion.llegadas, salidas));
}

// Opcion 9: el escenario de la demostracion de principio a fin.
void opcionEscenarioDemo(Sesion& sesion) {
    opcionCargarYEstacionar(sesion);
    if (!sesion.cargado) {
        return;
    }
    opcionMostrar(sesion);
    opcionAtenderSolicitudes(sesion);
    opcionMostrar(sesion);
    opcionComparar(sesion);
}

void mostrarMenu() {
    std::cout << "\n========= ROL 2: CALLEJONES (ParqueoListo) =========\n"
              << " 1. Cargar zonas.txt y llegadas.txt y estacionar\n"
              << " 2. Estacionar un carro (manual)\n"
              << " 3. Retirar un carro (manual)\n"
              << " 4. Atender solicitudes_salida.txt\n"
              << " 5. Mostrar el parqueo\n"
              << " 6. Comparar con la regla vs sin la regla\n"
              << " 7. Programa de pruebas (casos limite)\n"
              << " 8. Experimento Big O\n"
              << " 9. Escenario completo de la demostracion\n"
              << " 0. Salir\n";
}

}  // namespace

int main() {
    Sesion sesion;

    while (true) {
        mostrarMenu();
        const std::string opcion = leerLinea("Opcion: ");

        if (opcion == "0") {
            std::cout << "Hasta luego.\n";
            return 0;
        } else if (opcion == "1") {
            opcionCargarYEstacionar(sesion);
        } else if (opcion == "2") {
            opcionEstacionarManual(sesion);
        } else if (opcion == "3") {
            opcionRetirarManual(sesion);
        } else if (opcion == "4") {
            opcionAtenderSolicitudes(sesion);
        } else if (opcion == "5") {
            opcionMostrar(sesion);
        } else if (opcion == "6") {
            opcionComparar(sesion);
        } else if (opcion == "7") {
            ejecutarPruebas();
        } else if (opcion == "8") {
            ejecutarExperimentoBigO("experimento_bigo.csv");
        } else if (opcion == "9") {
            opcionEscenarioDemo(sesion);
        } else {
            std::cout << "Opcion no valida.\n";
        }
    }
}
