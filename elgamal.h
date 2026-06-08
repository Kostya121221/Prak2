#pragma once

#include <string>
#include <vector>
#include <cstdint>

// Структура для хранения зашифрованной пары блоков
struct CipherPair {
    int64_t a;
    int64_t b;
};

// Генерация параметров ключей получателя
void generateElGamalKeys(int64_t &p, int64_t &g, int64_t &x, int64_t &y);

// Консольный 
std::vector<CipherPair> encryptStringElGamal(const std::string &text, int64_t p, int64_t g, int64_t y);
std::string decryptStringElGamal(const std::vector<CipherPair> &cipher, int64_t p, int64_t x);

// Бинарный 
void encryptFileElGamal(const std::string &srcPath, const std::string &destPath, int64_t p, int64_t g, int64_t y);
void decryptFileElGamal(const std::string &srcPath, const std::string &destPath, int64_t p, int64_t x);

void runManInTheMiddleAttack();