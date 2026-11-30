#include "terminal.h"
#include <iostream>
#include <cstdlib>

#ifdef _WIN32
// ---------- WINDOWS ----------
#include <windows.h>
#include <conio.h>

void terminalIniciar() {
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (GetConsoleMode(h, &modo))
        SetConsoleMode(h, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}
void terminalRestaurar() { std::cout << "\033[?25h\033[0m" << std::flush; }

EventoTecla leerTecla() {
    int c = _getch();
    if (c == 0 || c == 0xE0) {                 // tecla especial
        switch (_getch()) {
            case 72: return {Tecla::Arriba, 0};
            case 80: return {Tecla::Abajo, 0};
            case 75: return {Tecla::Izquierda, 0};
            case 77: return {Tecla::Derecha, 0};
            default: return {};
        }
    }
    if (c == '\r' || c == '\n') return {Tecla::Enter, 0};
    if (c == 27)                return {Tecla::Escape, 0};
    if (c == 8)                 return {Tecla::Retroceso, 0};
    return {Tecla::Caracter, (char)c};
}

#else
// ---------- LINUX / MACOS ----------
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>

static termios g_original;
static bool g_iniciado = false;

void terminalRestaurar() {
    if (g_iniciado) tcsetattr(STDIN_FILENO, TCSANOW, &g_original);
    std::cout << "\033[?25h\033[0m" << std::flush;
}
void terminalIniciar() {
    tcgetattr(STDIN_FILENO, &g_original);
    termios raw = g_original;
    raw.c_lflag &= ~(ICANON | ECHO);           // sin Enter y sin eco; Ctrl+C sigue activo
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    g_iniciado = true;
    std::atexit(terminalRestaurar);            // restaura la terminal pase lo que pase
}

static bool hayMasBytes(int ms) {
    fd_set fds; FD_ZERO(&fds); FD_SET(STDIN_FILENO, &fds);
    timeval tv{0, ms * 1000};
    return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0;
}

EventoTecla leerTecla() {
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) <= 0) return {};
    if (c == 27) {
        if (!hayMasBytes(50)) return {Tecla::Escape, 0};   // Esc solo: ya no se bloquea
        char a = 0, b = 0;
        if (read(STDIN_FILENO, &a, 1) <= 0) return {};
        if (read(STDIN_FILENO, &b, 1) <= 0) return {};
        if (a == '[') {
            if (b == 'A') return {Tecla::Arriba, 0};
            if (b == 'B') return {Tecla::Abajo, 0};
            if (b == 'C') return {Tecla::Derecha, 0};
            if (b == 'D') return {Tecla::Izquierda, 0};
        }
        return {};
    }
    if (c == '\n' || c == '\r') return {Tecla::Enter, 0};
    if (c == 127 || c == 8)     return {Tecla::Retroceso, 0};
    return {Tecla::Caracter, c};
}
#endif

// ---------- COMUN ----------
void moverCursor(int fila, int col) { std::cout << "\033[" << fila << ";" << col << "H"; }
void limpiarPantalla() { std::cout << "\033[2J\033[3J\033[H" << std::flush; }

std::string leerClaveOculta(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string clave;
    while (true) {
        EventoTecla e = leerTecla();
        if (e.tipo == Tecla::Enter) break;
        if (e.tipo == Tecla::Retroceso) { if (!clave.empty()) clave.pop_back(); }
        else if (e.tipo == Tecla::Caracter) clave.push_back(e.c);
    }
    std::cout << "\n";
    return clave;
}