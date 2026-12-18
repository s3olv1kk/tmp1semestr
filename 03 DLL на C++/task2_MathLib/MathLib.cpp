#include <climits>

#include "MathLib.h"
#include <iostream>

static int checked(long long n) {
    if (n < INT_MIN || n > INT_MAX) {
        std::cerr << "Ошибка: переполнение int\n";
        return 0;
    }
    return static_cast<int>(n);
}

extern "C" {
    MATHLIB_API int add(int a, int b) {
        return checked((long long)a + b);
    }

    MATHLIB_API int subtract(int a, int b) {
        return checked((long long)a - b);
    }

    MATHLIB_API int multiply(int a, int b) {
        return checked((long long)a * b);
    }

    MATHLIB_API double divide(double a, double b) {

        if (b == 0) {
            std::cerr << "Ошибка: деление на ноль\n";
            return 0;
        }
        return a / b;
    }

    MATHLIB_API int int_remainder(int a, int b) {
        if (b == 0) {
            std::cerr << "Ошибка: деление на ноль\n";
            return 0;
        }
        return b == -1 ? 0 : a % b;
    }
}
