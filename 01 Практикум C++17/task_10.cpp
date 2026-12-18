#include <fstream>
#include <iterator>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
    explicit Node(int number) : value(number), left(nullptr), right(nullptr) {}
};

int parseNumber(const string& token, size_t position) {
    string error = "Ошибка в элементе #" + to_string(position) + ": ";
    if (token.empty()) throw runtime_error(error + "пустой элемент.");
    size_t start = (token[0] == '-' || token[0] == '+') ? 1 : 0;
    if (start == token.size()) throw runtime_error(error + "после знака отсутствуют цифры.");
    for (size_t i = start; i < token.size(); ++i)
        if (token[i] < '0' || token[i] > '9')
            throw runtime_error(error + "некорректная запись целого числа.");
    try {
        size_t processed = 0;
        int value = stoi(token, &processed, 10);
        if (processed != token.size()) throw runtime_error(error + "число занимает не весь элемент.");
        return value;
    } catch (const out_of_range&) {
        throw runtime_error(error + "число выходит за диапазон типа int.");
    } catch (const invalid_argument&) {
        throw runtime_error(error + "невозможно преобразовать элемент в число.");
    }
}

vector<int> readNumbers(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) throw runtime_error("Не удалось открыть входной файл: " + filename);
    file.exceptions(ios::badbit);
    string data{istreambuf_iterator<char>(file), istreambuf_iterator<char>()};
    vector<int> numbers;
    if (data.empty()) return numbers;
    size_t start = 0, position = 1;
    while (true) {
        size_t separator = data.find('|', start);
        string token = data.substr(start, separator == string::npos ? string::npos : separator - start);
        numbers.push_back(parseNumber(token, position));
        if (separator == string::npos) break;
        start = separator + 1;
        ++position;
    }
    return numbers;
}

void insertNode(Node*& root, int value) {
    if (!root) root = new Node(value);
    else if (value < root->value) insertNode(root->left, value);
    else insertNode(root->right, value);
}

void destroyTree(Node* root) {
    if (!root) return;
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

long long sumSubtree(const Node* root) {
    if (!root) return 0;
    return static_cast<long long>(root->value)
        + sumSubtree(root->left) + sumSubtree(root->right);
}

void writeResults(const string& filename, long long leftSum, long long rightSum) {
    ofstream file(filename, ios::binary | ios::trunc);
    if (!file.is_open()) throw runtime_error("Ошибка открытия выходного файла: " + filename);
    file << "left_sum=" << leftSum << "\n" << "right_sum=" << rightSum;
    file.close();
    if (!file) throw runtime_error("Ошибка записи: " + filename);
}

int main(int argc, char* argv[]) {
    if (argc != 1 && argc != 3) {
        cerr << "Usage: program [input.bin result.txt]\n";
        return 1;
    }
    Node* root = nullptr;
    try {
        const vector<int> numbers = readNumbers(argc == 1 ? "input.bin" : argv[1]);
        root = buildTree(numbers);
        long long leftSum = 0, rightSum = 0;
        if (root != nullptr) {
            leftSum = sumSubtree(root->left);
            rightSum = sumSubtree(root->right);
        } else {
            cout << "Входной файл пуст. Дерево не построено.\n";
        }
        string output = argc == 1 ? "result.txt" : argv[2];
        writeResults(output, leftSum, rightSum);
        cout << "left_sum=" << leftSum << "\nright_sum=" << rightSum << "\n";
        cout << "Результаты записаны в " << output << '\n';
        destroyTree(root);
        return 0;
    } catch (const exception& error) {
        destroyTree(root);
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
