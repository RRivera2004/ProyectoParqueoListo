#include "Archivos.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

std::string recortar(const std::string& texto) {
    const std::string espacios = " \t\r\n";
    const std::size_t inicio = texto.find_first_not_of(espacios);

    if (inicio == std::string::npos) {
        return "";  // Solo habia espacios.
    }

    const std::size_t final = texto.find_last_not_of(espacios);
    return texto.substr(inicio, final - inicio + 1);
}

// Usa getline con el separador para cortar la linea, como pide el contrato.
std::vector<std::string> separar(const std::string& linea, char separador) {
    std::vector<std::string> columnas;
    std::istringstream fila(linea);
    std::string columna;

    while (std::getline(fila, columna, separador)) {
        columnas.push_back(recortar(columna));
    }
    return columnas;
}

std::string buscarDirectorioDatos() {
    const std::string directorios[] = {"datos", "../datos"};

    for (const std::string& directorio : directorios) {
        std::ifstream zonas(directorio + "/zonas.txt");
        if (zonas) {
            return directorio;
        }
    }
    return "";
}

bool convertirHora(const std::string& texto, int& minutos) {
    std::istringstream entrada(texto);
    int horas;
    int mins;
    char separador;

    // Lee las horas, los dos puntos y los minutos.
    if (!(entrada >> horas >> separador >> mins) || separador != ':') {
        return false;
    }

    // No acepta texto de mas despues de la hora.
    std::string sobrante;
    if (entrada >> sobrante) {
        return false;
    }

    if (horas < 0 || horas > 23 || mins < 0 || mins > 59) {
        return false;
    }

    minutos = horas * 60 + mins;  // Un solo numero para poder comparar con >.
    return true;
}

bool cargarZonas(std::istream& archivo, std::vector<std::string>& callejones,
                 std::string& error) {
    std::string linea;
    int numeroLinea = 0;

    while (std::getline(archivo, linea)) {
        ++numeroLinea;
        linea = recortar(linea);

        if (linea.empty() || linea[0] == '#') {
            continue;  // Encabezado, comentario o linea vacia.
        }

        // Formato sencillo: solo el nombre del callejon.
        if (linea.find('|') == std::string::npos) {
            callejones.push_back(linea);
            continue;
        }

        // Formato del contrato: id|nombre|tipo|capacidad|ocupados.
        const std::vector<std::string> columnas = separar(linea, '|');
        if (columnas.size() != 5) {
            error = "La linea " + std::to_string(numeroLinea) +
                    " de zonas.txt debe tener 5 columnas.";
            return false;
        }

        std::string tipo = columnas[2];
        std::transform(tipo.begin(), tipo.end(), tipo.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        // Las zonas de otro tipo (Zona, Desborde, Temporal) no son callejones.
        if (tipo == "callejon") {
            if (columnas[1].empty()) {
                error = "La linea " + std::to_string(numeroLinea) +
                        " de zonas.txt no tiene nombre de callejon.";
                return false;
            }
            callejones.push_back(columnas[1]);
        }
    }

    if (callejones.empty()) {
        error = "zonas.txt no contiene callejones.";
        return false;
    }
    return true;
}

void cargarLlegadas(std::istream& archivo, std::vector<Carro>& llegadas,
                    std::vector<std::string>& invalidas) {
    std::string linea;

    while (std::getline(archivo, linea)) {
        linea = recortar(linea);
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        // El Rol 1 usa ';'. Tambien se acepta '|', el separador del contrato.
        const char separador = linea.find(';') != std::string::npos ? ';' : '|';
        const std::vector<std::string> columnas = separar(linea, separador);

        int salida = 0;
        if (columnas.size() < 2 || columnas.front().empty() ||
            !convertirHora(columnas.back(), salida)) {
            invalidas.push_back(linea);
            continue;
        }

        llegadas.push_back(Carro{columnas.front(), salida});
    }
}

void cargarSolicitudes(std::istream& archivo, std::vector<std::string>& placas) {
    std::string linea;

    while (std::getline(archivo, linea)) {
        linea = recortar(linea);
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        const char separador = linea.find(';') != std::string::npos ? ';' : '|';
        const std::string placa = separar(linea, separador).front();
        if (!placa.empty()) {
            placas.push_back(placa);
        }
    }
}
