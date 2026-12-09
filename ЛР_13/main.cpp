#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <queue>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Edge {
    int from, to, cost;
};

class DSU {
    vector<int> parent, size;

public:
    explicit DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int v) {
        if (parent[v] != v) parent[v] = find(parent[v]);
        return parent[v];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

vector<Edge> prim(int n, const vector<Edge>& roads) {
    if (n == 0) return {};
    vector<vector<pair<int, int>>> graph(n);
    for (auto [u, v, cost] : roads) {
        graph[u].emplace_back(v, cost);
        graph[v].emplace_back(u, cost);
    }

    using Candidate = tuple<int, int, int>;
    priority_queue<Candidate, vector<Candidate>, greater<Candidate>> pending;
    vector<bool> used(n);
    vector<Edge> tree;
    pending.emplace(0, -1, 0);
    while (!pending.empty()) {
        auto [cost, u, v] = pending.top();
        pending.pop();
        if (used[v]) continue;
        used[v] = true;
        if (u != -1) tree.push_back({u, v, cost});
        for (auto [next, weight] : graph[v])
            if (!used[next]) pending.emplace(weight, v, next);
    }
    return tree;
}

vector<Edge> kruskal(vector<Edge> roads, DSU& sets) {
    sort(roads.begin(), roads.end(), [](const Edge& a, const Edge& b) {
        return tie(a.cost, a.from, a.to) < tie(b.cost, b.from, b.to);
    });
    vector<Edge> tree;
    for (const auto& road : roads)
        if (sets.unite(road.from, road.to)) tree.push_back(road);
    return tree;
}

long long totalCost(const vector<Edge>& tree) {
    long long total = 0;
    for (const auto& road : tree) total += road.cost;
    return total;
}

void printRoads(const vector<Edge>& tree, const vector<string>& cities) {
    for (auto [u, v, cost] : tree)
        cout << cities[u] << " — " << cities[v] << ", стоимость " << cost << '\n';
}

void showNetwork(const vector<string>& cities, const vector<Edge>& roads) {
    int n = static_cast<int>(cities.size());
    DSU sets(n);
    auto tree = kruskal(roads, sets);
    if (tree.size() + 1 == cities.size()) {
        cout << "Дороги для строительства:\n";
        printRoads(tree, cities);
        cout << "Минимальная стоимость: " << totalCost(tree) << '\n';
        return;
    }

    cout << "Соединить все города нельзя. Компоненты связности:\n";
    vector<vector<int>> components(n);
    for (int v = 0; v < n; ++v) components[sets.find(v)].push_back(v);
    for (const auto& group : components) {
        if (group.empty()) continue;
        cout << "Города:";
        for (int v : group) cout << ' ' << cities[v];
        cout << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const vector<string> cities = {"А", "Б", "В", "Г", "Д", "Е"};
    vector<Edge> roads = {
        {0, 1, 4}, {0, 2, 3}, {1, 2, 2}, {1, 3, 2},
        {2, 4, 3}, {3, 4, 5}, {4, 5, 5}
    };
    auto tree = prim(static_cast<int>(cities.size()), roads);
    cout << "Прим. Рёбра в порядке добавления:\n";
    printRoads(tree, cities);
    cout << "Общая стоимость: " << totalCost(tree) << "\n\n";

    cout << "Краскал. Соединение шести городов:\n";
    showNetwork(cities, roads);
    roads.pop_back();
    cout << "\nПроверка без дороги Д — Е:\n";
    showNetwork(cities, roads);

    const int n = 1000;
    vector<Edge> large;
    for (int v = 0; v + 1 < n; ++v) {
        large.push_back({v, v + 1, 1});
        if (v + 2 < n) large.push_back({v, v + 2, 2});
    }
    DSU sets(n);
    auto largeTree = kruskal(large, sets);
    cout << "\nКраскал. Вершин: " << n << ", рёбер графа: " << large.size() << '\n';
    cout << "Рёбер в остове: " << largeTree.size() << ", вес: " << totalCost(largeTree) << '\n';
}
