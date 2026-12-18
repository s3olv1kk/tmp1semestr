#include <functional>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void check(bool ok, const string& label) {
    if (!ok) throw runtime_error("FAIL " + label);
    cout << "[OK] " << label << '\n';
}

void expectError(const function<void()>& action, const string& mustContain, const string& label) {
    try {
        action();
    } catch (const runtime_error& e) {
        check(string(e.what()).find(mustContain) != string::npos, label + ": " + string(e.what()));
        return;
    }
    throw runtime_error("FAIL: не было исключения — " + label);
}

ifstream openInput(const string& path) {
    ifstream in(path, ios::binary);
    if (!in.is_open()) throw runtime_error("Не удалось открыть входной файл: " + path);
    return in;
}

string readGet(const string& path) {
    ifstream in = openInput(path);
    string data;
    char symbol = '\0';
    size_t count = 0;
    while (in.get(symbol)) { data.push_back(symbol); ++count; }
    if (in.bad() || !in.eof()) throw runtime_error("Ошибка чтения файла: " + path);
    check(count == data.size(), "6.2 счётчик get() равен размеру строки: " + to_string(count));
    return data;
}

string readIter(const string& path) {
    ifstream in = openInput(path);
    in.exceptions(ios::badbit);
    return string{istreambuf_iterator<char>(in), istreambuf_iterator<char>()};
}

vector<string> splitTokens(const string& text) {
    vector<string> tokens;
    if (text.empty()) return tokens;
    string token;
    for (char symbol : text) {
        if (symbol == '|') {
            tokens.push_back(token);
            token.clear();
        } else {
            token += symbol;
        }
    }
    tokens.push_back(token);
    return tokens;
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

vector<int> readNumbers(const string& filename) {
    vector<int> values;
    vector<string> tokens = splitTokens(readGet(filename));
    for (size_t i = 0; i < tokens.size(); ++i)
        values.push_back(parseNumber(tokens[i], i + 1));
    return values;
}

void writeResults(const string& filename, long long leftSum, long long rightSum) {
    ofstream out(filename, ios::binary | ios::out | ios::trunc);
    if (!out.is_open()) throw runtime_error("Не удалось открыть выходной файл: " + filename);
    out << "left_sum=" << leftSum << '\n';
    out << "right_sum=" << rightSum << '\n';
    out.close();
    if (!out) throw runtime_error("Ошибка записи или закрытия файла: " + filename);
}

int main() {
    try {
        string text = readGet("text.txt");
        check(readGet("spaces.txt") == "a b\nc" && readIter("spaces.txt") == "a b\nc", "6.2 пробел и перевод строки учтены");
        check(text == "123", "6.4 режим binary сохранил текст 123 как последовательность символов, а не как int");
        check(readIter("text.txt") == text, "6.3 чтение через istreambuf_iterator совпадает с посимвольным get()");
        expectError([] { openInput("missing-dir/none.txt"); }, "missing-dir/none.txt", "6.1 отсутствующий файл: исключение содержит имя");
        vector<int> values = readNumbers("input.bin");
        cout << "6.5 input.bin -> ";
        for (int value : values) cout << value << ' ';
        cout << '\n';
        check(values == vector<int>{12, -7, 5}, "6.5 порядок элементов сохранён: 12 -7 5");
        check(readNumbers("empty.bin").empty(), "6.5 пустой файл даёт пустой вектор");
        expectError([] { readNumbers("broken.bin"); }, "№2", "6.5 неверный элемент и его номер");
        writeResults("result.txt", 123456, 7890);
        check(readGet("result.txt") == "left_sum=123456\nright_sum=7890\n", "6.6 первая запись результата");
        writeResults("result.txt", 21, 37);
        check(readGet("result.txt") == "left_sum=21\nright_sum=37\n", "6.6 повторная запись заменяет старое содержимое (trunc)");
        expectError([] { writeResults("missing-dir/result.txt", 0, 0); }, "открыть выходной файл", "6.7 путь к несуществующему каталогу");
        {
            ifstream in("empty.bin", ios::binary);
            in.exceptions(ios::badbit);
            char symbol = '\0';
            while (in.get(symbol)) {}
            check(in.eof() && in.fail() && !in.bad(), "6.8 конец файла: eofbit и failbit, badbit не установлен, исключения нет");
        }
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}