#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class AvlTree {
    struct Node {
        int key, height = 1;
        unique_ptr<Node> left, right;
        explicit Node(int key) : key(key) {}
    };

    using Link = unique_ptr<Node>;
    Link root;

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

    static void inOrder(const Link& n) {
        if (!n) return;
        inOrder(n->left);
        cout << ' ' << n->key;
        inOrder(n->right);
    }

public:
    void insert(int key) { insert(root, key); }

    bool search(int key) const {
        const Node* n = root.get();
        while (n && n->key != key)
            n = key < n->key ? n->left.get() : n->right.get();
        return n != nullptr;
    }

    void remove(int key) { remove(root, key); }
    void print() const {
        cout << "Ключи:";
        inOrder(root);
        cout << '\n';
        if (root) cout << "Корень: " << root->key << ", высота: " << root->height << '\n';
    }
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

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    AvlTree tree;
    for (int key : {10, 20, 30, 40, 50, 25}) tree.insert(key);
    cout << "AVL-дерево после вставки:\n";
    tree.print();

    tree.remove(30);
    cout << "AVL-дерево после удаления ключа 30:\n";
    tree.print();
    cout << "Ключ 30: " << (tree.search(30) ? "найден" : "не найден") << '\n';
    cout << "Ключ 25: " << (tree.search(25) ? "найден" : "не найден") << '\n';

    Trie trie;
    for (const char* word : {"кот", "котик", "дом"}) trie.insert(word);
    cout << "\nПрефиксное дерево после вставки:\n";
    cout << "Слово «кот»: " << (trie.search("кот") ? "найдено" : "не найдено") << '\n';
    trie.remove("кот");
    cout << "После удаления слова «кот»:\n";
    cout << "Слово «кот»: " << (trie.search("кот") ? "найдено" : "не найдено") << '\n';
    cout << "Слово «котик»: " << (trie.search("котик") ? "найдено" : "не найдено") << '\n';
}
