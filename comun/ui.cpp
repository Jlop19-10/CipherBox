#include "ui.h"
#include "terminal.h"
#include <iostream>

using namespace std;

void dibujarCaja(int fila, int col, int alto, int ancho, const string& titulo) {
    moverCursor(fila, col);
    cout << GRIS << "┌";
    if (!titulo.empty()) {
        cout << "─ " << BLANCO << titulo << GRIS << " ";
        for (int i = 0; i < ancho - (int)titulo.size() - 5; ++i) cout << "─";
    } else {
        for (int i = 0; i < ancho - 2; ++i) cout << "─";
    }
    cout << "┐";

    for (int r = 1; r < alto - 1; ++r) {
        moverCursor(fila + r, col);
        cout << "│";
        moverCursor(fila + r, col + ancho - 1);
        cout << "│";
    }

    moverCursor(fila + alto - 1, col);
    cout << "└";
    for (int i = 0; i < ancho - 2; ++i) cout << "─";
    cout << "┘" << RESET;
}

void limpiarPanelLateral() {
    for (int fila = 5; fila <= 11; ++fila) {
        moverCursor(fila, 46);
        cout << string(21, ' ');
    }
}

void renderizarInterfaz(int seleccion, const vector<string>& opciones,
                        const string& tituloPanel, const string& ayudaInferior) {
    cout << "\033[2J\033[?25l";

    dibujarCaja(1, 1, 18, 70, "GestCont");
    dibujarCaja(3, 3, 10, 40, tituloPanel);
    dibujarCaja(3, 44, 10, 25, "PANEL LATERAL");

    for (size_t i = 0; i < opciones.size(); ++i) {
        moverCursor(5 + (int)i, 5);
        if ((int)i == seleccion) {
            cout << VERDE << "▶ " << opciones[i] << RESET;
        } else {
            cout << "  " << GRIS << opciones[i] << RESET;
        }
    }

    moverCursor(5, 46);
    cout << GRIS << "(vacio)" << RESET;

    dibujarCaja(13, 3, 4, 66);
    moverCursor(14, 5);
    cout << GRIS << ayudaInferior << RESET;

    cout << flush;
}