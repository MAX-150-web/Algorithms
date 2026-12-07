#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class Tree {
    struct Node {
        int key, height = 1;
        unique_ptr<Node> left, right;
        explicit Node(int key) : key(key) {}
    };

    using Link = unique_ptr<Node>;
    Link root;
    bool avl;

    static int height(const Link& n) { return n ? n->height : 0; }

    static int factor(const Link& n) {
        return height(n->left) - height(n->right);
    }

    static void update(const Link& n) {
        n->height = 1 + max(height(n->left), height(n->right));
    }

    static void rotate(Link& n, bool right) {
        auto& next = right ? n->left : n->right;
        auto top = move(next);
        auto& inner = right ? top->right : top->left;
        next = move(inner);
        update(n);
        inner = move(n);
        update(top);
        n = move(top);
    }

    static void balance(Link& n) {
        if (!n) return;
        update(n);
        if (factor(n) > 1) {
            if (factor(n->left) < 0) rotate(n->left, false);
            rotate(n, true);
        } else if (factor(n) < -1) {
            if (factor(n->right) > 0) rotate(n->right, true);
            rotate(n, false);
        }
    }

    static void insert(Link& n, int key) {
        if (!n) n = make_unique<Node>(key);
        else if (key != n->key) {
            insert(key < n->key ? n->left : n->right, key);
            balance(n);
        }
    }

    static void remove(Link& n, int key) {
        if (!n) return;
        if (key < n->key) remove(n->left, key);
        else if (key > n->key) remove(n->right, key);
        else if (!n->left || !n->right) {
            auto child = move(n->left ? n->left : n->right);
            n = move(child);
        } else {
            const Node* next = n->right.get();
            while (next->left) next = next->left.get();
            n->key = next->key;
            remove(n->right, n->key);
        }
        balance(n);
    }

    static void print(const Link& n, int depth) {
        if (!n) return;
        print(n->right, depth + 1);
        cout << string(depth * 4, ' ') << n->key << " (" << n->height << ")\n";
        print(n->left, depth + 1);
    }

public:
    explicit Tree(bool avl = true) : avl(avl) {}

    ~Tree() {
        while (root) {
            if (root->left) rotate(root, true);
            else {
                auto right = move(root->right);
                root = move(right);
            }
        }
    }

    void insert(int key) {
        if (avl) {
            insert(root, key);
            return;
        }
        auto slot = &root;
        while (*slot && (*slot)->key != key)
            slot = key < (*slot)->key ? &(*slot)->left : &(*slot)->right;
        if (!*slot) *slot = make_unique<Node>(key);
    }

    bool search(int key) const {
        const Node* n = root.get();
        while (n && n->key != key)
            n = key < n->key ? n->left.get() : n->right.get();
        return n != nullptr;
    }

    void remove(int key) { remove(root, key); }
    int rootKey() const { return root->key; }
    void print() const { print(root, 0); }
};

class Trie {
    struct Node {
        map<unsigned char, unique_ptr<Node>> children;
        bool word = false;
    };

    Node root;

    static bool remove(Node& n, const string& word, size_t i) {
        if (i == word.size()) {
            if (!n.word) return false;
            n.word = false;
            return true;
        }
        auto it = n.children.find(word[i]);
        if (it == n.children.end() || !remove(*it->second, word, i + 1)) return false;
        if (!it->second->word && it->second->children.empty()) n.children.erase(it);
        return true;
    }

public:
    void insert(const string& word) {
        auto n = &root;
        for (unsigned char ch : word) {
            auto& child = n->children[ch];
            if (!child) child = make_unique<Node>();
            n = child.get();
        }
        n->word = true;
    }

    bool search(const string& word) const {
        const auto* n = &root;
        for (unsigned char ch : word) {
            auto it = n->children.find(ch);
            if (it == n->children.end()) return false;
            n = it->second.get();
        }
        return n->word;
    }

    bool remove(const string& word) { return remove(root, word, 0); }
};

pair<double, double> measure(const vector<int>& keys, const vector<int>& queries, bool avl) {
    using Clock = chrono::steady_clock;
    using Milliseconds = chrono::duration<double, milli>;
    Tree tree(avl);
    auto start = Clock::now();
    for (int key : keys) tree.insert(key);
    auto inserted = Clock::now();
    size_t found = 0;
    for (int key : queries) found += tree.search(key);
    auto searched = Clock::now();
    if (found != queries.size()) throw logic_error("Не все ключи найдены");
    return {Milliseconds(inserted - start).count(), Milliseconds(searched - inserted).count()};
}

void measurements() {
    mt19937 random(10);
    cout << fixed << setprecision(3);
    cout << "Время, мс       |     N | Вставка BST |   Поиск BST | Вставка AVL |   Поиск AVL\n";
    for (int size : {1000, 5000, 10000}) {
        vector<int> sorted(size);
        iota(sorted.begin(), sorted.end(), 1);
        auto mixed = sorted;
        shuffle(mixed.begin(), mixed.end(), random);
        for (bool shuffled : {true, false}) {
            const auto& keys = shuffled ? mixed : sorted;
            auto [bstInsert, bstSearch] = measure(keys, mixed, false);
            auto [avlInsert, avlSearch] = measure(keys, mixed, true);
            cout << (shuffled ? "Случайные      " : "По возрастанию ")
                 << " | " << setw(5) << size
                 << " | " << setw(11) << bstInsert << " | " << setw(11) << bstSearch
                 << " | " << setw(11) << avlInsert << " | " << setw(11) << avlSearch << '\n';
        }
    }
}

void showRotation(const string& name, int a, int b, int c) {
    Tree tree;
    for (int key : {a, b, c}) tree.insert(key);
    cout << name << ": корень " << tree.rootKey() << '\n';
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc > 1 && string(argv[1]) == "--time") {
        measurements();
        return 0;
    }

    cout << "Проверка поворотов после трёх вставок:\n";
    showRotation("Правый", 30, 20, 10);
    showRotation("Левый", 10, 20, 30);
    showRotation("Левый-правый", 30, 10, 20);
    showRotation("Правый-левый", 10, 30, 20);

    Tree tree;
    for (int key : {30, 20, 40, 10, 25, 50, 5, 15}) tree.insert(key);
    cout << "\nAVL до удаления (в скобках высота узла):\n";
    tree.print();
    cout << "Ключ 25: " << (tree.search(25) ? "найден" : "не найден") << '\n';
    cout << "Ключ 99: " << (tree.search(99) ? "найден" : "не найден") << '\n';
    tree.remove(30);
    cout << "\nAVL после удаления корня 30:\n";
    tree.print();

    Trie trie;
    for (const char* word : {"Кот", "Коты", "кот"}) trie.insert(word);
    auto showWord = [&](const string& word) {
        cout << "«" << word << "»: " << (trie.search(word) ? "найдено" : "не найдено") << '\n';
    };
    cout << "\nПрефиксное дерево до удаления:\n";
    for (const char* word : {"Кот", "кот", "КОТ"}) showWord(word);
    trie.remove("Кот");
    cout << "После удаления «Кот»:\n";
    for (const char* word : {"Кот", "Коты", "кот"}) showWord(word);
}
