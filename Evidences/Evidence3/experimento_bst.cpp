// Ian Armando Borde Escobar A00846007

#include "BST.h"
#include "Heap.h"
#include "LectorJSON.h"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Ascending {
    bool operator()(std::uint32_t a, std::uint32_t b) const { return a < b; }
};

struct Descending {
    bool operator()(std::uint32_t a, std::uint32_t b) const { return a > b; }
};

struct Result {
    std::size_t nodes;
    std::size_t height;
    double average;
    std::size_t worst;
};

Result measure(const std::vector<std::uint32_t>& order) {
    BST<std::uint32_t> tree;
    for (std::size_t i = 0; i < order.size(); ++i) tree.insert(order[i]);

    std::vector<std::uint32_t> keys;
    tree.inorder([&keys](std::uint32_t key, unsigned long long) { keys.push_back(key); });

    unsigned long long sum = 0;
    std::size_t worst = 0;
    for (std::size_t i = 0; i < keys.size(); ++i) {
        std::size_t comparisons = 0;
        tree.search(keys[i], comparisons);
        sum += comparisons;
        if (comparisons > worst) worst = comparisons;
    }

    Result result;
    result.nodes = tree.size();
    result.height = tree.height();
    result.average = static_cast<double>(sum) / static_cast<double>(keys.size());
    result.worst = worst;
    return result;
}

void shuffle(std::vector<std::uint32_t>& values, std::mt19937& generator) {
    for (std::size_t i = values.size() - 1; i > 0; --i) {
        std::uniform_int_distribution<std::size_t> pick(0, i);
        const std::size_t j = pick(generator);
        const std::uint32_t temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }
}

void print(const std::string& name, const Result& r) {
    std::cout << std::left << std::setw(34) << name
              << std::right << std::setw(8) << r.nodes
              << std::setw(10) << r.height
              << std::setw(14) << std::fixed << std::setprecision(2) << r.average
              << std::setw(10) << r.worst << '\n';
}

int main(int argc, char* argv[]) {
    const std::string filename = argc > 1 ? argv[1] : "log607-3.json";

    BST<std::uint32_t> unused;
    const ReadReport report = readLog(filename, unused);

    std::vector<std::uint32_t> original;
    for (std::size_t i = 0; i < report.records.size(); ++i) original.push_back(report.records[i].ipNumber);

    std::vector<std::uint32_t> ascending = original;
    heapSort(ascending, Ascending());

    std::vector<std::uint32_t> descending = original;
    heapSort(descending, Descending());

    std::cout << "Registros validos: " << original.size() << '\n'
              << std::left << std::setw(34) << "Orden de insercion"
              << std::right << std::setw(8) << "Nodos"
              << std::setw(10) << "Altura"
              << std::setw(14) << "Comp. prom."
              << std::setw(10) << "Comp. max" << '\n';

    print("Orden del archivo", measure(original));
    print("IPs ordenadas ascendente", measure(ascending));
    print("IPs ordenadas descendente", measure(descending));

    const int runs = 20;
    double height = 0, average = 0, worst = 0;
    std::size_t minHeight = original.size(), maxHeight = 0;
    for (int seed = 1; seed <= runs; ++seed) {
        std::vector<std::uint32_t> mixed = original;
        std::mt19937 generator(seed);
        shuffle(mixed, generator);
        const Result r = measure(mixed);
        height += r.height;
        average += r.average;
        worst += r.worst;
        if (r.height < minHeight) minHeight = r.height;
        if (r.height > maxHeight) maxHeight = r.height;
    }

    Result mean;
    mean.nodes = measure(original).nodes;
    mean.height = static_cast<std::size_t>(height / runs + 0.5);
    mean.average = average / runs;
    mean.worst = static_cast<std::size_t>(worst / runs + 0.5);
    print("Aleatorio (promedio de 20 corridas)", mean);

    std::size_t ideal = 0;
    for (std::size_t capacity = 1; capacity < mean.nodes + 1; capacity *= 2) ++ideal;

    std::cout << "Altura aleatoria minima y maxima: " << minHeight << " y " << maxHeight << '\n'
              << "Altura minima posible con " << mean.nodes << " nodos: " << ideal << '\n';
    return 0;
}