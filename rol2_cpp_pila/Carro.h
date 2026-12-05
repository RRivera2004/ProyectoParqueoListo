#pragma once

#include <string>

// Guarda la placa y la hora estimada de salida en minutos desde medianoche.
struct Carro {
    std::string placa;
    int salidaMinutos = 0;
};