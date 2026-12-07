#include <algorithm>
#include <iostream>
#include <queue>
#include <stack>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using Matrix = vector<vector<int>>;

vector<int> dfs(const Matrix& graph, int start, vector<bool>& visited) {
    int n = static_cast<int>(graph.size());
    if (start < 0 || start >= n || visited[start]) return {};
    vector<int> order{start};
    stack<pair<int, int>> frames;
    frames.emplace(start, 0);
    visited[start] = true;

    while (!frames.empty()) {
        auto& [vertex, next] = frames.top();
        if (next == n) {
            frames.pop();
            continue;
        }
        int neighbor = next++;
        if (graph[vertex][neighbor] && !visited[neighbor]) {
            visited[neighbor] = true;
            order.push_back(neighbor);
            frames.emplace(neighbor, 0);
        }
    }
    return order;
}

vector<int> bfs(const Matrix& graph, int start, vector<int>& parent) {
    int n = static_cast<int>(graph.size());
    parent.assign(n, -1);
    if (start < 0 || start >= n) return {};

    vector<int> order;
    queue<int> pending;
    pending.push(start);
    parent[start] = start;

    while (!pending.empty()) {
        int vertex = pending.front();
        pending.pop();
        order.push_back(vertex);
        for (int neighbor = 0; neighbor < n; ++neighbor) {
            if (graph[vertex][neighbor] && parent[neighbor] == -1) {
                parent[neighbor] = vertex;
                pending.push(neighbor);
            }
        }
    }
    return order;
}

vector<int> restorePath(const vector<int>& parent, int end) {
    if (end < 0 || end >= static_cast<int>(parent.size()) || parent[end] == -1)
        return {};
    vector<int> path{end};
    while (parent[path.back()] != path.back())
        path.push_back(parent[path.back()]);
    reverse(path.begin(), path.end());
    return path;
}

void print(const vector<int>& values) {
    for (int value : values) cout << ' ' << value;
    cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const int n = 6, start = 0, end = 4;
    const vector<pair<int, int>> edges = {
        {0, 1}, {0, 3}, {0, 5}, {1, 2}, {1, 3}, {1, 4},
        {2, 3}, {2, 4}, {2, 5}, {3, 4}, {3, 5}, {4, 5}
    };
    Matrix graph(n, vector<int>(n));
    for (auto [u, v] : edges) graph[u][v] = graph[v][u] = 1;

    cout << "Вершин: " << n << ", рёбер: " << edges.size() << "\nМатрица смежности:\n  ";
    for (int v = 0; v < n; ++v) cout << ' ' << v;
    cout << '\n';
    for (int v = 0; v < n; ++v) {
        cout << v << ":";
        print(graph[v]);
    }

    vector<bool> visited(n);
    vector<int> parent;
    cout << "\nПоиск в глубину из вершины " << start << ':';
    print(dfs(graph, start, visited));
    cout << "Поиск в ширину из вершины " << start << ':';
    print(bfs(graph, start, parent));

    visited.assign(n, false);
    int count = 0;
    for (int v = 0; v < n; ++v) {
        if (visited[v]) continue;
        cout << "Компонента " << ++count << ':';
        print(dfs(graph, v, visited));
    }
    cout << "Всего компонент: " << count << '\n';

    auto path = restorePath(parent, end);
    cout << "Кратчайший путь из " << start << " в " << end << ':';
    if (path.empty()) cout << " пути нет\n";
    else {
        print(path);
        cout << "Длина пути в рёбрах: " << path.size() - 1 << '\n';
    }
}
