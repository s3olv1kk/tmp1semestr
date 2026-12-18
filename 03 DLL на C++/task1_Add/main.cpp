#include "MathLib.h"
#include <iostream>

int main() {
    int a, b;
    if (!(std::cin >> a >> b)) return 1;
    std::cout << a << " + " << b << " = " << add(a, b) << "\n";
    return 0;
}
