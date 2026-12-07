#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int lowerIndex(const vector<int>& a, int target) {
    int left = 0, right = static_cast<int>(a.size());
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (a[mid] < target) left = mid + 1;
        else right = mid;
    }
    return left;
}

int closestIndex(const vector<int>& a, int target) {
    if (a.empty()) return -1;
    int left = lowerIndex(a, target);
    if (left == 0) return 0;
    if (left == static_cast<int>(a.size())) return left - 1;
    long long before = static_cast<long long>(target) - a[left - 1];
    long long after = static_cast<long long>(a[left]) - target;
    return before <= after ? left - 1 : left;
}

class HashTable {
    enum State { Empty, Used, Deleted };

    struct Entry {
        string key, value;
        State state = Empty;
    };

    vector<Entry> cells;

    size_t hashIndex(const string& key) const {
        uint64_t hash = 14695981039346656037ull;
        for (unsigned char ch : key) hash = (hash ^ ch) * 1099511628211ull;
        return hash % cells.size();
    }

    size_t locate(const string& key) const {
        size_t pos = hashIndex(key);
        for (size_t step = 0; step < cells.size(); ++step) {
            if (cells[pos].state == Empty) break;
            if (cells[pos].state == Used && cells[pos].key == key) return pos;
            pos = (pos + 1) % cells.size();
        }
        return cells.size();
    }

public:
    explicit HashTable(size_t capacity) : cells(capacity ? capacity : 1) {}

    bool insert(const string& key, const string& value) {
        size_t pos = hashIndex(key), slot = cells.size();
        for (size_t step = 0; step < cells.size(); ++step) {
            const Entry& entry = cells[pos];
            if (entry.state != Used && slot == cells.size()) slot = pos;
            if (entry.state == Empty) break;
            if (entry.state == Used && entry.key == key) {
                slot = pos;
                break;
            }
            pos = (pos + 1) % cells.size();
        }
        if (slot == cells.size()) return false;
        cells[slot] = {key, value, Used};
        return true;
    }

    const string* find(const string& key) const {
        size_t pos = locate(key);
        return pos == cells.size() ? nullptr : &cells[pos].value;
    }

    bool remove(const string& key) {
        size_t pos = locate(key);
        if (pos == cells.size()) return false;
        cells[pos].state = Deleted;
        return true;
    }
};

void show(const HashTable& table, const string& key) {
    const string* value = table.find(key);
    cout << key << ": " << (value ? *value : "не найдено") << '\n';
}

bool measure(int n, mt19937& random) {
    vector<int> data(n);
    HashTable table(2 * n + 1);
    for (int i = 0; i < n; ++i) {
        data[i] = 2 * i;
        if (!table.insert(to_string(data[i]), "найдено")) return false;
    }

    uniform_int_distribution<int> value(0, 2 * n - 1);
    vector<int> queries(20000);
    vector<string> keys(queries.size());
    for (size_t i = 0; i < queries.size(); ++i) {
        queries[i] = value(random);
        keys[i] = to_string(queries[i]);
    }

    int binaryHits = 0, hashHits = 0;
    using Clock = chrono::steady_clock;
    auto start = Clock::now();
    for (int query : queries) {
        int i = lowerIndex(data, query);
        binaryHits += i < n && data[i] == query;
    }
    auto middle = Clock::now();
    for (const string& key : keys) hashHits += table.find(key) != nullptr;
    auto end = Clock::now();

    if (binaryHits != hashHits) return false;
    cout << left << setw(10) << n
         << setw(18) << chrono::duration_cast<chrono::microseconds>(middle - start).count()
         << setw(16) << chrono::duration_cast<chrono::microseconds>(end - middle).count()
         << binaryHits << '\n';
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    vector<int> values = {1, 3, 5, 7, 9, 13};
    cout << "Массив: 1 3 5 7 9 13\n";
    for (int target : {-4, 5, 8, 17})
        cout << "Ближайшее к " << target << ": "
             << values[closestIndex(values, target)] << '\n';

    HashTable table(5);
    table.insert("Луна", "спутник");
    table.insert("Звезда", "небесное тело");
    show(table, "Луна");
    table.remove("Луна");
    show(table, "Луна");
    show(table, "Звезда");
    table.insert("Луна", "спутник Земли");
    show(table, "Луна");

    mt19937 random(10);
    cout << "\n20 000 запросов на каждый размер, время в мкс\n";
    cout << "N         Двоичный поиск    Хеш-таблица     Найдено\n";
    for (int n : {1000, 10000, 100000}) {
        if (!measure(n, random)) {
            cerr << "Ошибка проверки поиска\n";
            return 1;
        }
    }
}