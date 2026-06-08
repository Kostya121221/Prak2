#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdint>
#include <clocale>
#include "crypto_math.h"
#include "elgamal.h"

// Добавляем MitmAttack как 7-й пункт
enum class MenuOption : int32_t {
    Exit = 0,
    ModPower = 1,
    ExtendedGcd = 2,
    ModInverse = 3,
    ElGamalConsole = 4,
    ElGamalFiles = 5,
    Diophantine = 6,
    MitmAttack = 7
};

void printMenu() {
    std::cout << "\n=========================================================\n";
    std::cout << "               МЕНЮ ПРАКТИЧЕСКОЙ РАБОТЫ №2\n";
    std::cout << "=========================================================\n";
    std::cout << "1. Задание 1: Модульное возведение (Ферма vs Двоичный)\n";
    std::cout << "2. Задание 2: Расширенный алгоритм Евклида (c*d mod m = 1)\n";
    std::cout << "3. Задание 3: Поиск взаимообратного элемента (c^-1 mod m)\n";
    std::cout << "4. Задание 4: Эль-Гамаль -> РЕЖИМ КОНСОЛИ (Ввод строки)\n";
    std::cout << "5. Задание 4: Эль-Гамаль -> РЕЖИМ ФАЙЛОВ (Шифрование файлов)\n";
    std::cout << "6. Задание 6*: Цепные дроби (Решение уравнения 1256a + 847b = 119)\n";
    std::cout << "7. ДОКЛАД: Демонстрация атаки \"Человек посередине\" (MitM)\n";
    std::cout << "0. Выйти из программы\n";
    std::cout << "Выберите необходимое действие: ";
}

int main() {
    std::setlocale(LC_ALL, "Russian");
    
    int64_t p, g, x, y;
    generateElGamalKeys(p, g, x, y);
    
    std::vector<CipherPair> savedConsoleCipher;
    
    int32_t userChoice;
    MenuOption option;
    
    do {
        printMenu();
        std::cin >> userChoice;
        std::cin.ignore(); 
        
        option = static_cast<MenuOption>(userChoice);
        
        switch (option) {
            case MenuOption::ModPower: {
                int64_t base, exp, mod;
                std::cout << "Введите основание (a): "; std::cin >> base;
                std::cout << "Введите степень (x): "; std::cin >> exp;
                std::cout << "Введите модуль (p): "; std::cin >> mod;
                powerFermat(base, exp, mod);
                powerBinary(base, exp, mod);
                break;
            }
            case MenuOption::ExtendedGcd: {
                int64_t c, m, u, v;
                std::cout << "Введите коэффициент c: "; std::cin >> c;
                std::cout << "Введите модуль m: "; std::cin >> m;
                extendedGCD(m, c, u, v);
                break;
            }
            case MenuOption::ModInverse: {
                int64_t c, m;
                std::cout << "Введите число c: "; std::cin >> c;
                std::cout << "Введите модуль m: "; std::cin >> m;
                modInverse(c, m);
                break;
            }
            case MenuOption::ElGamalConsole: {
                std::cout << "Введите текстовую строку для шифрования: ";
                std::string userString;
                std::getline(std::cin, userString);
                
                savedConsoleCipher = encryptStringElGamal(userString, p, g, y);
                
                std::cout << "\n[Зашифрованные блоки в памяти (a, b)]:\n";
                for (const auto& block : savedConsoleCipher) {
                    std::cout << "(" << block.a << ", " << block.b << ") ";
                }
                std::cout << "\n";
                
                std::string recovered = decryptStringElGamal(savedConsoleCipher, p, x);
                std::cout << "\n[Результат дешифрования строки из памяти]:\n" << recovered << "\n";
                break;
            }
            case MenuOption::ElGamalFiles: {
                std::string fileIn = "input_text.txt";
                std::string fileEnc = "encrypted_file.enc";
                std::string fileDec = "decrypted_file.txt";
                
                std::ofstream out(fileIn);
                out << "This is modern C++ code with strict int64_t types verified for Linux compilation.";
                out.close();
                std::cout << "[Инфо]: Сгенерирован тестовый текстовый файл '" << fileIn << "'\n";
                
                encryptFileElGamal(fileIn, fileEnc, p, g, y);
                decryptFileElGamal(fileEnc, fileDec, p, x);
                break;
            }
            case MenuOption::Diophantine: {
                solveDiophantineFraction(1256, 847, 119);
                break;
            }
            case MenuOption::MitmAttack: {
                // Вызов нашей новой функции симуляции атаки
                runManInTheMiddleAttack();
                break;
            }
            case MenuOption::Exit:
                std::cout << "Работа программы завершена.\n";
                break;
            default:
                std::cout << "Ошибка: Неверный выбор!\n";
                break;
        }
    } while (option != MenuOption::Exit);
    
    return 0;
}