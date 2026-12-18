#include "Pruebas.h"

#include "Archivos.h"
#include "Parqueo.h"
#include "PilaEnlazada.h"
#include "PilaEstatica.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int aprobadas = 0;
int fallidas = 0;

std::string siNo(bool valor) {
    return valor ? "true" : "false";
}

// Imprime una fila de la tabla: caso | esperado | obtenido | OK/FALLA.
void verificar(const std::string& caso, const std::string& esperado,
               const std::string& obtenido) {
    const bool ok = esperado == obtenido;
    ok ? ++aprobadas : ++fallidas;

    std::cout << "  " << std::left << std::setw(44) << caso
              << " | " << std::setw(38) << esperado
              << " | " << std::setw(38) << obtenido
              << " | " << (ok ? "OK" : "FALLA") << '\n';
}

void titulo(const std::string& texto) {
    std::cout << "\n" << texto << "\n  " << std::left << std::setw(44) << "Caso"
              << " | " << std::setw(38) << "Esperado"
              << " | " << std::setw(38) << "Obtenido" << " | Resultado\n  "
              << std::string(140, '-') << '\n';
}

// Llama a pop() y devuelve la placa, o "error: ..." si lanzo una excepcion.
template <typename Pila>
std::string intentarPop(Pila& pila) {
    try {
        return pila.pop().placa;
    } catch (const std::exception& e) {
        return std::string("error: ") + e.what();
    }
}

// Llama a push() y devuelve "ok", o "error: ..." si lanzo una excepcion.
template <typename Pila>
std::string intentarPush(Pila& pila, const Carro& carro) {
    try {
        pila.push(carro);
        return "ok";
    } catch (const std::exception& e) {
        return std::string("error: ") + e.what();
    }
}

void probarPilaEstatica() {
    titulo("=== PilaEstatica (capacidad 5) ===");

    // Caso 1: pila vacia.
    PilaEstatica vacia;
    verificar("Vacia: estaVacia()", "true", siNo(vacia.estaVacia()));
    verificar("Vacia: tamano()", "0", std::to_string(vacia.tamano()));
    verificar("Vacia: peek() devuelve valor vacio", "\"\"", "\"" + vacia.peek().placa + "\"");
    verificar("Vacia: pop() lanza error", "error: pop con la pila vacia", intentarPop(vacia));
    verificar("Vacia: mostrar()", "(vacia) 0/5", vacia.aTexto());

    // Caso 2: un solo elemento.
    PilaEstatica uno;
    uno.push(Carro{"AAA111", 10 * 60});
    verificar("Un elemento: tamano()", "1", std::to_string(uno.tamano()));
    verificar("Un elemento: peek()", "AAA111", uno.peek().placa);
    verificar("Un elemento: estaLlena()", "false", siNo(uno.estaLlena()));
    verificar("Un elemento: mostrar()", "[tope] AAA111(10:00) [fondo] 1/5", uno.aTexto());
    verificar("Un elemento: pop()", "AAA111", intentarPop(uno));
    verificar("Un elemento: estaVacia() despues del pop", "true", siNo(uno.estaVacia()));

    // Caso 3: pila llena.
    PilaEstatica llena;
    for (int i = 0; i < 5; ++i) {
        llena.push(Carro{"C" + std::to_string(i), 600 + i});
    }
    verificar("Llena: estaLlena()", "true", siNo(llena.estaLlena()));
    verificar("Llena: capacidad()", "5", std::to_string(llena.capacidad()));
    verificar("Llena: push() del sexto lanza error", "error: push con la pila estatica llena",
              intentarPush(llena, Carro{"EXTRA", 700}));
    verificar("Llena: tamano() no cambia tras el error", "5", std::to_string(llena.tamano()));
    std::string orden;
    while (!llena.estaVacia()) {
        orden += llena.pop().placa + " ";
    }
    verificar("Llena: orden de salida (LIFO)", "C4 C3 C2 C1 C0 ", orden);

    // Caso 4: valor que no existe.
    PilaEstatica algunos;
    algunos.push(Carro{"BBB222", 600});
    verificar("No existe: contiene(\"ZZZ999\")", "false", siNo(algunos.contiene("ZZZ999")));
    verificar("Si existe: contiene(\"BBB222\")", "true", siNo(algunos.contiene("BBB222")));

    // Copia profunda: modificar la copia no cambia la original.
    PilaEstatica copia = algunos;
    copia.pop();
    verificar("Copia independiente: original tamano()", "1", std::to_string(algunos.tamano()));
}

void probarPilaEnlazada() {
    titulo("=== PilaEnlazada (sin capacidad fija) ===");

    // Caso 1: pila vacia.
    PilaEnlazada vacia;
    verificar("Vacia: estaVacia()", "true", siNo(vacia.estaVacia()));
    verificar("Vacia: tamano()", "0", std::to_string(vacia.tamano()));
    verificar("Vacia: peek() devuelve valor vacio", "\"\"", "\"" + vacia.peek().placa + "\"");
    verificar("Vacia: pop() lanza error", "error: pop con la pila vacia", intentarPop(vacia));
    verificar("Vacia: mostrar()", "(vacia)", vacia.aTexto());

    // Caso 2: un solo elemento.
    PilaEnlazada uno;
    uno.push(Carro{"AAA111", 10 * 60});
    verificar("Un elemento: tamano()", "1", std::to_string(uno.tamano()));
    verificar("Un elemento: peek()", "AAA111", uno.peek().placa);
    verificar("Un elemento: mostrar()", "[tope] AAA111(10:00) [fondo] 1 carro(s)", uno.aTexto());
    verificar("Un elemento: pop()", "AAA111", intentarPop(uno));
    verificar("Un elemento: estaVacia() despues del pop", "true", siNo(uno.estaVacia()));

    // Caso 3: "llena": la enlazada nunca se llena, acepta 1000 carros sin error.
    PilaEnlazada muchos;
    std::string resultado = "ok";
    for (int i = 0; i < 1000; ++i) {
        const std::string r = intentarPush(muchos, Carro{"N" + std::to_string(i), 600});
        if (r != "ok") {
            resultado = r;
        }
    }
    verificar("Llena: 1000 push no lanzan error", "ok", resultado);
    verificar("Llena: tamano()", "1000", std::to_string(muchos.tamano()));
    verificar("Llena: peek() es el ultimo que entro", "N999", muchos.peek().placa);

    // Caso 4: valor que no existe.
    verificar("No existe: contiene(\"ZZZ999\")", "false", siNo(muchos.contiene("ZZZ999")));
    verificar("Si existe: contiene(\"N0\") (el del fondo)", "true", siNo(muchos.contiene("N0")));
    // Al terminar la funcion, el destructor libera los 1000 nodos.
}

void probarParqueo() {
    titulo("=== Parqueo (reglas del rol) ===");
    std::string ubicacion;
    Carro carro;
    int movidos = 0;

    // Regla: va encima solo si el de arriba sale mas tarde.
    Parqueo parqueo(true);
    parqueo.reiniciar({"A1", "A2"});
    verificar("Regla: 15:00 en callejon vacio", "A1", parqueo.estacionar(Carro{"P1", 15 * 60}));
    verificar("Regla: 14:00 encima de 15:00", "A1", parqueo.estacionar(Carro{"P2", 14 * 60}));
    verificar("Regla: 16:00 no va encima de 14:00", "A2", parqueo.estacionar(Carro{"P3", 16 * 60}));

    // Retirar un carro bloqueado: aparta 1 y lo regresa = 2 movimientos.
    parqueo.retirar("P1", ubicacion, carro, movidos);
    verificar("Retirar P1 (bloqueado por P2): movimientos", "2", std::to_string(movidos));
    verificar("Retirar P1: P2 regreso a su lugar", "true", siNo(parqueo.contiene("P2")));

    // Carro en el segundo callejon: no se mueven carros del primero.
    parqueo.retirar("P3", ubicacion, carro, movidos);
    verificar("Retirar P3 (tope de A2): movimientos", "0", std::to_string(movidos));
    verificar("Retirar P3: ubicacion", "A2", ubicacion);

    // Valor que no existe.
    const bool encontrado = parqueo.retirar("NOEXISTE", ubicacion, carro, movidos);
    verificar("No existe: retirar() devuelve", "false", siNo(encontrado));
    verificar("No existe: movimientos", "0", std::to_string(movidos));

    // Parqueo vacio.
    Parqueo vacio(true);
    vacio.reiniciar({"A1"});
    verificar("Vacio: retirar() devuelve", "false",
              siNo(vacio.retirar("X", ubicacion, carro, movidos)));

    // Callejon lleno: el sexto carro va al desborde (PilaEnlazada).
    Parqueo lleno(true);
    lleno.reiniciar({"UNICO"});
    for (int i = 0; i < 5; ++i) {
        lleno.estacionar(Carro{"L" + std::to_string(i), 1000 - i});
    }
    verificar("Lleno: sexto carro", "Desborde", lleno.estacionar(Carro{"L5", 900}));
    verificar("Lleno: cantidadDesborde()", "1", std::to_string(lleno.cantidadDesborde()));

    // Sin regla: llena el primer callejon sin mirar horas.
    Parqueo sinRegla(false);
    sinRegla.reiniciar({"A1", "A2"});
    sinRegla.estacionar(Carro{"S1", 14 * 60});
    verificar("Sin regla: 16:00 encima de 14:00", "A1", sinRegla.estacionar(Carro{"S2", 16 * 60}));
}

void probarArchivos() {
    titulo("=== Lectura de archivos ===");
    int minutos = 0;

    verificar("convertirHora(\"18:00\")", "1080",
              convertirHora("18:00", minutos) ? std::to_string(minutos) : "invalida");
    verificar("convertirHora(\"25:00\") hora que no existe", "invalida",
              convertirHora("25:00", minutos) ? std::to_string(minutos) : "invalida");

    std::istringstream zonas("# id|nombre|tipo|capacidad|ocupados\n"
                             "Z-01|Entrada|Callejon|5|2\n"
                             "Z-02|Patio|Zona|10|3\n");
    std::vector<std::string> callejones;
    std::string error;
    cargarZonas(zonas, callejones, error);
    verificar("zonas.txt: solo toma tipo Callejon", "1: Entrada",
              std::to_string(callejones.size()) + ": " +
                  (callejones.empty() ? "" : callejones[0]));

    std::istringstream llegadas("HAA101;18:00\nMALA\nHAB202|17:30\n");
    std::vector<Carro> carros;
    std::vector<std::string> invalidas;
    cargarLlegadas(llegadas, carros, invalidas);
    verificar("llegadas.txt: validas e invalidas", "2 validas, 1 invalida",
              std::to_string(carros.size()) + " validas, " +
                  std::to_string(invalidas.size()) + " invalida");
}

}  // namespace

bool ejecutarPruebas() {
    aprobadas = 0;
    fallidas = 0;

    std::cout << "\n######## PROGRAMA DE PRUEBAS DE CASOS LIMITE ########\n";
    probarPilaEstatica();
    probarPilaEnlazada();
    probarParqueo();
    probarArchivos();

    std::cout << "\nResumen: " << aprobadas << " pruebas OK, " << fallidas
              << " fallidas.\n";
    return fallidas == 0;
}
