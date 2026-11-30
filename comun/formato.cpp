#include "formato.h"
#include <fstream>

namespace {

constexpr uint32_t MAX_REGISTRO = 1u << 20;   // 1 MiB: tope contra archivos corruptos
constexpr uint32_t MAX_REGISTROS = 1u << 20;

void put16(std::vector<uint8_t>& b, uint16_t v) {
    b.push_back(v & 0xFF); b.push_back((v >> 8) & 0xFF);
}
void put32(std::vector<uint8_t>& b, uint32_t v) {
    for (int i = 0; i < 4; ++i) b.push_back((v >> (8 * i)) & 0xFF);
}

struct Lector {
    const std::vector<uint8_t>& b;
    size_t pos = 0;
    bool ok = true;

    bool hay(size_t n) { if (pos + n > b.size()) ok = false; return ok; }
    uint16_t u16() {
        if (!hay(2)) return 0;
        uint16_t v = b[pos] | (b[pos + 1] << 8); pos += 2; return v;
    }
    uint32_t u32() {
        if (!hay(4)) return 0;
        uint32_t v = 0;
        for (int i = 0; i < 4; ++i) v |= (uint32_t)b[pos + i] << (8 * i);
        pos += 4; return v;
    }
    template <size_t N> void arr(std::array<uint8_t, N>& a) {
        if (!hay(N)) return;
        for (size_t i = 0; i < N; ++i) a[i] = b[pos + i];
        pos += N;
    }
    void bytes(std::vector<uint8_t>& v, size_t n) {
        if (!hay(n)) return;
        v.assign(b.begin() + pos, b.begin() + pos + n); pos += n;
    }
};

} // namespace

bool leerArchivo(const std::string& ruta, Archivo& out, std::string& error) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f) { error = "No se pudo abrir el archivo"; return false; }
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(f)),
                              std::istreambuf_iterator<char>());

    Lector r{buf};
    std::array<uint8_t, 8> magic{};
    r.arr(magic);
    if (!r.ok || magic != FORMATO_MAGIC) { error = "Formato no reconocido"; return false; }

    Archivo a;
    a.cabecera.version = r.u16();
    if (r.ok && a.cabecera.version != FORMATO_VERSION) {
        error = "Version no soportada"; return false;
    }
    a.cabecera.kdfOps = r.u32();
    a.cabecera.kdfMemKiB = r.u32();
    r.arr(a.cabecera.salt);
    r.arr(a.cabecera.verifNonce);
    r.arr(a.cabecera.verifData);
    uint32_t n = r.u32();
    if (!r.ok) { error = "Cabecera incompleta"; return false; }
    if (n > MAX_REGISTROS) { error = "Archivo corrupto"; return false; }

    for (uint32_t i = 0; i < n; ++i) {
        RegistroCifrado reg;
        uint32_t len = r.u32();
        if (!r.ok || len > MAX_REGISTRO) { error = "Archivo corrupto"; return false; }
        r.arr(reg.nonce);
        r.bytes(reg.datos, len);
        if (!r.ok) { error = "Archivo truncado"; return false; }
        a.registros.push_back(std::move(reg));
    }
    out = std::move(a);
    return true;
}

bool escribirArchivo(const std::string& ruta, const Archivo& in, std::string& error) {
    std::vector<uint8_t> b;
    b.insert(b.end(), FORMATO_MAGIC.begin(), FORMATO_MAGIC.end());
    put16(b, in.cabecera.version);
    put32(b, in.cabecera.kdfOps);
    put32(b, in.cabecera.kdfMemKiB);
    b.insert(b.end(), in.cabecera.salt.begin(), in.cabecera.salt.end());
    b.insert(b.end(), in.cabecera.verifNonce.begin(), in.cabecera.verifNonce.end());
    b.insert(b.end(), in.cabecera.verifData.begin(), in.cabecera.verifData.end());
    put32(b, (uint32_t)in.registros.size());
    for (const auto& r : in.registros) {
        put32(b, (uint32_t)r.datos.size());
        b.insert(b.end(), r.nonce.begin(), r.nonce.end());
        b.insert(b.end(), r.datos.begin(), r.datos.end());
    }

    std::ofstream f(ruta, std::ios::binary | std::ios::trunc);
    if (!f) { error = "No se pudo crear el archivo"; return false; }
    f.write(reinterpret_cast<const char*>(b.data()), (std::streamsize)b.size());
    if (!f) { error = "Error al escribir"; return false; }
    return true;
}