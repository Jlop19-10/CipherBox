#include "formato.h"
#include <fstream>
#include <cassert>
#include <iostream>

int main() {
    Archivo a;
    a.cabecera.kdfOps = 3; a.cabecera.kdfMemKiB = 65536;
    for (size_t i = 0; i < SALT_LEN; ++i) a.cabecera.salt[i] = (uint8_t)i;
    for (int k = 0; k < 3; ++k) {
        RegistroCifrado r;
        for (size_t i = 0; i < NONCE_LEN; ++i) r.nonce[i] = (uint8_t)(k * 10 + i);
        r.datos.assign(20 + k, (uint8_t)(0xA0 + k));
        a.registros.push_back(r);
    }

    std::string err;
    assert(escribirArchivo("/tmp/prueba.dat", a, err));

    Archivo b;
    assert(leerArchivo("/tmp/prueba.dat", b, err));
    assert(b.registros.size() == 3);
    assert(b.cabecera.kdfMemKiB == 65536);
    assert(b.cabecera.salt == a.cabecera.salt);
    for (int k = 0; k < 3; ++k) {
        assert(b.registros[k].nonce == a.registros[k].nonce);
        assert(b.registros[k].datos == a.registros[k].datos);
    }

    // Archivo truncado debe fallar limpiamente, sin crashear
    { std::ofstream f("/tmp/trunc.dat", std::ios::binary); f << "GESTCONT"; }
    Archivo c;
    assert(!leerArchivo("/tmp/trunc.dat", c, err));

    std::cout << "OK: formato ida y vuelta\n";
}