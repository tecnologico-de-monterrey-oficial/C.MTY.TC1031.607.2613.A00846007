// Ian Armando Borde Escobar A00846007

#ifndef HEAP_H
#define HEAP_H

#include <cstddef>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template<typename T, typename Prioridad = std::greater<T>>
class Heap {
    std::vector<T> heap;
    Prioridad precede;

    void shiftDown(std::size_t index) {
        while (index < size() / 2) {
            auto hijo = index * 2 + 1;
            if (hijo + 1 < size() && precede(heap[hijo + 1], heap[hijo])) ++hijo;
            if (!precede(heap[hijo], heap[index])) break;
            std::swap(heap[index], heap[hijo]);
            index = hijo;
        }
    }

public:
    Heap() = default;

    explicit Heap(std::vector<T> list) : heap(std::move(list)) {
        for (auto padre = size() / 2; padre > 0; --padre) shiftDown(padre - 1);
    }

    bool empty() const { return heap.empty(); }
    std::size_t size() const { return heap.size(); }

    T top() const {
        if (empty()) throw std::out_of_range("Heap vacio");
        return heap.front();
    }

    T pop() {
        T dato = top();
        heap.front() = heap.back();
        heap.pop_back();
        shiftDown(0);
        return dato;
    }

    void push(T dato) {
        heap.push_back(dato);
        auto index = size() - 1;
        while (index > 0) {
            auto padre = (index - 1) / 2;
            if (!precede(heap[index], heap[padre])) break;
            std::swap(heap[index], heap[padre]);
            index = padre;
        }
    }

    void print() const {
        for (const T& dato : heap) std::cout << dato << ' ';
        std::cout << '\n';
    }

    void printTree(std::size_t index, std::size_t space) const {
        if (index >= size()) return;
        printTree(2 * index + 2, space + 5);
        std::cout << std::string(space, ' ') << heap[index] << '\n';
        printTree(2 * index + 1, space + 5);
    }
};

template<typename T>
class MinHeap : public Heap<T, std::less<T>> {
public:
    using Heap<T, std::less<T>>::Heap;
};

template<class Cola, typename T>
std::vector<T> heapSort(const std::vector<T>& list) {
    Cola cola(list);
    std::vector<T> resultado;
    resultado.reserve(list.size());
    while (!cola.empty()) resultado.push_back(cola.pop());
    return resultado;
}

#endif