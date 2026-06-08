#include "crypto_math.h"
#include <iostream>
#include <vector>
#include <cstdint>

bool isPrime(int64_t n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int64_t i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

int64_t powerFermat(int64_t a, int64_t x, int64_t p) {
    std::cout << "\n--- Вычисление " << a << "^" << x << " mod " << p << " через теорему Ферма ---\n";
    
    if (!isPrime(p)) {
        std::cout << "[Условие Ферма нарушено]: Модуль p=" << p << " НЕ является простым числым!\n";
        return -1;
    }
    if (a % p == 0) {
        std::cout << "[Пояснение]: Основание делится на p, результат равен 0.\n";
        return 0;
    }

    int64_t reducedX = x % (p - 1);
    std::cout << "[Шаг 1] По теореме Ферма: a^(p-1) == 1 (mod p). Степень " << x 
              << " уменьшается до x % (p-1) = " << reducedX << "\n";
    
    std::cout << "[Шаг 2] Вычисляем " << a << "^" << reducedX << " mod " << p << " последовательным умножением:\n";
    int64_t res = 1;
    a = a % p;
    for (int64_t i = 0; i < reducedX; i++) {
        res = (res * a) % p;
    }
    std::cout << "[Результат Ферма]: " << res << "\n";
    return res;
}

int64_t powerBinary(int64_t a, int64_t x, int64_t p) {
    std::cout << "\n--- Двоичный алгоритм возведения в степень ---\n";
    int64_t res = 1;
    a = a % p;
    int64_t step = 1;
    int64_t initialX = x;
    
    while (x > 0) {
        std::cout << "[Шаг " << step++ << "] Текущая степень x = " << x << " (бинарный остаток: " << (x % 2) << ")";
        if (x % 2 == 1) {
            res = (res * a) % p;
            std::cout << " -> Степень нечетная: результат = (результат * " << a << ") mod " << p << " = " << res;
        }
        a = (a * a) % p;
        x /= 2;
        std::cout << ". Новое основание a = " << a << "\n";
    }
    std::cout << "[Результат Двоичного алгоритма]: " << initialX << " в степени по модулю = " << res << "\n";
    return res;
}

int64_t extendedGCD(int64_t a, int64_t b, int64_t &u, int64_t &v) {
    std::cout << "\n--- Расширенный алгоритм Евклида для пар (" << a << ", " << b << ") ---\n";
    
    std::vector<int64_t> X = {a, 1, 0}; 
    std::vector<int64_t> Y = {b, 0, 1}; 
    
    std::cout << "Инициализация векторов:\n";
    std::cout << "  Строка X: (остаток=" << X[0] << ", u=" << X[1] << ", v=" << X[2] << ")\n";
    std::cout << "  Строка Y: (остаток=" << Y[0] << ", u=" << Y[1] << ", v=" << Y[2] << ")\n";
    
    int64_t step = 1;
    while (Y[0] != 0) { 
        int64_t q = X[0] / Y[0]; 
        std::vector<int64_t> T = {
            X[0] % Y[0],          
            X[1] - q * Y[1],      
            X[2] - q * Y[2]       
        };
        
        std::cout << "[Шаг " << step++ << "] Найдено частное q = " << q << "\n";
        std::cout << "  Вычисление временного вектора T: (" << T[0] << ", " << T[1] << ", " << T[2] << ")\n";
        
        X = Y; 
        Y = T; 
        
        std::cout << "  Сдвиг строк: Новое X = (" << X[0] << ", " << X[1] << ", " << X[2] << ")\n";
        std::cout << "               Новое Y = (" << Y[0] << ", " << Y[1] << ", " << Y[2] << ")\n";
    }
    
    u = X[1];
    v = X[2];
    std::cout << "[Результат Евклида]: НОД = " << X[0] << ", Итоговые u = " << u << ", v = " << v << "\n";
    return X[0];
}

int64_t modInverse(int64_t c, int64_t m) {
    std::cout << "\n--- Нахождение инверсии (" << c << "^-1) mod " << m << " ---\n";
    int64_t u, v;
    int64_t gcd = extendedGCD(m, c, u, v);
    
    if (gcd != 1) {
        std::cout << "[Ошибка]: Обратного элемента не существует, НОД=" << gcd << " != 1\n";
        return -1;
    }
    
    int64_t res = (v % m + m) % m; 
    std::cout << "[Пояснение]: Коэффициент Безу при числе равен v = " << v << "\n";
    if (v < 0) {
        std::cout << "  Так как v < 0, приводим к положительному вычету: " << res << "\n";
    }
    std::cout << "[Результат]: Взаимообратное число: " << res << "\n";
    return res;
}

std::vector<int64_t> getContinuedFraction(int64_t a, int64_t b) {
    int64_t tempA = a, tempB = b;
    std::vector<int64_t> q; 
    
    std::cout << "[Шаг 1] Разложение отношения " << a << "/" << b << " в цепную дробь:\n";
    while (tempB != 0) {
        int64_t quotient = tempA / tempB;
        q.push_back(quotient);
        std::cout << "  " << tempA << " / " << tempB << " = " << quotient << " (остаток " << tempA % tempB << ")\n";
        int64_t rem = tempA % tempB;
        tempA = tempB;
        tempB = rem;
    }
    return q;
}


void solveDiophantineFraction(int64_t a, int64_t b, int64_t d) {
    std::cout << "\n--- Решение уравнения " << a << "a + " << b << "b = " << d << " через цепные дроби ---\n";
    std::vector<int64_t> q = getContinuedFraction(a, b);
    
    int64_t tempA = a, tempB = b;
    while (tempB != 0) {
        int64_t rem = tempA % tempB;
        tempA = tempB;
        tempB = rem;
    }
    int64_t gcd = tempA;
    
    std::cout << "Наибольший общий делитель НОД(" << a << ", " << b << ") = " << gcd << "\n";
    
    if (d % gcd != 0) {
        std::cout << "[Результат]: Уравнение не имеет решений в целых числах.\n";
        return;
    }
    
    size_t n = q.size();
    std::vector<int64_t> P(n), Q(n);
    
    std::cout << "[Шаг 2] Вычисление подходящих дробей P_k / Q_k:\n";
    for (size_t i = 0; i < n; i++) {
        if (i == 0) {
            P[0] = q[0];
            Q[0] = 1;
        } else if (i == 1) {
            P[1] = q[0] * q[1] + 1;
            Q[1] = q[1];
        } else {
            P[i] = q[i] * P[i - 1] + P[i - 2];
            Q[i] = q[i] * Q[i - 1] + Q[i - 2];
        }
        std::cout << "  Дробь №" << i << ": P_" << i << "/Q_" << i << " = " << P[i] << "/" << Q[i] << "\n";
    }
    
    if (n < 2) return;
    
    int64_t P_prev = P[n - 2];
    int64_t Q_prev = Q[n - 2];
    
    int64_t x0, y0;
    if (n % 2 == 1) {
        x0 = Q_prev;
        y0 = -P_prev;
    } else {
        x0 = -Q_prev;
        y0 = P_prev;
    }
    
    int64_t scale = d / gcd;
    int64_t final_a = x0 * scale;
    int64_t final_b = y0 * scale;
    int64_t step_a = b / gcd;
    int64_t step_b = a / gcd;

    std::cout << "[Шаг 3] Общее решение диофантова уравнения (компоненты весов сбалансированы):\n";
    
    std::cout << "  a = " << final_a;
    if (step_a >= 0) std::cout << " + " << step_a << " * t\n";
    else std::cout << " - " << -step_a << " * t\n";
    
    std::cout << "  b = " << final_b;
    if (step_b >= 0) std::cout << " - " << step_b << " * t\n";
    else std::cout << " + " << -step_b << " * t\n";
    
    std::cout << "  (где t - любое целое число: 0, 1, -1, 2, -2...)\n";
}