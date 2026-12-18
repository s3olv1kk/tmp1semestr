#include <windows.h>

#include <iostream>
#include "ArrayLib.h"

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    int arrays[4][5] = {
        { 4, -2, 7, 10, 1 },
        { 5, 0, 0, 0, 0 },
        { -4, -8, -1, 0, 0 },
        { 0, 0, 0, 0, 0 }
    };
    int sizes[4] = { 5, 1, 3, 3 };

    cout << "Массив\tСумма\tМинимум\tМаксимум\tСреднее\tКол-во > 0\n";
    for (int t = 0; t < 4; t++) {
        int size = sizes[t];
        cout << "{";
        for (int i = 0; i < size; i++) {
            cout << arrays[t][i];
            if (i + 1 < size) cout << ",";
        }
        cout << "}\t"
             << array_sum(arrays[t], size) << "\t"
             << array_min(arrays[t], size) << "\t"
             << array_max(arrays[t], size) << "\t"
             << array_average(arrays[t], size) << "\t"
             << count_greater(arrays[t], size, 0) << "\n";
    }

    cout << "Проверка nullptr: sum=" << array_sum(nullptr, 5) << endl;
    cout << "Проверка size=0: sum=" << array_sum(arrays[0], 0) << endl;
    return 0;
}
