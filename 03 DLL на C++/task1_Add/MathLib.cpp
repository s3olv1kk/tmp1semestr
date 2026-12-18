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
}
