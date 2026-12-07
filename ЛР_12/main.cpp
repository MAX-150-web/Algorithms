#include <algorithm>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using Graph = vector<vector<pair<int, int>>>;
using Matrix = vector<vector<long long>>;
constexpr long long infinity = numeric_limits<long long>::max() / 4;

vector<long long> dijkstra(const Graph& graph, int start, vector<int>& parent) {
    int n = static_cast<int>(graph.size());
    vector<long long> dist(n, infinity);
    parent.assign(n, -1);
    if (start < 0 || start >= n) return dist;

    using Step = pair<long long, int>;
    priority_queue<Step, vector<Step>, greater<Step>> pending;
    dist[start] = 0;
    pending.emplace(0, start);

    while (!pending.empty()) {
        auto [cost, u] = pending.top();
        pending.pop();
        if (cost != dist[u]) continue;
        for (auto [v, weight] : graph[u]) {
            if (cost + weight < dist[v]) {
                dist[v] = cost + weight;
                parent[v] = u;
                pending.emplace(dist[v], v);
            }
        }
    }
    return dist;
}

Matrix floydWarshall(const Graph& graph) {
    int n = static_cast<int>(graph.size());
    Matrix dist(n, vector<long long>(n, infinity));
    for (int u = 0; u < n; ++u) {
        dist[u][u] = 0;
        for (auto [v, weight] : graph[u])
            dist[u][v] = min(dist[u][v], static_cast<long long>(weight));
    }

    for (int k = 0; k < n; ++k)
        for (int u = 0; u < n; ++u)
            if (dist[u][k] != infinity)
                for (int v = 0; v < n; ++v)
                    if (dist[k][v] != infinity)
                        dist[u][v] = min(dist[u][v], dist[u][k] + dist[k][v]);

    return dist;
}

long long radius(const Matrix& dist) {
    long long value = infinity;
    for (const auto& row : dist)
        value = min(value, *max_element(row.begin(), row.end()));
    return value;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const Graph graph = {
        {{1, 4}, {2, 10}, {4, 20}},
        {{2, 2}, {3, 8}},
        {{3, 1}, {4, 7}},
        {{4, 3}},
        {{0, 5}}
    };
    const int start = 0, end = 4;
    vector<int> parent;
    auto dist = dijkstra(graph, start, parent);

    cout << "Дейкстра. Кратчайший путь из " << start << " в " << end << ':';
    if (dist[end] == infinity) cout << " пути нет\n";
    else {
        vector<int> path;
        for (int v = end; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        for (int v : path) cout << ' ' << v;
        cout << "\nДлина пути: " << dist[end] << '\n';
    }

    auto all = floydWarshall(graph);
    cout << "\nФлойд–Уоршелл. Матрица кратчайших расстояний:\n   ";
    for (size_t v = 0; v < graph.size(); ++v) cout << setw(4) << v;
    cout << '\n';
    for (size_t u = 0; u < graph.size(); ++u) {
        cout << u << ": ";
        for (long long value : all[u]) {
            if (value == infinity) cout << setw(4) << '-';
            else cout << setw(4) << value;
        }
        cout << '\n';
    }
    long long r = radius(all);
    if (r == infinity) cout << "Конечного радиуса нет\n";
    else cout << "Радиус графа: " << r << '\n';
}
