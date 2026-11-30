#pragma once
#include <string>
#include <vector>

// Colores ANSI
inline const std::string RESET  = "\033[0m";
inline const std::string VERDE  = "\033[1;32m";
inline const std::string GRIS   = "\033[90m";
inline const std::string BLANCO = "\033[1;37m";

void dibujarCaja(int fila, int col, int alto, int ancho,
                 const std::string& titulo = "");

void limpiarPanelLateral();

void renderizarInterfaz(int seleccion,
                        const std::vector<std::string>& opciones,
                        const std::string& tituloPanel,
                        const std::string& ayudaInferior);