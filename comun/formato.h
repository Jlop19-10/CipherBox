#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

constexpr std::array<uint8_t, 8> FORMATO_MAGIC = {'G','E','S','T','C','O','N','T'};
constexpr uint16_t FORMATO_VERSION = 1;
constexpr size_t SALT_LEN   = 16;
constexpr size_t NONCE_LEN  = 12;
constexpr size_t VERIF_LEN  = 32;

struct Cabecera {
    uint16_t version = FORMATO_VERSION;
    uint32_t kdfOps = 0;
    uint32_t kdfMemKiB = 0;
    std::array<uint8_t, SALT_LEN>  salt{};
    std::array<uint8_t, NONCE_LEN> verifNonce{};
    std::array<uint8_t, VERIF_LEN> verifData{};
};

struct RegistroCifrado {
    std::array<uint8_t, NONCE_LEN> nonce{};
    std::vector<uint8_t> datos;      // cifrado + tag, opaco
};

struct Archivo {
    Cabecera cabecera;
    std::vector<RegistroCifrado> registros;
};

// Devuelve true si todo fue bien; si no, deja el motivo en 'error'.
bool leerArchivo(const std::string& ruta, Archivo& out, std::string& error);
bool escribirArchivo(const std::string& ruta, const Archivo& in, std::string& error);