#pragma once

#include <string>

// Datos que necesitamos para identificar un carro y saber cuando debe salir.
struct Carro {
    std::string placa;       // Numero o letras de la placa.
    int salidaMinutos = 0;   // Hora de salida convertida a minutos del dia.
};

// Convierte minutos del dia (por ejemplo 1080) al texto HH:MM (18:00).
inline std::string horaTexto(int minutos) {
    const int horas = minutos / 60;
    const int mins = minutos % 60;
    std::string texto;
    texto += static_cast<char>('0' + horas / 10);
    texto += static_cast<char>('0' + horas % 10);
    texto += ':';
    texto += static_cast<char>('0' + mins / 10);
    texto += static_cast<char>('0' + mins % 10);
    return texto;
}
