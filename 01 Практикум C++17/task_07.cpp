#include <iostream>
using namespace std;

struct Value {
    int value;
};

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int x) : value(x), left(nullptr), right(nullptr) {}
};

void createNodeA(Node* root, int x) {
    root = new Node(x);
    cout << "Внутри A: " << root->value << '\n';
    delete root;
}

void createNodeB(Node*& root, int x) {
    root = new Node(x);
}

int main() {
    Value a;
    a.value = 7;
    cout << a.value << '\n';

    Node first(10), second{10};
    cout << first.value << ' ' << second.value << '\n';
    Node* p = &first;
    cout << p->value << ' ' << (*p).value << '\n';

    p = new Node(1);
    p->value = 9;
    cout << p->value << '\n';
    delete p;
    p = nullptr;

    createNodeA(p, 8);
    if (!p) cout << "После A: nullptr\n";
    createNodeB(p, 8);
    cout << "После B: " << p->value << '\n';

    p->left = new Node(3);
    p->right = new Node(10);
    cout << p->value << ' ' << p->left->value << ' ' << p->right->value << '\n';
    delete p->left;
    delete p->right;
    delete p;
    p = nullptr;
}
