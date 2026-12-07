#include <algorithm>
#include <climits>
#include <iostream>
#include <memory>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class BST {
    struct Node {
        int value;
        unique_ptr<Node> left, right;
        explicit Node(int value) : value(value) {}
    };

    unique_ptr<Node> root;

    static int height(const Node* n) {
        if (!n) return -1;
        return 1 + max(height(n->left.get()), height(n->right.get()));
    }

    static bool perfect(const Node* n, int level) {
        if (!n) return level == -1;
        return perfect(n->left.get(), level - 1) &&
               perfect(n->right.get(), level - 1);
    }

    static unique_ptr<Node> build(const vector<int>& a, size_t& i,
                                  long long low, long long high) {
        if (i == a.size() || a[i] <= low || a[i] >= high) return nullptr;
        auto n = make_unique<Node>(a[i++]);
        n->left = build(a, i, low, n->value);
        n->right = build(a, i, n->value, high);
        return n;
    }

    static void walk(const Node* n, int order) {
        if (!n) return;
        if (order == 0) cout << ' ' << n->value;
        walk(n->left.get(), order);
        if (order == 1) cout << ' ' << n->value;
        walk(n->right.get(), order);
        if (order == 2) cout << ' ' << n->value;
    }

    static void print(const Node* n, int depth) {
        if (!n) return;
        print(n->right.get(), depth + 1);
        cout << string(depth * 3, ' ') << n->value << '\n';
        print(n->left.get(), depth + 1);
    }

    static bool remove(unique_ptr<Node>& n, int value) {
        if (!n) return false;
        if (value < n->value) return remove(n->left, value);
        if (value > n->value) return remove(n->right, value);
        if (!n->left || !n->right) {
            auto child = move(n->left ? n->left : n->right);
            n = move(child);
        } else {
            const Node* next = n->right.get();
            while (next->left) next = next->left.get();
            n->value = next->value;
            remove(n->right, n->value);
        }
        return true;
    }

public:
    void insert(int value) {
        auto slot = &root;
        while (*slot) {
            if ((*slot)->value == value) return;
            slot = value < (*slot)->value ? &(*slot)->left : &(*slot)->right;
        }
        *slot = make_unique<Node>(value);
    }

    bool search(int value) const {
        const Node* n = root.get();
        while (n && n->value != value)
            n = value < n->value ? n->left.get() : n->right.get();
        return n != nullptr;
    }

    bool remove(int value) { return remove(root, value); }

    bool fromPreorder(const vector<int>& a) {
        size_t i = 0;
        auto tree = build(a, i, LLONG_MIN, LLONG_MAX);
        if (i != a.size()) return false;
        root = move(tree);
        return true;
    }

    int height() const { return height(root.get()); }
    bool isPerfect() const { return root && perfect(root.get(), height()); }

    bool minMax(int& minimum, int& maximum) const {
        if (!root) return false;
        const Node* a = root.get();
        const Node* b = root.get();
        while (a->left) a = a->left.get();
        while (b->right) b = b->right.get();
        minimum = a->value;
        maximum = b->value;
        return true;
    }

    void preOrder() const { walk(root.get(), 0); cout << '\n'; }
    void inOrder() const { walk(root.get(), 1); cout << '\n'; }
    void postOrder() const { walk(root.get(), 2); cout << '\n'; }
    void print() const { if (root) print(root.get(), 0); else cout << "Дерево пусто\n"; }

    void levelOrder() const {
        queue<const Node*> nodes;
        if (root) nodes.push(root.get());
        while (!nodes.empty()) {
            const Node* n = nodes.front();
            nodes.pop();
            cout << ' ' << n->value;
            if (n->left) nodes.push(n->left.get());
            if (n->right) nodes.push(n->right.get());
        }
        cout << '\n';
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    BST example;
    vector<int> prefix = {8, 4, 2, 6, 12, 10, 14};
    if (!example.fromPreorder(prefix)) return 1;
    cout << "Восстановленное дерево по префиксу 8 4 2 6 12 10 14\n";
    cout << "Прямой обход:"; example.preOrder();
    cout << "Симметричный обход:"; example.inOrder();
    cout << "Обратный обход:"; example.postOrder();
    cout << "Обход по уровням:"; example.levelOrder();
    cout << "Совершенное: " << (example.isPerfect() ? "да" : "нет") << '\n';
    example.remove(2);
    cout << "После удаления листа 2: " << (example.isPerfect() ? "да" : "нет") << '\n';

    vector<int> values(50);
    iota(values.begin(), values.end(), 1);
    mt19937 random(10);
    shuffle(values.begin(), values.end(), random);
    values.resize(20);

    BST tree;
    cout << "\nСлучайные числа:";
    for (int value : values) {
        tree.insert(value);
        cout << ' ' << value;
    }
    cout << "\nСимметричный обход:"; tree.inOrder();
    int minimum = 0, maximum = 0;
    tree.minMax(minimum, maximum);
    cout << "Минимум: " << minimum << ", максимум: " << maximum
         << ", высота в рёбрах: " << tree.height() << '\n';

    cout << "Введите число для удаления: ";
    int value;
    if (!(cin >> value)) return 0;
    if (!tree.search(value)) {
        cout << "Число " << value << " не найдено\n";
        return 0;
    }
    tree.remove(value);
    cout << "Удалено: " << value << "\nОбход после удаления:";
    tree.inOrder();
    cout << "Дерево после удаления (правые ветви сверху):\n";
    tree.print();
}