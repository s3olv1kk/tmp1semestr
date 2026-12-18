#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
using namespace std;

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void requireNonNegative(int value) {
    if (value < 0) throw runtime_error("Отрицательное значение не допускается");
}

string diagnostic(size_t position, const string& reason) {
    return "Ошибка в элементе №" + to_string(position) + ": " + reason;
}

void validateNumberToken(const string& token, size_t position) {
    if (token.empty()) throw runtime_error(diagnostic(position, "пустой элемент"));
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') start = 1;
    if (start == token.size()) throw runtime_error(diagnostic(position, "после знака нет цифр"));
    for (size_t i = start; i < token.size(); ++i)
        if (!isDigit(token[i]))
            throw runtime_error(diagnostic(position, "недопустимый символ в позиции " + to_string(i + 1)));
}

int parseNumber(const string& token, size_t position) {
    validateNumberToken(token, position);
    try {
        size_t processed = 0;
        int value = stoi(token, &processed, 10);
        if (processed != token.size()) throw runtime_error(diagnostic(position, "число преобразовано не полностью"));
        return value;
    } catch (const invalid_argument&) {
        throw runtime_error(diagnostic(position, "невозможно преобразовать в число"));
    } catch (const out_of_range&) {
        throw runtime_error(diagnostic(position, "выход за диапазон int"));
    }
}

void check(bool ok, const string& label) {
    if (!ok) throw runtime_error("FAIL " + label);
    cout << "[OK] " << label << '\n';
}

int main() {
    try {
        requireNonNegative(-3);
    } catch (const runtime_error& error) {
        cout << "5.1 what(): " << error.what() << '\n';
    }
    bool thrown = false;
    try {
        requireNonNegative(0);
    } catch (const runtime_error&) {
        thrown = true;
    }
    check(!thrown, "5.1 requireNonNegative(0) не выбрасывает исключение");

    for (const string& token : {string("123"), string("-42"), string("+17"), string("0012"), string("12abc"), string("abc"), string(" 12")}) {
        size_t processed = 0;
        try {
            int value = stoi(token, &processed, 10);
            cout << "5.2 [" << token << "] значение=" << value << " обработано=" << processed << '\n';
        } catch (const invalid_argument&) {
            cout << "5.2 [" << token << "] std::invalid_argument\n";
        }
    }

    check(parseNumber("0", 1) == 0, "5.5 \"0\" -> 0");
    check(parseNumber("-15", 2) == -15, "5.5 \"-15\" -> -15");
    check(parseNumber("+27", 3) == 27, "5.5 \"+27\" -> 27");
    check(parseNumber("0007", 4) == 7, "5.5 \"0007\" -> 7");
    check(parseNumber("-0", 5) == 0, "5.5 \"-0\" -> 0");

    size_t position = 1;
    for (const string& token : {string(""), string("+"), string("-"), string("12a"), string(" 12"), string("12 "), string("1 2"), string("++1"), string("1.5")}) {
        try {
            parseNumber(token, position);
            cout << "5.4 [" << token << "] исключение не выброшено\n";
        } catch (const runtime_error& error) {
            cout << "5.4 [" << token << "] " << error.what() << '\n';
        }
        ++position;
    }

    int maximumValue = numeric_limits<int>::max();
    int minimumValue = numeric_limits<int>::min();
    long long tooLarge = static_cast<long long>(maximumValue) + 1;
    long long tooSmall = static_cast<long long>(minimumValue) - 1;
    cout << "5.7 max int = " << maximumValue << ", min int = " << minimumValue << '\n';
    check(parseNumber(to_string(maximumValue), 1) == maximumValue, "5.7 граница 2147483647");
    check(parseNumber(to_string(minimumValue), 1) == minimumValue, "5.7 граница -2147483648");
    try {
        parseNumber(to_string(tooLarge), 3);
        cout << "5.7 [" << tooLarge << "] ошибка не выброшена\n";
    } catch (const runtime_error& error) {
        cout << "5.7 [" << tooLarge << "] " << error.what() << '\n';
    }
    try {
        parseNumber(to_string(tooSmall), 3);
        cout << "5.7 [" << tooSmall << "] ошибка не выброшена\n";
    } catch (const runtime_error& error) {
        cout << "5.7 [" << tooSmall << "] " << error.what() << '\n';
    }
}