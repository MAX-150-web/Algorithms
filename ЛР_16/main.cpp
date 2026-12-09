#include <iostream>
#include <memory>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class Food {
    string name;
    int grams, kcalPer100g;
    inline static int alive = 0;

protected:
    Food(const string& name, int grams, int kcalPer100g)
        : name(name), grams(grams), kcalPer100g(kcalPer100g) {
        ++alive;
    }

    Food(const Food& other)
        : Food(other.name, other.grams, other.kcalPer100g) {}

public:
    virtual ~Food() { --alive; }

    virtual void cook() const = 0;
    virtual unique_ptr<Food> clone() const = 0;

    double calories() const { return grams * (kcalPer100g / 100.0); }

    void print() const {
        cout << name << " — " << grams << " г, " << calories() << " ккал\n";
    }

    static int count() { return alive; }
};

class Salad : public Food {
public:
    explicit Salad(int grams) : Food("Овощной салат", grams, 60) {}

    void cook() const override { cout << "Нарезать овощи и перемешать.\n"; }

    unique_ptr<Food> clone() const override { return make_unique<Salad>(*this); }
};

class Soup : public Food {
public:
    explicit Soup(int grams) : Food("Куриный суп", grams, 45) {}

    void cook() const override { cout << "Сварить овощи в бульоне.\n"; }

    unique_ptr<Food> clone() const override { return make_unique<Soup>(*this); }
};

class Dessert : public Food {
public:
    explicit Dessert(int grams) : Food("Яблочный пирог", grams, 350) {}

    void cook() const override { cout << "Запечь тесто с яблоками.\n"; }

    unique_ptr<Food> clone() const override { return make_unique<Dessert>(*this); }
};

class FoodFactory {
public:
    static unique_ptr<Food> create(int kind, int grams) {
        if (grams <= 0) return nullptr;
        switch (kind) {
            case 1: return make_unique<Salad>(grams);
            case 2: return make_unique<Soup>(grams);
            case 3: return make_unique<Dessert>(grams);
            default: return nullptr;
        }
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    vector<unique_ptr<Food>> menu;
    menu.push_back(FoodFactory::create(1, 150));
    menu.push_back(FoodFactory::create(2, 250));
    menu.push_back(FoodFactory::create(3, 80));

    cout << "Блюда в меню:\n";
    for (const auto& food : menu) {
        food->print();
        food->cook();
    }
    cout << "\nОбъектов после создания блюд: " << Food::count() << '\n';

    {
        auto copy = menu[1]->clone();
        cout << "Копия блюда:\n";
        copy->print();
        copy->cook();
        cout << "Объектов с копией: " << Food::count() << '\n';
    }

    cout << "Объектов после удаления копии: " << Food::count() << '\n';
    menu.clear();
    cout << "Объектов после очистки меню: " << Food::count() << '\n';
}
