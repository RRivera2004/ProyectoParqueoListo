#pragma once

#include "Carro.h"

#include <istream>
#include <string>
#include <vector>

// Funciones para leer y escribir los archivos de la carpeta datos/.
// Formato del contrato: una linea por registro, columnas separadas por '|'
// y la primera linea empieza con '#'. Las lineas vacias y con '#' se ignoran.

// Quita espacios, tabuladores y '\r' al inicio y al final del texto.
std::string recortar(const std::string& texto);

// Corta una linea en columnas usando el separador indicado.
std::vector<std::string> separar(const std::string& linea, char separador);

// Devuelve "datos" o "../datos" (donde este zonas.txt), o "" si no se encuentra.
// Asi el programa funciona desde la raiz del proyecto o desde rol2_cpp_pila.
std::string buscarDirectorioDatos();

// Convierte "HH:MM" en minutos desde medianoche. false si la hora no es valida.
bool convertirHora(const std::string& texto, int& minutos);

// Lee datos/zonas.txt (del Rol 3). Acepta el formato del contrato
// id|nombre|tipo|capacidad|ocupados (solo toma las filas de tipo Callejon)
// o un nombre de callejon por linea.
bool cargarZonas(std::istream& archivo, std::vector<std::string>& callejones,
                 std::string& error);

// Lee datos/llegadas.txt (del Rol 1): placa;HH:MM o placa|HH:MM.
// Las lineas que no se entienden se guardan en invalidas.
void cargarLlegadas(std::istream& archivo, std::vector<Carro>& llegadas,
                    std::vector<std::string>& invalidas);

// Lee datos/solicitudes_salida.txt (del Rol 1): una placa por linea
// (si la linea tiene columnas, la placa es la primera).
void cargarSolicitudes(std::istream& archivo, std::vector<std::string>& placas);
