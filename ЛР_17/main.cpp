#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
namespace fs = filesystem;

struct Music {
    string title, artist;
    int seconds, year, rating;

    Music(const string& title, const string& artist, int seconds, int year, int rating)
        : title(title), artist(artist), seconds(seconds), year(year), rating(rating) {}

    virtual ~Music() = default;
    virtual int kind() const = 0;

    void print() const {
        const char* types[] = {"Песня", "Альбом", "Исполнитель"};
        cout << types[kind() - 1] << " «" << title << "», " << artist
             << ", " << seconds << " с, " << year << " год, оценка " << rating << '\n';
    }
};

struct Song : Music {
    using Music::Music;
    int kind() const override { return 1; }
};

struct Album : Music {
    using Music::Music;
    int kind() const override { return 2; }
};

struct Performer : Music {
    using Music::Music;
    int kind() const override { return 3; }
};

using Catalog = vector<unique_ptr<Music>>;

unique_ptr<Music> makeMusic(int kind, const string& title, const string& artist,
                            int seconds, int year, int rating) {
    if (title.find_first_not_of(" \t") == string::npos ||
        artist.find_first_not_of(" \t") == string::npos)
        throw invalid_argument("Укажите название и исполнителя.");
    if (seconds < 0 || year < 1 || year > 9999 || rating < 0 || rating > 10)
        throw out_of_range("Некорректная длительность, год или оценка.");

    switch (kind) {
        case 1: return make_unique<Song>(title, artist, seconds, year, rating);
        case 2: return make_unique<Album>(title, artist, seconds, year, rating);
        case 3: return make_unique<Performer>(title, artist, seconds, year, rating);
        default: throw out_of_range("Неизвестный тип записи.");
    }
}

string readLine(const char* prompt) {
    cout << prompt << '\n';
    string value;
    if (!getline(cin, value)) throw runtime_error("Ввод завершён.");
    return value;
}

int readNumber(const char* prompt, int low, int high) {
    while (true) {
        try {
            istringstream input(readLine(prompt));
            long long value;
            char extra;
            if (!(input >> value) || (input >> extra))
                throw invalid_argument("Введите целое число.");
            if (value < low || value > high)
                throw out_of_range("Допустимый диапазон: " + to_string(low) + "–" + to_string(high) + ".");
            return static_cast<int>(value);
        } catch (const logic_error& e) {
            cout << "Ошибка: " << e.what() << '\n';
        }
    }
}

void requireItems(const Catalog& items) {
    if (items.empty()) throw logic_error("Каталог пуст.");
}

void save(const Catalog& items, const string& filename) {
    auto path = fs::u8path(filename);
    auto temporary = path;
    temporary += ".tmp";
    error_code error;
    if (fs::exists(temporary, error) || error)
        throw runtime_error("Нельзя подготовить файл. Укажите другое имя.");

    try {
        ofstream out(temporary);
        if (!out) throw runtime_error("Нельзя открыть файл для записи. Укажите другое имя.");
        for (const auto& item : items) {
            out << item->kind() << ' ' << quoted(item->title) << ' ' << quoted(item->artist)
                << ' ' << item->seconds << ' ' << item->year << ' ' << item->rating << '\n';
        }
        out.close();
        if (!out) throw runtime_error("Не удалось записать файл. Укажите другое имя.");
        fs::rename(temporary, path, error);
        if (error) throw runtime_error("Не удалось сохранить файл. Укажите другое имя.");
    } catch (...) {
        fs::remove(temporary, error);
        throw;
    }
}

void load(Catalog& items, const string& filename) {
    ifstream in(fs::u8path(filename));
    if (!in) throw runtime_error("Не удалось открыть файл для загрузки.");

    Catalog loaded;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        istringstream row(line);
        string title, artist;
        int kind, seconds, year, rating;
        if (!(row >> kind >> quoted(title) >> quoted(artist) >> seconds >> year >> rating))
            throw runtime_error("Некорректная запись в файле.");
        row >> ws;
        if (!row.eof()) throw runtime_error("Лишние данные в записи файла.");
        loaded.push_back(makeMusic(kind, title, artist, seconds, year, rating));
    }
    if (!in.eof() || in.bad()) throw runtime_error("Ошибка чтения файла.");
    items.swap(loaded);
}

void show(const Catalog& items, int field = 0, const string& query = "") {
    requireItems(items);
    bool found = false;
    for (size_t i = 0; i < items.size(); ++i) {
        const auto& item = *items[i];
        if (field && (field == 1 ? item.title : item.artist).find(query) == string::npos) continue;
        cout << i + 1 << ". ";
        item.print();
        found = true;
    }
    if (!found) cout << "Записи не найдены.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Catalog items;
    cout << "Музыкальный каталог\n"
         << "1 — добавить, 2 — список, 3 — сортировка, 4 — поиск\n"
         << "5 — удалить, 6 — сохранить, 7 — загрузить, 0 — выход\n";

    while (cin) {
        try {
            switch (readNumber("Команда:", 0, 7)) {
                case 0: return 0;
                case 1: {
                    int kind = readNumber("Тип (1 — песня, 2 — альбом, 3 — исполнитель):", 1, 3);
                    string title = readLine("Название:");
                    string artist = readLine("Исполнитель:");
                    int seconds = readNumber("Длительность в секундах:", 0, numeric_limits<int>::max());
                    int year = readNumber("Год:", 1, 9999);
                    int rating = readNumber("Оценка:", 0, 10);
                    items.push_back(makeMusic(kind, title, artist, seconds, year, rating));
                    cout << "Запись добавлена.\n";
                    break;
                }
                case 2: show(items); break;
                case 3: {
                    requireItems(items);
                    int key = readNumber("Поле (1 — длительность, 2 — год, 3 — оценка):", 1, 3);
                    stable_sort(items.begin(), items.end(), [key](const auto& a, const auto& b) {
                        if (key == 1) return a->seconds < b->seconds;
                        if (key == 2) return a->year < b->year;
                        return a->rating < b->rating;
                    });
                    cout << "Каталог отсортирован.\n";
                    break;
                }
                case 4: {
                    requireItems(items);
                    int field = readNumber("Поле (1 — название, 2 — исполнитель):", 1, 2);
                    show(items, field, readLine("Строка поиска:"));
                    break;
                }
                case 5: {
                    requireItems(items);
                    int index = readNumber("Номер записи:", 1, numeric_limits<int>::max());
                    if (static_cast<size_t>(index) > items.size())
                        throw out_of_range("Записи с таким номером нет.");
                    items.erase(items.begin() + index - 1);
                    cout << "Запись удалена.\n";
                    break;
                }
                case 6:
                    save(items, readLine("Имя файла для сохранения:"));
                    cout << "Данные сохранены.\n";
                    break;
                case 7:
                    load(items, readLine("Имя файла для загрузки:"));
                    cout << "Данные загружены, записей: " << items.size() << '\n';
                    break;
            }
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << '\n';
        }
    }
}
