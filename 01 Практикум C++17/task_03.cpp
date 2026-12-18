#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

void check(bool ok, const string& label) {
    if (!ok) throw runtime_error("FAIL " + label);
    cout << "[OK] " << label << '\n';
}

void printCharacters(const string& text) {
    cout << "Размер: " << text.size() << '\n';
    if (text.empty()) {
        cout << "Пустая строка\n";
        return;
    }
    for (size_t i = 0; i < text.size(); ++i)
        cout << i << ": [" << text[i] << "]\n";
}

void findSeparator(const string& text) {
    size_t pos = text.find('|');
    if (pos == string::npos)
        cout << "Разделитель отсутствует\n";
    else
        cout << "Индекс первого разделителя: " << pos << '\n';
}

size_t elementLength(size_t separator, size_t start) {
    return separator == string::npos ? string::npos : separator - start;
}

size_t elementLengthIf(size_t separator, size_t start) {
    if (separator == string::npos)
        return string::npos;
    return separator - start;
}

void extractElements(const string& text) {
    size_t first = text.find('|');
    size_t second = text.find('|', first + 1);
    cout << "Первый элемент: [" << text.substr(0, first) << "]\n";
    cout << "Второй элемент: [" << text.substr(first + 1, second - first - 1) << "]\n";
    cout << "Третий элемент: [" << text.substr(second + 1) << "]\n";
}

void printSeparatorPositions(const string& text) {
    for (size_t pos = text.find('|'); pos != string::npos; pos = text.find('|', pos + 1))
        cout << "Индекс разделителя: " << pos << '\n';
}

size_t countTokens(const string& data) {
    if (data.empty()) {
        cout << "Пустая последовательность\n";
        return 0;
    }
    size_t start = 0;
    size_t number = 1;
    while (true) {
        size_t separator = data.find('|', start);
        string token = data.substr(start, elementLength(separator, start));
        cout << "Элемент " << number << ": [" << token << "]\n";
        if (separator == string::npos) break;
        start = separator + 1;
        ++number;
    }
    return number;
}

string diagnostic(size_t position, const string& reason) {
    return string("Ошибка в элементе №") + to_string(position) + ": " + reason + ".";
}

int main() {
    printCharacters("");
    printCharacters("12|34");
    findSeparator("12|34");
    findSeparator("1234");
    findSeparator("|1234");
    findSeparator("1234|");
    findSeparator("");
    extractElements("12|-7|+5");
    string text = "12|-7|+5";
    size_t first = text.find('|');
    size_t second = text.find('|', first + 1);
    check(text.substr(0, first) == "12" && text.substr(first + 1, second - first - 1) == "-7" &&
          text.substr(second + 1) == "+5",
          "3.3 выделение трёх элементов");
    check(elementLength(string::npos, 0) == string::npos && elementLengthIf(string::npos, 0) == string::npos,
          "3.4 длина элемента при npos");
    check(elementLength(2, 0) == 2 && elementLengthIf(2, 0) == 2,
          "3.4 тернарный оператор эквивалентен if");
    check(text.substr(first + 1, string::npos) == "-7|+5",
          "3.4 substr(start, npos) возвращает остаток строки");
    printSeparatorPositions("12|-7|+5");
    printSeparatorPositions("10||20");
    countTokens("10|20|30");
    countTokens("10");
    countTokens("|10");
    countTokens("10|");
    countTokens("10||20");
    check(countTokens("|") == 2, "3.8 строка из одного разделителя даёт два пустых элемента");
    check(countTokens("") == 0, "3.8 пустая строка даёт ноль элементов");
    cout << diagnostic(3, "пустой элемент") << '\n';
    check(diagnostic(3, "пустой элемент") == "Ошибка в элементе №3: пустой элемент.",
          "3.7 диагностическое сообщение");
}
