#include <algorithm>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
    inline static int live = 0;
    explicit Node(int number) : value(number), left(nullptr), right(nullptr) { ++live; }
    ~Node() { --live; }
};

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

long long sumTo(int n, bool trace = false) {
    if (n < 0 || n > 100) throw runtime_error("n вне диапазона 0..100");
    if (trace) cout << "enter " << n << '\n';
    long long result = (n == 0) ? 0 : static_cast<long long>(n) + sumTo(n - 1, trace);
    if (trace) cout << "return " << result << '\n';
    return result;
}

void preorder(const Node* root, vector<int>& out) {
    if (root == nullptr) return;
    out.push_back(root->value);
    preorder(root->left, out);
    preorder(root->right, out);
}

void inorder(const Node* root, vector<int>& out) {
    if (root == nullptr) return;
    inorder(root->left, out);
    out.push_back(root->value);
    inorder(root->right, out);
}

void postorder(const Node* root, vector<int>& out) {
    if (root == nullptr) return;
    postorder(root->left, out);
    postorder(root->right, out);
    out.push_back(root->value);
}

size_t countNodes(const Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

long long sumSubtree(const Node* root) {
    if (root == nullptr) return 0;
    long long leftSum = sumSubtree(root->left);
    long long rightSum = sumSubtree(root->right);
    return static_cast<long long>(root->value) + leftSum + rightSum;
}

size_t treeHeight(const Node* root) {
    if (root == nullptr) return 0;
    return 1 + max(treeHeight(root->left), treeHeight(root->right));
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

void printValues(const vector<int>& values) {
    for (int value : values) cout << value << ' ';
    cout << '\n';
}

int main() {
    try {
        check(sumTo(4, true) == 10 && sumTo(100) == 5050, "8.1–8.2 сумма от 1 до 4 равна 10, до 100 — 5050");
        expectError([] { sumTo(-1); }, "вне диапазона", "8.1 отрицательный аргумент");
        expectError([] { sumTo(101); }, "вне диапазона", "8.1 аргумент больше 100");

        check(countNodes(nullptr) == 0 && sumSubtree(nullptr) == 0 && treeHeight(nullptr) == 0, "8.5–8.7 пустое дерево обрабатывается корректно");
        destroyTree(nullptr);

        Node* root = nullptr;
        try {
            root = new Node(8);
            root->left = new Node(3);
            root->right = new Node(10);
            root->left->left = new Node(1);
            root->left->right = new Node(6);
        } catch (...) {
            destroyTree(root);
            throw;
        }
        check(Node::live == 5, "8.3 дерево из пяти узлов создано вручную");

        vector<int> actualPre, actualIn, actualPost;
        preorder(root, actualPre);
        inorder(root, actualIn);
        postorder(root, actualPost);
        cout << "прямой обход: "; printValues(actualPre);
        cout << "симметричный обход: "; printValues(actualIn);
        cout << "обратный обход: "; printValues(actualPost);
        check(actualPre == vector<int>{8, 3, 1, 6, 10} && actualIn == vector<int>{1, 3, 6, 8, 10} && actualPost == vector<int>{1, 6, 3, 10, 8}, "8.4 три обхода совпали с ожидаемыми последовательностями");

        check(countNodes(root) == 5, "8.5 количество узлов пятиузлевого дерева: 5");
        {
            Node single(7);
            check(countNodes(&single) == 1 && sumSubtree(&single) == 7 && treeHeight(&single) == 1, "8.5–8.7 дерево из одного узла: количество 1, сумма 7, высота 1");
        }

        check(sumSubtree(root) == 28, "8.6 сумма поддерева корня: 28");
        check(sumSubtree(root->left) == 10 && sumSubtree(root->right) == 10, "8.6 суммы левого и правого поддерева корня: 10 и 10");

        check(treeHeight(root) == 3, "8.7 высота дерева с двумя ветвями: 3");
        {
            Node* chain = new Node(1);
            chain->left = new Node(2);
            chain->left->left = new Node(3);
            check(treeHeight(chain) == 3 && countNodes(chain) == 3, "8.7 высота цепочки из трёх узлов: 3");
            destroyTree(chain);
        }

        destroyTree(root);
        root = nullptr;
        check(Node::live == 0, "8.8 все узлы удалены в порядке дети затем родитель, счётчик живых узлов равен нулю");
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}