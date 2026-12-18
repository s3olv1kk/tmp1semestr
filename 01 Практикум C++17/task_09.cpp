#include <algorithm>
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

void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }
    if (value < root->value) insertNode(root->left, value);
    else insertNode(root->right, value);
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

Node* buildTree(const vector<int>& values) {
    Node* root = nullptr;
    try {
        for (int value : values) insertNode(root, value);
    } catch (...) {
        destroyTree(root);
        throw;
    }
    return root;
}

bool contains(const Node* root, int value) {
    if (root == nullptr) return false;
    if (value == root->value) return true;
    if (value < root->value) return contains(root->left, value);
    return contains(root->right, value);
}

void collectInorder(const Node* root, vector<int>& values) {
    if (root == nullptr) return;
    collectInorder(root->left, values);
    values.push_back(root->value);
    collectInorder(root->right, values);
}

size_t treeHeight(const Node* root) {
    if (root == nullptr) return 0;
    return 1 + max(treeHeight(root->left), treeHeight(root->right));
}

string shape(const Node* root) {
    if (root == nullptr) return ".";
    return to_string(root->value) + "(" + shape(root->left) + "," + shape(root->right) + ")";
}

void printValues(const vector<int>& values) {
    for (int value : values) cout << value << ' ';
    cout << '\n';
}

int main() {
    try {
        check(buildTree({}) == nullptr, "9.5 пустой вектор даёт nullptr");

        Node* root = nullptr;
        check(!contains(root, 8), "9.7 поиск в пустом дереве возвращает false");

        vector<int> v{8, 3, 10, 1, 6, 14, 4, 7, 13, 8};
        for (int x : v) {
            cout << x << " path: ";
            for (const Node* p = root; p;) {
                bool goLeft = x < p->value;
                cout << p->value << (goLeft ? "L " : "R ");
                p = goLeft ? p->left : p->right;
            }
            insertNode(root, x);
            cout << "=> " << shape(root) << '\n';
        }
        check(root != nullptr && root->value == 8, "9.1–9.2 вставка через Node*& изменила указатель вызывающей стороны; инвариант сохранён");
        check(root->right->left && root->right->left->value == 8, "9.4 повторное значение 8: правая ветвь от корня (8 ≥ 8), затем левая от узла 10 (8 < 10)");

        Node* second = buildTree(v);
        check(shape(root) == shape(second), "9.5 дерево, построенное из вектора, совпадает с пошагово построенным");
        destroyTree(second);
        second = nullptr;

        check(contains(root, 13) && !contains(root, 9), "9.7 поиск: значение 13 найдено, значения 9 нет");

        vector<int> seq;
        collectInorder(root, seq);
        cout << "симметричный обход: ";
        printValues(seq);
        check(is_sorted(seq.begin(), seq.end()), "9.8 последовательность симметричного обхода не убывает");

        destroyTree(root);
        root = nullptr;
        check(Node::live == 0, "все узлы удалены после destroyTree");

        vector<vector<int>> cases;
        cases.push_back({4, 2, 6, 1, 3, 5, 7});
        cases.push_back({1, 2, 3, 4, 5, 6, 7});
        cases.push_back({7, 6, 5, 4, 3, 2, 1});
        for (size_t i = 0; i < cases.size(); ++i) {
            Node* r = buildTree(cases[i]);
            cout << "9.9 случай " << (i + 1) << ": высота=" << treeHeight(r) << '\n';
            destroyTree(r);
        }
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}