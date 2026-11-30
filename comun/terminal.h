#pragma once
#include <string>

enum class Tecla { Ninguna, Arriba, Abajo, Izquierda, Derecha,
                   Enter, Escape, Retroceso, Caracter };

struct EventoTecla {
    Tecla tipo = Tecla::Ninguna;
    char  c    = 0;          // solo vale si tipo == Caracter
};

void terminalIniciar();      // llamar al arrancar el programa
void terminalRestaurar();    // llamar al salir
EventoTecla leerTecla();
std::string leerClaveOculta(const std::string& prompt);
void moverCursor(int fila, int col);
void limpiarPantalla();