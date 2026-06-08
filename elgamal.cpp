#include "elgamal.h"
#include "crypto_math.h"
#include <iostream>
#include <fstream>
#include <cstdint>

void generateElGamalKeys(int64_t &p, int64_t &g, int64_t &x, int64_t &y) {
    p = 2423; 
    g = 5;    
    x = 103;  
    
    y = powerBinary(g, x, p);
    
    std::cout << "\n=== Ключи системы Эль-Гамаля успешно инициализированы ===\n";
    std::cout << "Открытый ключ (p, g, y): (" << p << ", " << g << ", " << y << ")\n";
    std::cout << "Закрытый (секретный) ключ x: " << x << "\n";
}

std::vector<CipherPair> encryptStringElGamal(const std::string &text, int64_t p, int64_t g, int64_t y) {
    std::cout << "\n--- Шифрование строки из консоли по схеме Эль-Гамаля ---\n";
    std::vector<CipherPair> result;
    
    int64_t k = 151; 
    int64_t a = powerBinary(g, k, p); 
    int64_t y_k = powerBinary(y, k, p); 
    
    std::cout << "[Шифрование]: Сессионная константа а = " << a << ", общий множитель y^k = " << y_k << "\n";
    
    for (char c : text) {
        // приводим знаковвый char к беззнаковому uint8, потому что русские символы выходят из диапозона от 0 до 127, если не сделать байт беззнаковым байты отвечающие за кодировку русских символов будут отрицательными, это сломает логику. 
        uint8_t code = static_cast<uint8_t>(c);
        int64_t b = (code * y_k) % p; 
        result.push_back({a, b});
    }
    
    std::cout << "[Успех]: Текст зашифрован. Сформировано " << result.size() << " пар (a, b).\n";
    return result;
}

std::string decryptStringElGamal(const std::vector<CipherPair> &cipher, int64_t p, int64_t x) {
    std::cout << "\n--- Дешифрование строки в консоли по схеме Эль-Гамаля ---\n";
    if (cipher.empty()) return "";
    
    int64_t a = cipher[0].a;
    int64_t ax = powerBinary(a, x, p);     
    int64_t ax_inv = modInverse(ax, p);    
    
    std::cout << "[Дешифрование]: Общий делитель a^x = " << ax << ", его модульная инверсия = " << ax_inv << "\n";
    
    std::string decryptedText = "";
    for (const auto &pair : cipher) {
        int64_t M = (pair.b * ax_inv) % p;
        decryptedText += static_cast<char>(M);
    }
    
    return decryptedText;
}

void encryptFileElGamal(const std::string &srcPath, const std::string &destPath, int64_t p, int64_t g, int64_t y) {
    std::ifstream src(srcPath, std::ios::binary);
    std::ofstream dest(destPath, std::ios::binary);
    
    if (!src.is_open() || !dest.is_open()) {
        std::cout << "[Ошибка]: Не удалось открыть файлы для проведения операции!\n";
        return;
    }

    std::cout << "\n--- Шифрование файла: " << srcPath << " -> " << destPath << " ---\n";
    
    int64_t k = 151; 
    int64_t a = powerBinary(g, k, p);
    
    dest.write(reinterpret_cast<const char*>(&a), sizeof(a));
    
    char M;
    int64_t counter = 0;
    int64_t y_k = powerBinary(y, k, p);
    
    while (src.get(M)) {
        int64_t b = (static_cast<uint8_t>(M) * y_k) % p;
        dest.write(reinterpret_cast<const char*>(&b), sizeof(b));
        counter++;
    }
    
    std::cout << "[Успех]: Файл зашифрован. Обработано байт: " << counter << "\n";
    src.close();
    dest.close();
}

void decryptFileElGamal(const std::string &srcPath, const std::string &destPath, int64_t p, int64_t x) {
    std::ifstream src(srcPath, std::ios::binary);
    std::ofstream dest(destPath, std::ios::binary);
    
    if (!src.is_open() || !dest.is_open()) {
        std::cout << "[Ошибка]: Не удалось открыть файлы для дешифрования!\n";
        return;
    }

    std::cout << "\n--- Дешифрование файла: " << srcPath << " -> " << destPath << " ---\n";
    
    int64_t a = 0;
    src.read(reinterpret_cast<char*>(&a), sizeof(a)); 
    
    int64_t ax = powerBinary(a, x, p);
    int64_t ax_inv = modInverse(ax, p);
    
    int64_t b;
    int64_t counter = 0;
    while (src.read(reinterpret_cast<char*>(&b), sizeof(b))) {
        int64_t M = (b * ax_inv) % p;
        char outChar = static_cast<char>(M);
        dest.put(outChar);
        counter++;
    }
    
    std::cout << "[Успех]: Файл расшифрован. Записано байт: " << counter << "\n";
    src.close();
    dest.close();
}

void runManInTheMiddleAttack() {
    std::cout << "\n=========================================================\n";
    std::cout << "     ЭМУЛЯЦИЯ АТАКИ \"АТАКА ПОСЕРЕДИНЕ\" \n";
    std::cout << "=========================================================\n";

    // Шаг 1: Инициализация параметров Боба 
    int64_t p = 2423;
    int64_t g = 5;
    int64_t x_Bob = 103; 
    int64_t y_Bob = powerBinary(g, x_Bob, p); // Настоящий открытый ключ Боба (1030)

    std::cout << "[Шаг 1. Боб генерирует ключи]:\n";
    std::cout << "  - Модуль (p): " << p << ", Генератор (g): " << g << "\n";
    std::cout << "  - Открытый ключ Боба (y_Bob): " << y_Bob << "\n\n";

    // Вмешательство Мэллори (Злоумышленник)
    int64_t x_Mallory = 15; // Секретный ключ Мэллори
    int64_t y_Mallory = powerBinary(g, x_Mallory, p); // Фальшивый открытый ключ (1816)

    std::cout << "[Шаг 1. Вмешательство Мэллори]:\n";
    std::cout << "  * Мэллори перехватывает y_Bob (" << y_Bob << ") и сохраняет его.\n";
    std::cout << "  * Мэллори отправляет Алисе свой фальшивый ключ y_M: " << y_Mallory << "\n";
    std::cout << "  * Алиса уверена, что ключ " << y_Mallory << " принадлежит Бобу.\n\n";

    // Шаг 2: Алиса шифрует сообщение фальшивым ключом
    char originalMessage = 'H';
    int64_t M_Alice = static_cast<uint8_t>(originalMessage);
    int64_t k_Alice = 151; // Сессионный ключ Алисы

    // Шифрование на ключе Мэллори
    int64_t a_Alice = powerBinary(g, k_Alice, p); // 1690
    int64_t shared_Alice_Mallory = powerBinary(y_Mallory, k_Alice, p);
    int64_t b_Alice = (M_Alice * shared_Alice_Mallory) % p; // 1531

    std::cout << "[Шаг 2. Шифрование Алисой]:\n";
    std::cout << "  - Алиса отправляет Бобу секретный символ: '" << originalMessage << "' (код " << M_Alice << ")\n";
    std::cout << "  - Шифротекст Алисы на фальшивом ключе: (a = " << a_Alice << ", b = " << b_Alice << ")\n\n";

    // Шаг 3: Перехват, чтение и подмена сообщения Мэллори
    std::cout << "[Шаг 3. Перехват и расшифровка Мэллори]:\n";
    std::cout << "  * Мэллори перехватывает пару (" << a_Alice << ", " << b_Alice << ")\n";
    
    // Мэллори расшифровывает текст Алисы своим секретным ключом x_Mallory
    int64_t decrypt_shared_Mallory = powerBinary(a_Alice, x_Mallory, p);
    int64_t inv_shared_Mallory = modInverse(decrypt_shared_Mallory, p);
    int64_t intercepted_M = (b_Alice * inv_shared_Mallory) % p;
    
    std::cout << "  * Мэллори успешно прочитала сообщение: '" << static_cast<char>(intercepted_M) << "' (код " << intercepted_M << ")\n";

    // Подмена сообщения: 'H' меняем на 'W' 
    char fakeMessage = 'W';
    int64_t M_Fake = static_cast<uint8_t>(fakeMessage);
    int64_t k_Mallory = 200; // Свой сессионный ключ Мэллори

    // Мэллори шифрует новое сообщение на настоящем открытом ключе Боба (y_Bob)
    int64_t a_Mallory = powerBinary(g, k_Mallory, p); // 445
    int64_t shared_Mallory_Bob = powerBinary(y_Bob, k_Mallory, p);
    int64_t b_Mallory = (M_Fake * shared_Mallory_Bob) % p; // 876

    std::cout << "  * Мэллори изменяет текст на: '" << fakeMessage << "' (код " << M_Fake << ")\n";
    std::cout << "  * Мэллори шифрует его настоящим ключом Боба и отправляет пару: (a' = " << a_Mallory << ", b' = " << b_Mallory << ")\n\n";

    // Шаг 4: Получение сообщения Бобом
    std::cout << "[Шаг 4. Дешифрование Бобом]:\n";
    std::cout << "  - Боб получает пару (" << a_Mallory << ", " << b_Mallory << ")\n";

    // Боб расшифровывает своим ключом x_Bob
    int64_t decrypt_shared_Bob = powerBinary(a_Mallory, x_Bob, p);
    int64_t inv_shared_Bob = modInverse(decrypt_shared_Bob, p);
    int64_t final_M = (b_Mallory * inv_shared_Bob) % p;

    std::cout << "  - Результат Боба: '" << static_cast<char>(final_M) << "' (код " << final_M << ")\n";
    std::cout << "  - Боб уверен, что это сообщение в целости пришло от Алисы.\n";
    std::cout << "=========================================================\n";
}