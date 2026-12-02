#include <cstdlib>
#include <iostream>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

unsigned long long factorial(unsigned int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

int fibonacci(int n) {
    if (n < 2) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

bool findPath(char maze[5][6], int row, int col) {
    if (row < 0 || row >= 5 || col < 0 || col >= 5) return false;
    if (maze[row][col] != '.') return false;

    maze[row][col] = '*';
    if ((row == 4 && col == 4) ||
        findPath(maze, row + 1, col) ||
        findPath(maze, row, col + 1) ||
        findPath(maze, row - 1, col) ||
        findPath(maze, row, col - 1)) return true;

    maze[row][col] = '.';
    return false;
}

void placeQueens(int row, int columns[4], int& solutions) {
    if (row == 4) {
        cout << "Решение " << ++solutions << ":\n";
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c)
                cout << (columns[r] == c ? "Ф " : ". ");
            cout << '\n';
        }
        return;
    }

    for (int col = 0; col < 4; ++col) {
        bool safe = true;
        for (int r = 0; r < row; ++r)
            if (columns[r] == col || abs(columns[r] - col) == row - r)
                safe = false;
        if (safe) {
            columns[row] = col;
            placeQueens(row + 1, columns, solutions);
        }
    }
}

void bubbleSort(int a[], int n) {
    for (int end = n - 1; end > 0; --end) {
        bool changed = false;
        for (int i = 0; i < end; ++i) {
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
                changed = true;
            }
        }
        if (!changed) break;
    }
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int value = a[i];
        int j = i;
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = value;
    }
}

void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int smallest = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[smallest]) smallest = j;
        if (smallest != i) swap(a[i], a[smallest]);
    }
}

struct Node {
    int value;
    Node* next = nullptr;
};

void selectionSort(Node* head) {
    for (Node* current = head; current; current = current->next) {
        Node* smallest = current;
        for (Node* p = current->next; p; p = p->next)
            if (p->value < smallest->value) smallest = p;
        if (smallest != current) swap(current->value, smallest->value);
    }
}

void showSort(const char* label, void (*sort)(int[], int)) {
    int a[] = {5, -2, 4, 1, 4};
    sort(a, 5);
    cout << label << ':';
    for (int value : a) cout << ' ' << value;
    cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Факториал: 5! = " << factorial(5) << '\n';
    cout << "Числа Фибоначчи:";
    for (int n = 0; n <= 8; ++n) cout << ' ' << fibonacci(n);

    char maze[5][6] = {".#...", ".#.#.", "...#.", "##.#.", "....."};
    cout << "\nЛабиринт 5 × 5 (# — стена, * — путь, 1 — вход, 2 — выход):\n";
    if (findPath(maze, 0, 0)) {
        maze[0][0] = '1';
        maze[4][4] = '2';
        for (auto& row : maze) cout << row << '\n';
    } else {
        cout << "Путь не найден\n";
    }

    int columns[4], solutions = 0;
    cout << "Ферзи 4 × 4:\n";
    placeQueens(0, columns, solutions);
    cout << "Всего решений: " << solutions << "\n\n";

    cout << "Исходные значения: 5 -2 4 1 4\n";
    showSort("Пузырьковая", bubbleSort);
    showSort("Вставками", insertionSort);
    showSort("Выбором", selectionSort);

    Node nodes[] = {{5}, {-2}, {4}, {1}, {4}};
    for (int i = 0; i < 4; ++i) nodes[i].next = &nodes[i + 1];
    selectionSort(nodes);
    cout << "Связный список, выбором:";
    for (Node* p = nodes; p; p = p->next) cout << ' ' << p->value;
    cout << '\n';
}