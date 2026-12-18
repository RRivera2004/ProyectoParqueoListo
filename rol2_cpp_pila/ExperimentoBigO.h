#pragma once

#include <string>

// Experimento Big O: mide el tiempo de push, pop y contiene en PilaEstatica y
// PilaEnlazada con tres tamanos de n (1 000, 10 000 y 100 000).
// Muestra la tabla y una grafica en consola y guarda los datos en archivoCsv.
void ejecutarExperimentoBigO(const std::string& archivoCsv);
