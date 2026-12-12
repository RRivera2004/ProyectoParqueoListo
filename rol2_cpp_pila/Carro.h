#pragma once

#include <string>

// Datos que necesitamos para identificar un carro y saber cuando debe salir.
struct Carro {
    std::string placa;       // Numero o letras de la placa.
    int salidaMinutos = 0;   // Hora de salida convertida a minutos del dia.
};