#include <algorithm>
#include <codecvt>
#include <iostream>
#include <limits>
#include <locale>
#include <map>
#include <string>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

vector<size_t> prefixFunction(const u32string& pattern) {
    vector<size_t> prefix(pattern.size());
    for (size_t i = 1; i < pattern.size(); ++i) {
        size_t j = prefix[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) j = prefix[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        prefix[i] = j;
    }
    return prefix;
}

vector<size_t> findAll(const u32string& text, const u32string& pattern,
                       const vector<size_t>& prefix) {
    vector<size_t> positions;
    if (pattern.empty()) return positions;
    size_t j = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        while (j > 0 && text[i] != pattern[j]) j = prefix[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == pattern.size()) {
            positions.push_back(i + 1 - j);
            j = prefix[j - 1];
        }
    }
    return positions;
}

char32_t lowerLetter(char32_t c) {
    if (c >= U'А' && c <= U'Я') return c + (U'а' - U'А');
    if (c >= U'A' && c <= U'Z') return c + (U'a' - U'A');
    if (c == U'Ё') return U'ё';
    if ((c >= U'а' && c <= U'я') || (c >= U'a' && c <= U'z') || c == U'ё') return c;
    return 0;
}

vector<pair<u32string, int>> topWords(const u32string& text, size_t k) {
    map<u32string, int> counts;
    u32string word;
    for (char32_t c : text) {
        c = lowerLetter(c);
        if (c) word += c;
        else if (!word.empty()) {
            ++counts[word];
            word.clear();
        }
    }
    if (!word.empty()) ++counts[word];

    vector<pair<u32string, int>> words(counts.begin(), counts.end());
    sort(words.begin(), words.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    if (words.size() > k) words.resize(k);
    return words;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    wstring_convert<codecvt_utf8<char32_t>, char32_t> utf8;
    string input;
    cout << "Введите текст:\n";
    if (!getline(cin, input)) return 1;
    cout << "Текст: " << input << '\n';
    auto text = utf8.from_bytes(input);

    int count;
    cout << "Введите число образцов:\n";
    if (!(cin >> count) || count < 0) return 1;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Введите образцы, каждый с новой строки.\n";

    for (int i = 0; i < count; ++i) {
        if (!getline(cin, input)) return 1;
        auto pattern = utf8.from_bytes(input);
        auto prefix = prefixFunction(pattern);
        auto positions = findAll(text, pattern, prefix);
        cout << "\nОбразец: «" << input << "»\nПрефикс-функция:";
        for (size_t value : prefix) cout << ' ' << value;
        cout << "\nПозиции с нуля:";
        if (positions.empty()) cout << " вхождений нет";
        for (size_t value : positions) cout << ' ' << value;
        cout << '\n';
    }

    int k;
    cout << "\nВведите K для списка частых слов:\n";
    if (!(cin >> k) || k < 0) return 1;
    cout << "Самые частые слова (K = " << k << "):\n";
    auto words = topWords(text, k);
    if (words.empty()) cout << "Список пуст\n";
    for (const auto& [word, count] : words)
        cout << utf8.to_bytes(word) << " — " << count << '\n';
}
