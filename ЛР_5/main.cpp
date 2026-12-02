#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

template<class T>
class Deque {
    std::unique_ptr<T[]> data = std::make_unique<T[]>(4);
    int capacity = 4;
    int first = 0;
    int count = 0;

    void grow() {
        auto larger = std::make_unique<T[]>(capacity * 2);
        for (int i = 0; i < count; ++i) larger[i] = (*this)[i];
        data = std::move(larger);
        capacity *= 2;
        first = 0;
    }

public:
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
    const T& operator[](int i) const { return data[(first + i) % capacity]; }
    T& operator[](int i) { return data[(first + i) % capacity]; }

    T front() const {
        if (isEmpty()) throw std::underflow_error("Структура пуста");
        return (*this)[0];
    }

    T back() const {
        if (isEmpty()) throw std::underflow_error("Структура пуста");
        return (*this)[count - 1];
    }

    void push_front(T value) {
        if (count == capacity) grow();
        first = (first + capacity - 1) % capacity;
        data[first] = value;
        ++count;
    }

    void push_back(T value) {
        if (count == capacity) grow();
        (*this)[count++] = value;
    }

    T pop_front() {
        T value = front();
        first = (first + 1) % capacity;
        --count;
        return value;
    }

    T pop_back() {
        T value = back();
        --count;
        return value;
    }
};

class Stack {
    Deque<long long> data;

public:
    void push(long long value) { data.push_back(value); }
    long long pop() { return data.pop_back(); }
    long long top() const { return data.back(); }
    bool isEmpty() const { return data.isEmpty(); }
    int size() const { return data.size(); }
};

class Queue {
    Deque<int> data;

public:
    void enqueue(int value) { data.push_back(value); }
    int dequeue() { return data.pop_front(); }
    int front() const { return data.front(); }
    bool isEmpty() const { return data.isEmpty(); }
    int size() const { return data.size(); }

    void removeOdd() {
        int initialSize = size();
        for (int i = 0; i < initialSize; ++i) {
            int value = dequeue();
            if (value % 2 == 0) enqueue(value);
        }
    }
};

class PriorityQueue {
    Deque<int> heap;

public:
    bool isEmpty() const { return heap.isEmpty(); }
    int size() const { return heap.size(); }
    int top() const { return heap.front(); }

    void push(int value) {
        heap.push_back(value);
        for (int i = size() - 1; i > 0;) {
            int parent = (i - 1) / 2;
            if (heap[parent] >= heap[i]) break;
            std::swap(heap[parent], heap[i]);
            i = parent;
        }
    }

    int pop() {
        int value = top();
        if (size() == 1) return heap.pop_back();
        heap[0] = heap.pop_back();
        for (int i = 0; i < size() / 2;) {
            int child = 2 * i + 1;
            if (child + 1 < size() && heap[child + 1] > heap[child]) ++child;
            if (heap[i] >= heap[child]) break;
            std::swap(heap[i], heap[child]);
            i = child;
        }
        return value;
    }

    PriorityQueue merge(const PriorityQueue& other) const {
        PriorityQueue merged;
        for (int i = 0; i < size(); ++i) merged.push(heap[i]);
        for (int i = 0; i < other.size(); ++i) merged.push(other.heap[i]);
        return merged;
    }
};

long long evaluate(const std::string& expression) {
    std::istringstream input(expression);
    Stack terms;
    int number;
    if (!(input >> number)) throw std::invalid_argument("Ожидалось целое число");
    terms.push(number);

    char operation;
    while (input >> operation) {
        if ((operation != '+' && operation != '-') || !(input >> number))
            throw std::invalid_argument("Неверное выражение");
        terms.push(operation == '-' ? -1LL * number : number);
    }

    long long result = 0;
    while (!terms.isEmpty()) result += terms.pop();
    return result;
}

void printWindowMax(const int values[], int n, int k) {
    if (k < 1 || k > n) throw std::invalid_argument("Неверная длина окна");
    Deque<int> indices;
    for (int i = 0; i < n; ++i) {
        if (!indices.isEmpty() && indices.front() <= i - k) indices.pop_front();
        while (!indices.isEmpty() && values[indices.back()] <= values[i])
            indices.pop_back();
        indices.push_back(i);
        if (i >= k - 1) std::cout << ' ' << values[indices.front()];
    }
    std::cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Стек: -5 + 3 = " << evaluate("-5 + 3") << '\n';
    std::cout << "Стек: 7 - -3 = " << evaluate("7 - -3") << '\n';

    Queue queue;
    std::cout << "Исходная очередь:";
    for (int value : {1, 4, -3, 2, 0, 7, 6}) {
        queue.enqueue(value);
        std::cout << ' ' << value;
    }
    queue.removeOdd();
    std::cout << "\nОчередь без нечётных:";
    while (!queue.isEmpty()) std::cout << ' ' << queue.dequeue();

    int values[] = {1, 3, -1, -3, 5, 3, 6, 7};
    std::cout << "\nМассив:";
    for (int value : values) std::cout << ' ' << value;
    std::cout << "\nМаксимумы в окнах длины 3:";
    printWindowMax(values, 8, 3);

    PriorityQueue first, second;
    for (int value : {8, 6, 4}) first.push(value);
    for (int value : {9, 6, 2}) second.push(value);
    std::cout << "Приоритетные очереди: 8 6 4 и 9 6 2\n";
    auto merged = first.merge(second);
    std::cout << "После слияния:";
    while (!merged.isEmpty()) std::cout << ' ' << merged.pop();
    std::cout << '\n';
}
