#include "terminal.h"
#include "ui.h"
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>

using namespace std;

const string CLAVE = "JL0P19";   // TEMPORAL: se elimina en la sesion 4

// Devuelve true si el usuario pidio salir del programa (q), false si solo volvio (v / Esc)
bool submenuCategorias(const vector<string>& categ, const string& titulo,
                       const string& ayuda, const string& prefijo,
                       const string& mensaje) {
    int sel = 0;
    int total = (int)categ.size();

    while (true) {
        renderizarInterfaz(sel, categ, titulo, ayuda);
        EventoTecla t = leerTecla();

        if (t.tipo == Tecla::Caracter && (t.c == 'q' || t.c == 'Q')) return true;
        if (t.tipo == Tecla::Escape ||
            (t.tipo == Tecla::Caracter && (t.c == 'v' || t.c == 'V'))) return false;

        if (t.tipo == Tecla::Arriba)      sel = (sel - 1 + total) % total;
        else if (t.tipo == Tecla::Abajo)  sel = (sel + 1) % total;
        else if (t.tipo == Tecla::Enter) {
            limpiarPanelLateral();
            moverCursor(5, 46);
            cout << VERDE << prefijo << categ[sel] << RESET;
            moverCursor(7, 46);
            cout << GRIS << mensaje << RESET;
            moverCursor(10, 46);
            cout << BLANCO << "[v] Regresar" << RESET << flush;

            while (true) {
                EventoTecla e = leerTecla();
                if (e.tipo == Tecla::Escape ||
                    (e.tipo == Tecla::Caracter && (e.c == 'v' || e.c == 'V'))) break;
                if (e.tipo == Tecla::Caracter && (e.c == 'q' || e.c == 'Q')) return true;
            }
        }
    }
}

// Devuelve true si se autentico, false si se agotaron los intentos
bool login() {
    for (int intento = 1; intento <= 5; ++intento) {
        string clave = leerClaveOculta("Ingrese Clave: ");
        limpiarPantalla();
        if (clave == CLAVE) return true;
        cout << "Clave incorrecta (" << intento << "/5)\n";
    }
    cout << "LIMITE ALCANZADO..." << endl;
    this_thread::sleep_for(chrono::seconds(5));
    limpiarPantalla();
    return false;
}

int main() {
    terminalIniciar();
    limpiarPantalla();

    if (!login()) return 0;

    vector<string> inicio = { "Registrar Nueva Clave", "Ver Todos Los Registros", "Salir" };
    vector<string> categ  = { "Bancos", "Paginas", "Aplicaciones", "Juegos" };

    int sel = 0;
    int total = (int)inicio.size();

    while (true) {
        renderizarInterfaz(sel, inicio, "INICIO",
                           "[↑/↓] Mover   [Enter] Seleccionar   [q] Salir");
        EventoTecla t = leerTecla();

        if (t.tipo == Tecla::Caracter && (t.c == 'q' || t.c == 'Q')) break;

        if (t.tipo == Tecla::Arriba)      sel = (sel - 1 + total) % total;
        else if (t.tipo == Tecla::Abajo)  sel = (sel + 1) % total;
        else if (t.tipo == Tecla::Enter) {
            if (sel == 0) {
                if (submenuCategorias(categ, "ELEGIR CATEGORIA",
                        "[↑/↓] Mover   [Enter] Registrar   [v] Volver   [q] Salir",
                        "Nueva en: ", "Guardado temporal.")) break;
            } else if (sel == 1) {
                if (submenuCategorias(categ, "CATEGORIAS",
                        "[↑/↓] Mover   [Enter] Abrir   [v] Volver   [q] Salir",
                        "", "Sin registros aun.")) break;
            } else {
                break;
            }
        }
    }

    limpiarPantalla();
    terminalRestaurar();
    return 0;
}