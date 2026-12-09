#include <algorithm>
#include <codecvt>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using Table = vector<vector<long long>>;

struct Item {
    int weight, value;
};

struct Packing {
    Table table;
    vector<int> selected;
};

Packing knapsack(const vector<Item>& items, int capacity, int limit) {
    int n = static_cast<int>(items.size());
    limit = min(limit, n);
    Table dp(limit + 1, vector<long long>(capacity + 1));
    vector<vector<vector<bool>>> take(n,
        vector<vector<bool>>(limit + 1, vector<bool>(capacity + 1)));

    for (int i = 0; i < n; ++i) {
        auto [weight, value] = items[i];
        for (int k = limit; k > 0; --k) {
            for (int w = capacity; w >= weight; --w) {
                long long candidate = dp[k - 1][w - weight] + value;
                if (candidate > dp[k][w]) {
                    dp[k][w] = candidate;
                    take[i][k][w] = true;
                }
            }
        }
    }

    vector<int> selected;
    int k = limit, w = capacity;
    for (int i = n - 1; i >= 0 && k > 0; --i) {
        if (take[i][k][w]) {
            selected.push_back(i);
            w -= items[i].weight;
            --k;
        }
    }
    reverse(selected.begin(), selected.end());
    return {dp, selected};
}

struct Common {
    Table table;
    u32string sequence;
};

Common lcs(const u32string& a, const u32string& b, int limit) {
    size_t m = a.size(), n = b.size();
    Table dp(m + 1, vector<long long>(n + 1));
    for (size_t i = 1; i <= m; ++i) {
        for (size_t j = 1; j <= n; ++j) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = min<long long>(limit, dp[i - 1][j - 1] + 1);
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    u32string result;
    long long remaining = dp[m][n];
    while (remaining > 0) {
        if (a[m - 1] == b[n - 1]) {
            result += a[m - 1];
            --m;
            --n;
            --remaining;
        } else if (dp[m - 1][n] >= remaining) {
            --m;
        } else {
            --n;
        }
    }
    reverse(result.begin(), result.end());
    return {dp, result};
}

void printTable(const Table& table) {
    for (const auto& row : table) {
        for (long long value : row) cout << setw(4) << value;
        cout << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n, capacity, limit;
    cout << "Введите число предметов, вместимость и максимум предметов: ";
    if (!(cin >> n >> capacity >> limit) || n < 0 || capacity < 0 || limit < 0) return 1;
    cout << "Предметов: " << n << ", вместимость: " << capacity << ", максимум: " << limit << '\n';
    cout << "Введите вес и ценность каждого предмета.\n";
    vector<Item> items(n);
    for (int i = 0; i < n; ++i) {
        if (!(cin >> items[i].weight >> items[i].value) || items[i].weight < 0) return 1;
        cout << "Предмет " << i + 1 << ": вес " << items[i].weight
             << ", ценность " << items[i].value << '\n';
    }

    auto packing = knapsack(items, capacity, limit);
    cout << "Максимальная стоимость: " << packing.table.back().back() << '\n';
    cout << "Выбранные предметы:";
    int weight = 0;
    for (int i : packing.selected) {
        cout << ' ' << i + 1;
        weight += items[i].weight;
    }
    if (packing.selected.empty()) cout << " нет";
    cout << "\nОбщий вес: " << weight << "\nТаблица ДП для рюкзака:\n";
    printTable(packing.table);

    cout << "\nВведите максимальную длину подпоследовательности: ";
    if (!(cin >> limit) || limit < 0) return 1;
    cout << limit << '\n';
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Введите две строки, каждую с новой строки.\n";
    string first, second;
    if (!getline(cin, first) || !getline(cin, second)) return 1;
    wstring_convert<codecvt_utf8<char32_t>, char32_t> utf8;
    auto answer = lcs(utf8.from_bytes(first), utf8.from_bytes(second), limit);
    cout << "Первая строка: " << first << "\nВторая строка: " << second << '\n';
    cout << "Длина подпоследовательности: " << answer.sequence.size() << '\n';
    cout << "Подпоследовательность: ";
    if (answer.sequence.empty()) cout << "пустая\n";
    else cout << utf8.to_bytes(answer.sequence) << '\n';
    cout << "Таблица ДП для подпоследовательности:\n";
    printTable(answer.table);
}
