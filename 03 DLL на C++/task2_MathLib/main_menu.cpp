#include <windows.h>

#include <iostream>
#include "MathLib.h"

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    int choice;
    while (true) {
        cout << "1 - Сложение\n";
        cout << "2 - Вычитание\n";
        cout << "3 - Умножение\n";
        cout << "4 - Деление\n";
        cout << "5 - Остаток от деления\n";
        cout << "0 - Выход\n";
        cout << "Выбор: ";
        if (!(cin >> choice)) break;
        if (choice == 0) break;

        if (choice < 1 || choice > 5) { cerr << "Неверный пункт меню\n"; continue; }
        int a, b;
        cout << "Первое число: ";
        if (!(cin >> a)) { cerr << "Ошибка ввода\n"; return 1; }
        cout << "Второе число: ";
        if (!(cin >> b)) { cerr << "Ошибка ввода\n"; return 1; }
        if ((choice == 4 || choice == 5) && b == 0) {
            cerr << "Ошибка: деление на ноль\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Результат: " << add(a, b) << endl;
                break;
            case 2:
                cout << "Результат: " << subtract(a, b) << endl;
                break;
            case 3:
                cout << "Результат: " << multiply(a, b) << endl;
                break;
            case 4:
                cout << "Результат: " << divide(a, b) << endl;
                break;
            case 5:
                cout << "Результат: " << int_remainder(a, b) << endl;
                break;
            default:
                cout << "Неверный пункт меню\n";
                break;
        }
    }
    return 0;
}
