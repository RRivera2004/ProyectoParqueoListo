#include "Carro.h"
#include "PilaEnlazada.h"
#include "PilaEstatica.h"

#include <algorithm>
#include <cassert>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Une el nombre de una zona con la pila de carros que le corresponde.
struct Callejon {
    std::string nombre;
    PilaEstatica carros;
};

// Maneja los callejones, la zona de desborde y el conteo de movimientos.
class Parqueo {
public:
    // Crea una pila vacia para cada zona recibida.
    explicit Parqueo(const std::vector<std::string>& nombresZonas)
        : movimientos(0) {
        for (const std::string& nombre : nombresZonas) {
            callejones.push_back(Callejon{nombre, PilaEstatica{}});
        }
    }

    // Busca un callejon valido; si no hay espacio, usa la zona de desborde.
    bool estacionar(const Carro& carro, std::string& resultado) {
        for (Callejon& callejon : callejones) {
            Carro carroSuperior;

            // Un callejon vacio siempre puede recibir un carro.
            bool puedeUsarse = callejon.carros.vacia();

            // Si no esta vacio, el carro de arriba debe salir mas tarde.
            if (!puedeUsarse && callejon.carros.top(carroSuperior)) {
                puedeUsarse = carroSuperior.salidaMinutos > carro.salidaMinutos;
            }

            // Solo se agrega el carro cuando se cumple la regla y hay espacio.
            if (puedeUsarse && !callejon.carros.llena()) {
                callejon.carros.push(carro);
                resultado = "Estacionado en " + callejon.nombre;
                return true;
            }
        }

        // Ningun callejon sirve, asi que el carro queda en la pila enlazada.
        desborde.push(carro);
        resultado = "Estacionado en la zona de desborde";
        return true;
    }

    // Encuentra y retira una placa. Los carros que bloquean se guardan aparte.
    bool retirar(const std::string& placa, std::string& resultado) {
        for (Callejon& callejon : callejones) {
            PilaEstatica auxiliar;
            Carro actual;
            bool encontrado = false;

            // Saca carros hasta encontrar el pedido o vaciar este callejon.
            while (callejon.carros.pop(actual)) {
                if (actual.placa == placa) {
                    encontrado = true;
                    break;
                }

                // Este carro estorbaba; guardarlo en la auxiliar cuenta un movimiento.
                auxiliar.push(actual);
                ++movimientos;
            }

            // Regresa a su callejon los carros que se habian apartado.
            while (auxiliar.pop(actual)) {
                callejon.carros.push(actual);
                ++movimientos;
            }

            // Si ya se encontro, no es necesario revisar los otros callejones.
            if (encontrado) {
                resultado = "Retirado del callejon " + callejon.nombre;
                return true;
            }
        }

        PilaEnlazada auxiliarDesborde;
        Carro actual;
        bool encontrado = false;

        // Si no estaba en un callejon, se busca en la zona de desborde.
        while (desborde.pop(actual)) {
            if (actual.placa == placa) {
                encontrado = true;
                break;
            }

            // Aparta cada carro que estaba encima del que se quiere retirar.
            auxiliarDesborde.push(actual);
            ++movimientos;
        }

        // Devuelve a la pila los carros apartados, contando cada regreso.
        while (auxiliarDesborde.pop(actual)) {
            desborde.push(actual);
            ++movimientos;
        }

        // Informa si la placa se retiro o no estaba en el parqueo.
        if (encontrado) {
            resultado = "Retirado de la zona de desborde";
            return true;
        }

        resultado = "No se encontro la placa " + placa;
        return false;
    }

    // Permite consultar el total acumulado de movimientos.
    int totalMovimientos() const {
        return movimientos;
    }

    // Permite consultar cuantos carros quedan en el desborde.
    int cantidadDesborde() const {
        return desborde.tamano();
    }

private:
    std::vector<Callejon> callejones;  // Pila estatica para cada callejon.
    PilaEnlazada desborde;             // Pila sin limite fijo para desborde.
    int movimientos;                   // Carros apartados o devueltos.
};

// Quita espacios que sobren antes o despues del texto.
std::string recortar(const std::string& texto) {
    const std::string espacios = " \t\r\n";
    const std::size_t inicio = texto.find_first_not_of(espacios);

    // Si solo habia espacios, devuelve una linea vacia.
    if (inicio == std::string::npos) {
        return "";
    }

    const std::size_t final = texto.find_last_not_of(espacios);
    return texto.substr(inicio, final - inicio + 1);
}

// Busca los archivos compartidos desde la raiz o desde la carpeta del rol.
std::string buscarDirectorioDatos() {
    const std::string directorios[] = {"datos", "..\\datos"};

    for (const std::string& directorio : directorios) {
        // Se comprueba que esten los tres archivos que necesita el programa.
        std::ifstream zonas(directorio + "\\zonas.txt");
        std::ifstream llegadas(directorio + "\\llegadas.txt");
        std::ifstream solicitudes(directorio + "\\solicitudes_salida.txt");

        if (zonas && llegadas && solicitudes) {
            return directorio;
        }
    }

    return "";
}

// Lee las zonas del archivo y guarda los nombres de los callejones.
bool cargarZonas(std::istream& archivo,
                 std::vector<std::string>& zonas,
                 std::string& error) {
    std::string linea;
    int numeroLinea = 0;

    while (std::getline(archivo, linea)) {
        ++numeroLinea;
        linea = recortar(linea);

        // Ignora renglones vacios y comentarios.
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        const std::size_t separador = linea.find('|');
        if (separador == std::string::npos) {
            // El formato sencillo tiene solo el nombre de la zona por linea.
            zonas.push_back(linea);
            continue;
        }

        // El formato compartido usa cinco columnas separadas por '|'.
        std::vector<std::string> columnas;
        std::istringstream fila(linea);
        std::string columna;

        while (std::getline(fila, columna, '|')) {
            columnas.push_back(recortar(columna));
        }

        // Una fila incompleta no se puede interpretar con seguridad.
        if (columnas.size() != 5) {
            error = "La linea " + std::to_string(numeroLinea) +
                    " de zonas.txt debe tener 5 columnas.";
            return false;
        }

        std::string tipo = columnas[2];
        std::transform(tipo.begin(), tipo.end(), tipo.begin(),
                       [](unsigned char caracter) {
                           return static_cast<char>(std::tolower(caracter));
                       });

        // Las zonas de otros tipos no son pilas de callejon para este rol.
        if (tipo == "callejon") {
            if (columnas[1].empty()) {
                error = "La linea " + std::to_string(numeroLinea) +
                        " de zonas.txt no tiene nombre de callejon.";
                return false;
            }

            zonas.push_back(columnas[1]);
        }
    }

    // Sin callejones no se puede iniciar el parqueo.
    if (zonas.empty()) {
        error = "zonas.txt no contiene callejones.";
        return false;
    }

    return true;
}

// Convierte una hora HH:MM a minutos desde el inicio del dia.
bool convertirHora(const std::string& texto, int& minutos) {
    std::istringstream entrada(texto);
    int horas;
    int mins;
    char separador;

    // Lee las horas, los dos puntos y los minutos.
    if (!(entrada >> horas >> separador >> mins) || separador != ':') {
        return false;
    }

    // No acepta texto adicional despues de la hora.
    std::string sobrante;
    if (entrada >> sobrante) {
        return false;
    }

    // Comprueba que sea una hora valida de 24 horas.
    if (horas < 0 || horas > 23 || mins < 0 || mins > 59) {
        return false;
    }

    // Guarda la hora como un solo numero para poder compararla.
    minutos = horas * 60 + mins;
    return true;
}

// Prueba pilas vacias, capacidad, desborde, retiros y lectura de zonas.
void ejecutarPruebas() {
    Carro carro;

    // Una pila vacia no puede sacar ningun carro.
    PilaEstatica estatica;
    assert(estatica.vacia());
    assert(!estatica.pop(carro));

    // Llena la pila estatica y comprueba que no acepte un carro extra.
    for (int indice = 0; indice < PilaEstatica::CAPACIDAD; ++indice) {
        assert(estatica.push(Carro{"TEST" + std::to_string(indice), 600}));
    }

    assert(estatica.llena());
    assert(!estatica.push(Carro{"LLENA", 700}));

    // Comprueba que la pila enlazada pueda agregar y sacar un carro.
    PilaEnlazada enlazada;
    assert(enlazada.vacia());
    assert(!enlazada.pop(carro));
    assert(enlazada.push(Carro{"ENLACE", 800}));
    assert(enlazada.pop(carro));
    assert(enlazada.vacia());

    // El primer carro bloquea al segundo; retirarlo requiere apartar y regresar uno.
    Parqueo parqueoPrueba({"PRUEBA"});
    std::string resultado;

    assert(parqueoPrueba.estacionar(Carro{"CARRO-A", 15 * 60}, resultado));
    assert(parqueoPrueba.estacionar(Carro{"CARRO-B", 14 * 60}, resultado));
    assert(parqueoPrueba.retirar("CARRO-A", resultado));
    assert(parqueoPrueba.totalMovimientos() == 2);

    // Cuando el callejon alcanza su capacidad, el siguiente carro va al desborde.
    Parqueo parqueoDesborde({"UNICO"});
    for (int indice = 0; indice < PilaEstatica::CAPACIDAD + 1; ++indice) {
        const std::string placa = "AUTO" + std::to_string(indice);
        const int salida = 1000 - indice;
        assert(parqueoDesborde.estacionar(Carro{placa, salida}, resultado));
    }

    assert(parqueoDesborde.cantidadDesborde() == 1);

    // Comprueba que del formato compartido solo se lea el tipo Callejon.
    std::istringstream zonasCompartidas(
        "# id|nombre|tipo|capacidad|ocupados\n"
        "Z-01|Entrada|Callejon|5|2\n"
        "Z-02|Patio|Zona|10|3\n");
    std::vector<std::string> zonas;
    std::string error;
    assert(cargarZonas(zonasCompartidas, zonas, error));
    assert(zonas.size() == 1);
    assert(zonas[0] == "Entrada");

    std::cout << "Pruebas de casos limite: OK\n";
}

int main() {
    // Ejecuta las pruebas internas antes de procesar los archivos reales.
    ejecutarPruebas();

    // Encuentra donde estan las entradas compartidas del proyecto.
    const std::string directorioDatos = buscarDirectorioDatos();
    if (directorioDatos.empty()) {
        std::cerr << "No se encontraron zonas.txt, llegadas.txt y "
                     "solicitudes_salida.txt en datos ni ..\\datos.\n";
        return 1;
    }

    // Abre las entradas que aportan los otros roles.
    std::ifstream archivoZonas(directorioDatos + "\\zonas.txt");
    std::ifstream archivoLlegadas(directorioDatos + "\\llegadas.txt");
    std::ifstream archivoSolicitudes(
        directorioDatos + "\\solicitudes_salida.txt");

    if (!archivoZonas || !archivoLlegadas || !archivoSolicitudes) {
        std::cerr << "No se pudieron abrir los archivos de datos.\n";
        return 1;
    }

    // Convierte el archivo de zonas en la lista de callejones del parqueo.
    std::vector<std::string> zonas;
    std::string errorZonas;
    if (!cargarZonas(archivoZonas, zonas, errorZonas)) {
        std::cerr << errorZonas << '\n';
        return 1;
    }

    // Crea o reemplaza el archivo donde se guardara el resultado.
    std::ofstream archivoMovimientos(
        directorioDatos + "\\movimientos.txt");
    if (!archivoMovimientos) {
        std::cerr << "No se pudo crear " << directorioDatos
                  << "\\movimientos.txt.\n";
        return 1;
    }

    Parqueo parqueo(zonas);
    std::string linea;

    // Procesa las llegadas con formato placa;hora.
    while (std::getline(archivoLlegadas, linea)) {
        linea = recortar(linea);

        // Salta renglones vacios o comentarios.
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        // La placa y la hora deben estar separadas por punto y coma.
        const std::size_t separador = linea.find(';');
        if (separador == std::string::npos) {
            archivoMovimientos << "Llegada invalida: " << linea << '\n';
            continue;
        }

        const std::string placa = recortar(linea.substr(0, separador));
        const std::string hora = recortar(linea.substr(separador + 1));
        int salidaMinutos;

        // Registra el problema y continua si el formato o la hora no sirven.
        if (placa.empty() || !convertirHora(hora, salidaMinutos)) {
            archivoMovimientos << "Llegada invalida: " << linea << '\n';
            continue;
        }

        // Estaciona el carro y deja constancia del resultado.
        std::string resultado;
        parqueo.estacionar(Carro{placa, salidaMinutos}, resultado);
        archivoMovimientos << "Llegada " << placa << ": " << resultado << '\n';
    }

    // Atiende las placas solicitadas y anota los movimientos de cada retiro.
    while (std::getline(archivoSolicitudes, linea)) {
        const std::string placa = recortar(linea);

        // Salta renglones sin placa y comentarios.
        if (placa.empty() || placa[0] == '#') {
            continue;
        }

        std::string resultado;
        // Se compara el total antes y despues para saber el costo de este retiro.
        const int movimientosAntes = parqueo.totalMovimientos();
        const bool encontrado = parqueo.retirar(placa, resultado);
        const int movimientosOperacion =
            parqueo.totalMovimientos() - movimientosAntes;

        archivoMovimientos << "Salida " << placa << ": " << resultado
                           << "; movimientos de carros: "
                           << movimientosOperacion << '\n';

        // Un aviso en consola ayuda a detectar solicitudes con una placa incorrecta.
        if (!encontrado) {
            std::cerr << "Aviso: no se encontro la placa " << placa << ".\n";
        }
    }

    // Guarda el total de carros movidos durante todos los retiros.
    archivoMovimientos << "Total de movimientos: "
                       << parqueo.totalMovimientos() << '\n';

    // Verifica que el archivo se haya escrito sin errores.
    if (!archivoMovimientos) {
        std::cerr << "Ocurrio un error al escribir movimientos.txt.\n";
        return 1;
    }

    // Confirma en pantalla donde quedo el resultado.
    std::cout << "Proceso terminado. Revisa "
              << directorioDatos << "\\movimientos.txt\n";
    return 0;
}