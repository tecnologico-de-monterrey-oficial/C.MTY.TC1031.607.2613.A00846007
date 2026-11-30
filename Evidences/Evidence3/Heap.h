// Ian Armando Borde Escobar A00846007

#ifndef HEAP_H
#define HEAP_H

#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T, typename Compare>
class Heap {
private:
    std::vector<T> data;
    Compare compare;
    unsigned long long comparisons;

    bool higherPriority(const T& a, const T& b) {
        ++comparisons;
        return compare(a, b);
    }

    void siftUp(std::size_t index) {
        while (index > 0) {
            const std::size_t parent = (index - 1) / 2;
            if (!higherPriority(data[index], data[parent])) break;
            T temp = data[index];
            data[index] = data[parent];
            data[parent] = temp;
            index = parent;
        }
    }

    void siftDown(std::size_t index) {
        while (true) {
            const std::size_t left = 2 * index + 1;
            const std::size_t right = left + 1;
            std::size_t best = index;
            if (left < data.size() && higherPriority(data[left], data[best])) best = left;
            if (right < data.size() && higherPriority(data[right], data[best])) best = right;
            if (best == index) break;
            T temp = data[index];
            data[index] = data[best];
            data[best] = temp;
            index = best;
        }
    }

public:
    explicit Heap(const Compare& cmp = Compare()) : compare(cmp), comparisons(0) {}

    void push(const T& value) {
        data.push_back(value);
        siftUp(data.size() - 1);
    }

    T pop() {
        if (data.empty()) throw std::out_of_range("No se puede extraer de un heap vacio.");
        T result = data[0];
        if (data.size() == 1) {
            data.pop_back();
            return result;
        }
        data[0] = data.back();
        data.pop_back();
        siftDown(0);
        return result;
    }

    const T& top() const {
        if (data.empty()) throw std::out_of_range("Un heap vacio no tiene top.");
        return data[0];
    }

    std::size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }
    unsigned long long comparisonCount() const { return comparisons; }
    void resetComparisons() { comparisons = 0; }

    std::size_t height() const {
        std::size_t levels = 0;
        for (std::size_t nodes = data.size(); nodes > 0; nodes /= 2) ++levels;
        return levels;
    }
};

template <typename T, typename Compare>
void heapSort(std::vector<T>& values, const Compare& priority) {
    Heap<T, Compare> heap(priority);
    for (std::size_t i = 0; i < values.size(); ++i) heap.push(values[i]);
    for (std::size_t i = 0; i < values.size(); ++i) values[i] = heap.pop();
}

#endif
