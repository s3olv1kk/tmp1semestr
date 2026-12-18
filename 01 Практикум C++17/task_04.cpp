#include <iostream>
#include <string>
#include <vector>
using namespace std;

long long sumValues(const vector<int>& values) {
    long long sum = 0;
    for (int value : values)
        sum += value;
    return sum;
}

size_t countNegative(const vector<int>& values) {
    size_t count = 0;
    for (int value : values)
        if (value < 0)
            ++count;
    return count;
}

vector<int> selectPositive(const vector<int>& values) {
    vector<int> result;
    for (int value : values)
        if (value > 0)
            result.push_back(value);
    return result;
}

vector<string> splitTokens(const string& data) {
    vector<string> tokens;
    if (data.empty())
        return tokens;
    size_t start = 0;
    while (true) {
        size_t separator = data.find('|', start);
        tokens.push_back(data.substr(start, separator == string::npos ? string::npos : separator - start));
        if (separator == string::npos)
            break;
        start = separator + 1;
    }
    return tokens;
}

int main() {
    int n;
    if (!(cin >> n) || n < 0) return 1;
    vector<int> values;
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(cin >> x)) return 1;
        values.push_back(x);
    }
    cout << "4.1 Размер вектора: " << values.size() << '\n';

    cout << "4.2 Индексный обход:";
    for (size_t i = 0; i < values.size(); ++i)
        cout << ' ' << i << ':' << values[i];
    cout << '\n';
    cout << "4.2 Диапазонный обход:";
    for (int value : values)
        cout << ' ' << value;
    cout << '\n';

    cout << "4.3 Сумма: " << sumValues(values)
         << ", количество отрицательных: " << countNegative(values) << '\n';
    vector<int> original = values;
    cout << "Копии:";
    for (int x : values) {
        x = 0;
        cout << x << ' ';
    }
    cout << "\nПосле обхода по значению:";
    for (int x : values) cout << ' ' << x;
    for (int& x : values) x = 0;
    cout << "\nПосле обхода по ссылке:";
    for (int x : values) cout << ' ' << x;

    cout << '\n';
    vector<int> positive = selectPositive(original);
    cout << "Положительные:";
    for (int x : positive) cout << ' ' << x;
    cout << '\n';

    cout << "\nЭлементы строки:";
    for (const string& token : splitTokens("1||2|"))
        cout << " [" << token << ']';
    cout << '\n';
}
