#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdint>
#include <termios.h>
#include <unistd.h>
#include <chrono>
#include <thread>

using namespace std;

const string RESET  = "\033[0m";
const string VERDE  = "\033[1;32m";
const string GRIS   = "\033[90m";
const string BLANCO = "\033[1;37m";
const string CLAVE  = "JL0P19";

char leerTecla() {
    struct termios vieja, nueva;
    tcgetattr(STDIN_FILENO, &vieja);
    nueva = vieja;
    nueva.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &nueva);
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) < 0) c = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &vieja);
    return c;
}

void moverCursor(int fila, int col) {
    cout << "\033[" << fila << ";" << col << "H";
}

void dibujarCaja(int fila, int col, int alto, int ancho, const string& titulo = "") {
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

void renderizarInterfaz(int seleccion, const vector<string>& opciones, const string& tituloPanel, const string& ayudaInferior) {
    cout << "\033[2J\033[?25l";

    dibujarCaja(1, 1, 18, 70, "GestCont");
    dibujarCaja(3, 3, 10, 40, tituloPanel);
    dibujarCaja(3, 44, 10, 25, "PANEL LATERAL");

    for (size_t i = 0; i < opciones.size(); ++i) {
        moverCursor(5 + i, 5);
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

void setEcoTerminal(bool activar) {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    if (activar) {
        tty.c_lflag |= ECHO;
    } else {
        tty.c_lflag &= ~ECHO;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}

bool entrarSubmenuCategorias(const vector<string>& categ) {
    int selCat = 0;
    int totalCat = (int)categ.size();

    while (true) {
        renderizarInterfaz(selCat, categ, "CATEGORIAS", "[↑/↓] Mover   [Enter] Abrir   [v] Volver   [q] Salir");
        char tecla = leerTecla();

        if (tecla == 'q' || tecla == 'Q') {
            return true;
        } else if (tecla == 'v' || tecla == 'V') {
            return false;
        } else if (tecla == '\n') {
            limpiarPanelLateral();
            moverCursor(5, 46);
            cout << VERDE << categ[selCat] << RESET;
            moverCursor(7, 46);
            cout << GRIS << "Sin registros aun." << RESET;
            moverCursor(10, 46);
            cout << BLANCO << "[v] Regresar" << RESET << flush;

            while (true) {
                char t = leerTecla();
                if (t == 'v' || t == 'V') break;
                if (t == 'q' || t == 'Q') return true;
            }
        } else if (tecla == '\033') {
            char corchete = leerTecla();
            char direccion = leerTecla();
            if (corchete == '[') {
                if (direccion == 'A') {
                    selCat = (selCat - 1 + totalCat) % totalCat;
                } else if (direccion == 'B') {
                    selCat = (selCat + 1) % totalCat;
                }
            }
        }
    }
}

bool entrarRegistroClave(const vector<string>& categ) {
    int selCat = 0;
    int totalCat = (int)categ.size();

    while (true) {
        renderizarInterfaz(selCat, categ, "ELEGIR CATEGORIA", "[↑/↓] Mover   [Enter] Registrar   [v] Volver   [q] Salir");
        char tecla = leerTecla();

        if (tecla == 'q' || tecla == 'Q') {
            return true;
        } else if (tecla == 'v' || tecla == 'V') {
            return false;
        } else if (tecla == '\n') {
            limpiarPanelLateral();
            moverCursor(5, 46);
            cout << VERDE << "Nueva en: " << categ[selCat] << RESET;
            moverCursor(7, 46);
            cout << GRIS << "Guardado temporal." << RESET;
            moverCursor(10, 46);
            cout << BLANCO << "[v] Regresar" << RESET << flush;

            while (true) {
                char t = leerTecla();
                if (t == 'v' || t == 'V') break;
                if (t == 'q' || t == 'Q') return true;
            }
        } else if (tecla == '\033') {
            char corchete = leerTecla();
            char direccion = leerTecla();
            if (corchete == '[') {
                if (direccion == 'A') {
                    selCat = (selCat - 1 + totalCat) % totalCat;
                } else if (direccion == 'B') {
                    selCat = (selCat + 1) % totalCat;
                }
            }
        }
    }
}

int main() {
    cout << "\033[2J\033[3J\033[H" << flush;
    int intent = 0;
    string tclave;
    while (tclave != CLAVE) {
        cout << "Ingrese Clave:";
        setEcoTerminal(false);
        getline(cin, tclave);
        setEcoTerminal(true);
        intent++;
        cout << "\033[2J\033[3J\033[H" << flush;
        if (intent == 5) {
            cout << "LIMITE ALCANZADO..." << endl;
            this_thread::sleep_for(chrono::seconds(5));
            cout << "\033[2J\033[3J\033[H" << flush;
            return 0;
        }
    }

    vector<string> inicio = {
        "Registrar Nueva Clave",
        "Ver Todos Los Registros",
        "Salir"
    };

    vector<string> categ = {
        "Bancos",
        "Paginas",
        "Aplicaciones",
        "Juegos"
    };

    int seleccion = 0;
    int totalInicio = (int)inicio.size();

    while (true) {
        renderizarInterfaz(seleccion, inicio, "INICIO", "[↑/↓] Mover   [Enter] Seleccionar   [q] Salir");
        char tecla = leerTecla();

        if (tecla == 'q' || tecla == 'Q') {
            break;
        } else if (tecla == '\n') {
            if (seleccion == 0) {
                if (entrarRegistroClave(categ)) break;
            } else if (seleccion == 1) {
                if (entrarSubmenuCategorias(categ)) break;
            } else if (seleccion == 2) {
                break;
            }
        } else if (tecla == '\033') {
            char corchete = leerTecla();
            char direccion = leerTecla();
            if (corchete == '[') {
                if (direccion == 'A') {
                    seleccion = (seleccion - 1 + totalInicio) % totalInicio;
                } else if (direccion == 'B') {
                    seleccion = (seleccion + 1) % totalInicio;
                }
            }
        }
    }

    cout << "\033[2J\033[H\033[?25h" << flush;
    return 0;
}