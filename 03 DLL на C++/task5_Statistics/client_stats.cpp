#include <windows.h>
#include <iostream>

using namespace std;

typedef int (*SumFunc)(const int*, int);
typedef double (*AvgFunc)(const int*, int);
typedef int (*CountFunc)(const int*, int);
typedef const char* (*VersionFunc)();

int main() {
    SetConsoleOutputCP(CP_UTF8);
    HMODULE lib = LoadLibraryA("Statistics.dll");
    if (lib == nullptr) {
        cerr << "Ошибка: не удалось загрузить Statistics.dll\n";
        return 1;
    }

    SumFunc stats_sum = (SumFunc)GetProcAddress(lib, "stats_sum");
    AvgFunc stats_average = (AvgFunc)GetProcAddress(lib, "stats_average");
    CountFunc stats_count_positive = (CountFunc)GetProcAddress(lib, "stats_count_positive");
    CountFunc stats_count_negative = (CountFunc)GetProcAddress(lib, "stats_count_negative");
    VersionFunc stats_version = (VersionFunc)GetProcAddress(lib, "stats_version");

    if (!stats_sum || !stats_average || !stats_count_positive || !stats_count_negative || !stats_version) {
        cerr << "Ошибка: не все функции найдены в Statistics.dll\n";
        FreeLibrary(lib);
        return 1;
    }

    int data[] = { 12, -4, 0, 7, -9, 15, 3, -1, 8, 0 };
    int size = sizeof(data) / sizeof(data[0]);

    cout << "Массив: ";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i + 1 < size) cout << ", ";
    }
    cout << endl;

    cout << "Сумма: " << stats_sum(data, size) << endl;
    cout << "Среднее: " << stats_average(data, size) << endl;
    cout << "Количество положительных: " << stats_count_positive(data, size) << endl;
    cout << "Количество отрицательных: " << stats_count_negative(data, size) << endl;
    cout << "Версия: " << stats_version() << endl;

    FreeLibrary(lib);
    return 0;
}
