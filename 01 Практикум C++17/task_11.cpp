#include <functional>
#include <climits>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
    static int live;
    explicit Node(int number) : value(number), left(nullptr), right(nullptr) { ++live; }
    ~Node() { --live; }
};
int Node::live = 0;

void check(bool condition, const string& message) {
    if (!condition) throw logic_error("Test failed: " + message);
    cout << "[OK] " << message << "\n";
}

void expectError(const std::function<void()>& function, const string& marker) {
    try {
        function();
    } catch (const runtime_error& error) {
        check(string(error.what()).find(marker) != string::npos,
              "ожидаемая ошибка «" + marker + "»: " + string(error.what()));
        return;
    }
    throw logic_error("Ожидалось исключение с диагностикой «" + marker + "»");
}

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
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

vector<int> parseSequence(const string& data) {
    vector<int> values;
    if (data.empty()) return values;
    size_t start = 0;
    size_t position = 1;
    while (true) {
        size_t sep = data.find('|', start);
        string token = (sep == string::npos) ? data.substr(start) : data.substr(start, sep - start);
        values.push_back(parseNumber(token, position));
        if (sep == string::npos) break;
        start = sep + 1;
        ++position;
    }
    return values;
}

bool sameTree(const Node* first, const Node* second) {
    if (first == nullptr || second == nullptr) return first == second;
    return first->value == second->value
        && sameTree(first->left, second->left)
        && sameTree(first->right, second->right);
}

void insertRec(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }
    if (value < root->value) insertRec(root->left, value);
    else insertRec(root->right, value);
}

void insertIter(Node*& root, int value) {
    Node** link = &root;
    while (*link != nullptr) {
        Node* current = *link;
        link = (value < current->value) ? &current->left : &current->right;
    }
    *link = new Node(value);
}

void destroyTreeIterative(Node*& root) noexcept {
    while (root != nullptr) {
        if (root->left != nullptr) {
            Node* left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            Node* right = root->right;
            delete root;
            root = right;
        }
    }
}

long long checkedAdd(long long a, long long b) {
    constexpr long long minimum = numeric_limits<long long>::min();
    constexpr long long maximum = numeric_limits<long long>::max();
    if (b > 0 && a > maximum - b) throw overflow_error("Sum is too large");
    if (b < 0 && a < minimum - b) throw overflow_error("Sum is too small");
    return a + b;
}

long long sumIter(const Node* root) {
    long long total = 0;
    vector<const Node*> stack;
    if (root != nullptr) stack.push_back(root);
    while (!stack.empty()) {
        const Node* node = stack.back();
        stack.pop_back();
        total = checkedAdd(total, static_cast<long long>(node->value));
        if (node->right != nullptr) stack.push_back(node->right);
        if (node->left != nullptr) stack.push_back(node->left);
    }
    return total;
}

bool isValidBst(const Node* root, long long lo = LLONG_MIN, long long hi = LLONG_MAX) {
    if (!root) return true;
    if (root->value < lo || root->value >= hi) return false;
    return isValidBst(root->left, lo, root->value)
        && isValidBst(root->right, root->value, hi);
}

namespace owned {
struct Node {
    int value;
    unique_ptr<Node> left, right;
    explicit Node(int x) : value(x) {}
};

void insert(unique_ptr<Node>& root, int x) {
    if (!root) root = make_unique<Node>(x);
    else if (x < root->value) insert(root->left, x);
    else insert(root->right, x);
}

unique_ptr<Node> build(const vector<int>& values) {
    unique_ptr<Node> root;
    for (int x : values) insert(root, x);
    return root;
}

long long sum(const Node* p) {
    if (!p) return 0;
    return p->value + sum(p->left.get()) + sum(p->right.get());
}
}

Node* buildChecked(const vector<int>& values, size_t k = 0) {
    Node* root = nullptr;
    size_t count = 0;
    try {
        for (int value : values) {
            if (++count == k) throw runtime_error("failure " + to_string(k));
            insertIter(root, value);
        }
        return root;
    } catch (...) {
        destroyTreeIterative(root);
        throw;
    }
}

Node* readTree(istream& in) {
    Node* root = nullptr;
    try {
        string token;
        size_t position = 1;
        bool sawAnyCharacter = false;
        char symbol = '\0';
        while (in.get(symbol)) {
            sawAnyCharacter = true;
            if (symbol == '|') {
                insertIter(root, parseNumber(token, position));
                token.clear();
                ++position;
            } else {
                token.push_back(symbol);
            }
        }
        if (in.bad()) throw runtime_error("badbit");
        if (!in.eof()) throw runtime_error("fail without eof");
        if (sawAnyCharacter) insertIter(root, parseNumber(token, position));
        return root;
    } catch (...) {
        destroyTreeIterative(root);
        throw;
    }
}

void testParsing() {
    check(parseNumber("0", 1) == 0, "11.1 ноль");
    check(parseNumber("-42", 2) == -42, "11.1 отрицательное значение");
    check(parseNumber("+17", 3) == 17, "11.1 явный плюс");
    check(parseNumber("0012", 4) == 12, "11.1 ведущие нули");
    check(parseNumber(to_string(INT_MIN), 1) == INT_MIN, "11.1 минимум int");
    check(parseNumber(to_string(INT_MAX), 1) == INT_MAX, "11.1 максимум int");
    expectError([] { parseNumber("", 1); }, "№1:");
    expectError([] { parseNumber("+", 2); }, "№2:");
    expectError([] { parseNumber("-", 3); }, "№3:");
    expectError([] { parseNumber("12abc", 4); }, "№4:");
    expectError([] { parseNumber(" 12", 5); }, "№5:");
    expectError([] { parseNumber("12 ", 6); }, "№6:");
    expectError([] { parseNumber("1.5", 7); }, "№7:");
    expectError([] { parseNumber("2\n", 8); }, "№8:");
    expectError([] { parseNumber(to_string(INT_MAX) + "0", 9); }, "№9:");
    expectError([] { parseNumber(to_string(INT_MIN) + "0", 10); }, "№10:");
    check(parseSequence("").empty(), "11.1 пустая последовательность");
    check(parseSequence("12|-7|+5") == vector<int>{12, -7, 5}, "11.1 разбор последовательности 12|-7|+5");
}

void treeTests() {
    vector<int> v{8, 3, 10, 1, 6, 14, 4, 7, 13, 8, INT_MIN, INT_MAX};
    Node* a = nullptr;
    for (int value : v) insertRec(a, value);
    Node* b = buildChecked(v);
    check(sameTree(a, b), "11.2 итеративная вставка даёт то же дерево, что рекурсивная");
    check(sumIter(b) == 73, "11.3 сумма всех узлов = 73 (INT_MIN + INT_MAX = -1)");
    long long leftSum = sumIter(b ? b->left : nullptr);
    long long rightSum = sumIter(b ? b->right : nullptr);
    check(leftSum == -2147483627 && rightSum == 2147483692, "11.3 суммы поддеревьев корня: -2147483627 / 2147483692");
    check(isValidBst(b), "11.4 инвариант выполнен (включая границы INT_MIN/INT_MAX)");
    vector<int> small{8, 3, 10, 6};
    Node* c = buildChecked(small);
    c->left->right->value = 9;
    check(!isValidBst(c), "11.4 нарушение границы предка обнаружено (9 при корне 8)");
    c->left->right->value = 8;
    check(!isValidBst(c), "11.4 равенство слева делает дерево недействительным");
    destroyTreeIterative(a);
    destroyTreeIterative(b);
    destroyTreeIterative(c);
    check(Node::live == 0, "11.8 удаление без рекурсии и выделения памяти: live=0");
}

void failureInjectionTests() {
    vector<int> v{8, 3, 10, 1, 6, 14, 4, 7, 13, 8, INT_MIN, INT_MAX};
    for (size_t k = 1; k <= v.size(); ++k) {
        expectError([&] { buildChecked(v, k); }, "failure " + to_string(k));
        check(Node::live == 0, "11.7 отказ на k=" + to_string(k) + ": частичное дерево удалено, live=0");
    }
}

void chainTests() {
    for (int n : {10, 100, 1000, 4000}) {
        vector<int> chain(n);
        iota(chain.begin(), chain.end(), 1);
        Node* root = buildChecked(chain);
        check(isValidBst(root), "11.6 цепочка n=" + to_string(n) + ": инвариант выполнен");
        long long expected = 1LL * n * (n + 1) / 2;
        check(sumIter(root) == expected, "11.6 цепочка n=" + to_string(n) + ": сумма = n(n+1)/2");
        destroyTreeIterative(root);
        check(Node::live == 0, "11.8 цепочка n=" + to_string(n) + ": удаление без рекурсии, live=0");
    }
}

void checkedAddTests() {
    constexpr long long minimum = numeric_limits<long long>::min();
    constexpr long long maximum = numeric_limits<long long>::max();
    check(checkedAdd(maximum, -1) == maximum - 1, "11.11 граница сверху: (max, -1)");
    check(checkedAdd(minimum, 1) == minimum + 1, "11.11 граница снизу: (min, 1)");
    expectError([&] { checkedAdd(maximum, 1); }, "Sum is too large");
    expectError([&] { checkedAdd(minimum, -1); }, "Sum is too small");
}

void streamTests() {
    {
        istringstream bad;
        bad.setstate(ios::badbit);
        expectError([&] { readTree(bad); }, "badbit");
    }
    {
        istringstream failed;
        failed.setstate(ios::failbit);
        expectError([&] { readTree(failed); }, "fail without eof");
    }
    {
        istringstream empty("");
        check(readTree(empty) == nullptr, "11.10 пустой поток даёт пустое дерево (nullptr)");
    }
    for (string data : {"3|7|", "3|7||1", "3|7|+", "3|7|a"}) {
        istringstream in(data);
        expectError([&] { readTree(in); }, "№3:");
        check(Node::live == 0, "11.12 откат после ошибки элемента №3 (вход «" + data + "»)");
    }
    {
        istringstream trailing("1|");
        expectError([&] { readTree(trailing); }, "№2:");
        check(Node::live == 0, "11.12 непустой вход с завершающим разделителем: ошибка элемента №2, live=0");
    }
}

void fileMode(int argc, char* argv[]) {
    const string filename = (argc > 1) ? string(argv[1]) : string("input.bin");
    ifstream in(filename, ios::binary);
    if (!in) throw runtime_error("Ошибка открытия входного файла: " + filename);
    Node* root = readTree(in);
    try {
        long long leftSum = sumIter(root != nullptr ? root->left : nullptr);
        long long rightSum = sumIter(root != nullptr ? root->right : nullptr);
        cout << "left_sum=" << leftSum << "\nright_sum=" << rightSum << "\n";
        if (argc == 1) check(leftSum == 21 && rightSum == 37, "11.12 потоковое построение из input.bin: left_sum=21, right_sum=37");
    } catch (...) {
        destroyTreeIterative(root);
        throw;
    }
    destroyTreeIterative(root);
}

int main(int argc, char* argv[]) {
    try {
        testParsing();
        treeTests();
        failureInjectionTests();
        auto tree = owned::build({8, 3, 10, 8});
        check(tree->right->left->value == 8 && owned::sum(tree.get()) == 29,
              "11.9 unique_ptr: повтор справа, сумма 29");
        chainTests();
        checkedAddTests();
        streamTests();
        fileMode(argc, argv);
        check(Node::live == 0, "итоговый счётчик живых узлов = 0");
        return 0;
    } catch (const exception& error) {
        cerr << error.what() << "\n";
        return 1;
    }
}