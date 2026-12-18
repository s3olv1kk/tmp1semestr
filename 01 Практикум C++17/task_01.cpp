#include <iostream>
#include <limits>
using namespace std;

int main() {
    int a, b, x, n, neg = 0, zero = 0;
    char c;
    long long sum = 0;

    if (!(cin >> a >> b)) return 1;
    cout << "a = " << a << ", b = " << b << '\n';
    cout << "Сумма = " << static_cast<long long>(a) + b << '\n';
    if (a > b) cout << "a > b\n";
    else if (a < b) cout << "a < b\n";
    else cout << "a = b\n";

    if (!(cin >> x)) return 1;
    if (x < 0) cout << "Отрицательное\n";
    else if (x > 0) cout << "Положительное\n";
    else cout << "Нулевое\n";

    cin.get();
    if (!cin.get(c)) return 1;
    if (c >= '0' && c <= '9') cout << "Цифра\n";
    else if (c == '+') cout << "Плюс\n";
    else if (c == '-') cout << "Минус\n";
    else cout << "Другой символ\n";

    if (!(cin >> n) || n < 0) return 1;
    for (int i = 0; i < n; i++) {
        if (!(cin >> x)) return 1;
        sum += x;
        if (x < 0) neg++;
        if (x == 0) zero++;
    }
    cout << "Сумма = " << sum << ", отрицательных = " << neg
         << ", нулей = " << zero << '\n';

    sum = 0;
    while (cin >> x && x != 0) sum += x;
    if (!cin) return 1;
    cout << "Сумма до нуля = " << sum << '\n';

    int m = numeric_limits<int>::max();
    cout << "Минимум int = " << numeric_limits<int>::min() << '\n';
    cout << "Максимум int = " << m << '\n';
    cout << "Максимум плюс 1 = " << 1LL + m << '\n';
}
