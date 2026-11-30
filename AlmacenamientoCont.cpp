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

void renderizarInterfaz(int seleccion, const vector<string>& opciones) {
    cout << "\033[2J\033[?25l";

    dibujarCaja(1, 1, 18, 70, "GestCont");
    dibujarCaja(3, 3, 10, 40, "CATEGORIAS");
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
    cout << GRIS << "[↑/↓] Mover   [Enter] Seleccionar   [q] Salir" << RESET;

    cout << flush;
}

void setEcoTerminal(bool activar) {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    if (activar) {
        tty.c_lflag |= ECHO;   // Vuelve a mostrar lo que escribes
    } else {
        tty.c_lflag &= ~ECHO;  // Oculta lo que escribes en pantalla
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}



int main() {
    cout << "\033[2J\033[3J\033[H" << flush;
    int intent=0;
    string tclave;
    while(tclave != CLAVE){
        cout<<"Ingrese Clave:";
        setEcoTerminal(false);
        getline(cin, tclave);
        setEcoTerminal(true);
        intent++;
        cout << "\033[2J\033[3J\033[H" << flush;
        if(intent == 5){
            cout<<"LIMITE ALCANZADO..."<<endl;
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
        renderizarInterfaz(seleccion, inicio);
        char tecla = leerTecla();

        if (tecla == 'q' || tecla == 'Q') {
            break;
        } else if (tecla == '\n') {
            if(seleccion == 1){
                renderizarInterfaz(seleccion, categ);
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