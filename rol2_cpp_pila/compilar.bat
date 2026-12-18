@echo off
rem Compila el Rol 2 con el g++ de MSYS2 (UCRT64). Doble clic o ejecutar desde la terminal.
cd /d "%~dp0"
set PATH=C:\msys64\ucrt64\bin;%PATH%
g++ -std=c++17 -Wall -Wextra -O2 -static main.cpp Parqueo.cpp PilaEstatica.cpp PilaEnlazada.cpp Archivos.cpp Pruebas.cpp ExperimentoBigO.cpp -o parqueo.exe
if errorlevel 1 (
    echo.
    echo *** Hubo errores al compilar ***
    pause
    exit /b 1
)
echo Compilado: parqueo.exe
pause
