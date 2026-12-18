#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

int maximum(int a, int b) {
    if (a >= b) return a;
    return b;
}

void changeValue(int value) {
    value = 42;
    cout << "Копия внутри функции: " << value << '\n';
}

void changeRef(int& value) {
    value = 42;
}

void printText(const string& text) {
    cout << text << '\n';
}

bool onlyDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s)
        if (!isDigit(c)) return false;
    return true;
}

void check(bool ok, const string& label) {
    if (!ok) throw runtime_error("FAIL " + label);
    cout << "[OK] " << label << '\n';
}

int main() {
    for (char c : string("09a- "))
        check(isDigit(c) == (c == '0' || c == '9'), string("2.1 символ '") + c + "'");
    check(maximum(2, 3) == 3 && maximum(4, -1) == 4, "2.2 разные аргументы");
    check(maximum(7, 7) == 7, "2.2 равные аргументы");
    int n = 7;
    cout << "До вызова: " << n << '\n';
    changeValue(n);
    check(n == 7, "2.3 копия: исходная переменная не изменена");
    changeRef(n);
    check(n == 42, "2.4 ссылка: исходная переменная изменена");
    printText("2.5 const string&");
    check(onlyDigits("007") && !onlyDigits("") && !onlyDigits("-7") && !onlyDigits("7x"),
          "2.6 ранний выход и пустая строка");
}