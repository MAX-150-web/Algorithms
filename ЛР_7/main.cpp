#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void quickPart(vector<int>& a, int left, int right) {
    if (left >= right) return;
    int pivot = a[left + (right - left) / 2];
    int i = left, j = right;
    while (i <= j) {
        while (a[i] < pivot) ++i;
        while (a[j] > pivot) --j;
        if (i <= j) {
            swap(a[i], a[j]);
            ++i;
            --j;
        }
    }
    quickPart(a, left, j);
    quickPart(a, i, right);
}

void quickSort(vector<int>& a) {
    quickPart(a, 0, static_cast<int>(a.size()) - 1);
}

void mergePart(vector<int>& a, vector<int>& temp, int left, int right) {
    if (right - left < 2) return;
    int mid = left + (right - left) / 2;
    mergePart(a, temp, left, mid);
    mergePart(a, temp, mid, right);

    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i < mid) temp[k++] = a[i++];
    while (j < right) temp[k++] = a[j++];
    for (int p = left; p < right; ++p) a[p] = temp[p];
}

void mergeSort(vector<int>& a) {
    vector<int> temp(a.size());
    mergePart(a, temp, 0, static_cast<int>(a.size()));
}

void siftDown(vector<int>& a, int n, int root) {
    while (root < n / 2) {
        int child = 2 * root + 1;
        if (child + 1 < n && a[child + 1] > a[child]) ++child;
        if (a[root] >= a[child]) break;
        swap(a[root], a[child]);
        root = child;
    }
}

void heapSort(vector<int>& a) {
    int n = static_cast<int>(a.size());
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(a, n, i);
    for (int end = n - 1; end > 0; --end) {
        swap(a[0], a[end]);
        siftDown(a, end, 0);
    }
}

double measure(const vector<int>& data, void (*sort)(vector<int>&)) {
    vector<int> a = data;
    auto begin = chrono::steady_clock::now();
    sort(a);
    auto end = chrono::steady_clock::now();
    if (!is_sorted(a.begin(), a.end()))
        throw runtime_error("Ошибка сортировки");
    return chrono::duration<double, micro>(end - begin).count();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    mt19937 random(10);
    uniform_int_distribution<int> value(-100000, 100000);
    const int repeats = 15;

    cout << "Среднее время 15 запусков, мкс\n";
    cout << "N       Быстрая   Слиянием   Пирамидальная\n";
    cout << fixed << setprecision(1) << left;
    for (int n : {1000, 2000, 5000, 10000}) {
        double quick = 0, merge = 0, heap = 0;
        for (int i = 0; i < repeats; ++i) {
            vector<int> data(n);
            for (int& x : data) x = value(random);
            quick += measure(data, quickSort);
            merge += measure(data, mergeSort);
            heap += measure(data, heapSort);
        }
        cout << setw(8) << n << setw(10) << quick / repeats
             << setw(11) << merge / repeats << heap / repeats << '\n';
    }
    cout << "Порядок элементов проверен во всех запусках.\n";
}
