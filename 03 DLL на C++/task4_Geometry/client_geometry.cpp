#include <windows.h>
#include <iostream>

using namespace std;

typedef double (*RectFunc)(double, double);
typedef double (*CircleFunc)(double);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    HMODULE lib = LoadLibraryA("Geometry.dll");
    if (lib == nullptr) {
        cerr << "Ошибка: не удалось загрузить Geometry.dll\n";
        return 1;
    }

    RectFunc rectangle_area = (RectFunc)GetProcAddress(lib, "rectangle_area");
    CircleFunc circle_area = (CircleFunc)GetProcAddress(lib, "circle_area");
    if (rectangle_area == nullptr || circle_area == nullptr) {
        cerr << "Ошибка: не найдена одна из функций в Geometry.dll\n";
        FreeLibrary(lib);
        return 1;
    }

    int choice;
    while (true) {
        cout << "1 - Площадь прямоугольника\n";
        cout << "2 - Площадь круга\n";
        cout << "0 - Выход\n";
        cout << "Выбор: ";
        if (!(cin >> choice)) break;
        if (choice == 0) break;

        if (choice == 1) {
            double width, height;
            cout << "Введите ширину: ";
            cin >> width;
            cout << "Введите высоту: ";
            cin >> height;
            if (cin.fail()) {
                cerr << "Ошибка: введены не числа\n";
                FreeLibrary(lib);
                return 1;
            }
            if (width < 0 || height < 0) {
                cerr << "Ошибка: размеры должны быть неотрицательными\n";
                continue;
            }
            cout << "Площадь прямоугольника: " << rectangle_area(width, height) << endl;
        } else if (choice == 2) {
            double radius;
            cout << "Введите радиус: ";
            cin >> radius;
            if (cin.fail()) {
                cerr << "Ошибка: введены не числа\n";
                FreeLibrary(lib);
                return 1;
            }
            if (radius < 0) {
                cerr << "Ошибка: радиус должен быть неотрицательным\n";
                continue;
            }
            cout << "Площадь круга: " << circle_area(radius) << endl;
        } else {
            cout << "Неверный пункт меню\n";
        }
    }

    FreeLibrary(lib);
    return 0;
}
