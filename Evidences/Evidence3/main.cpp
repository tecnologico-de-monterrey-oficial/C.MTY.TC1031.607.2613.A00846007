// Ian Armando Borde Escobar A00846007

#include "BST.h"
#include "Heap.h"
#include "LectorJSON.h"
#include "Registro.h"

#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct RegistroAscending {
    bool operator()(const Registro& a, const Registro& b) const {
        if (a.ipNumber != b.ipNumber) return a.ipNumber < b.ipNumber;
        if (a.dateKey != b.dateKey) return a.dateKey < b.dateKey;
        if (a.timeKey != b.timeKey) return a.timeKey < b.timeKey;
        return a.message < b.message;
    }
};

struct RegistroDescending {
    bool operator()(const Registro& a, const Registro& b) const {
        return RegistroAscending()(b, a);
    }
};

bool readInteger(const std::string& prompt, int& number) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return false;

        std::istringstream input(line);
        char extra;
        if ((input >> number) && !(input >> extra)) return true;

        std::cout << "Entrada invalida. Escribe un numero entero.\n";
    }
}

int readPrediction() {
    std::cout << "Prediccion al duplicar registros:\n"
              << "  1. Aproximadamente igual\n"
              << "  2. Aproximadamente el doble\n"
              << "  3. Un poco mas del doble\n"
              << "  4. Aproximadamente cuatro veces\n";

    int choice;
    do {
        if (!readInteger("Elige 1-4: ", choice)) return 0;
        if (choice < 1 || choice > 4) std::cout << "Opcion fuera de rango.\n";
    } while (choice < 1 || choice > 4);

    return choice;
}

std::string predictionName(int choice) {
    if (choice == 1) return "aproximadamente igual";
    if (choice == 2) return "aproximadamente el doble";
    if (choice == 3) return "un poco mas del doble";
    return "aproximadamente cuatro veces";
}

int predictedClass(std::size_t n) {
    if (n <= 1) return 2;

    const double ratio =
        2.0 * std::log(2.0 * static_cast<double>(n)) /
        std::log(static_cast<double>(n));

    if (ratio < 1.2) return 1;
    if (ratio < 2.05) return 2;
    if (ratio < 3.0) return 3;
    return 4;
}

template <typename Compare>
void runHeapSort(
    const std::vector<Registro>& records,
    const std::string& outputName,
    const Compare& compare
) {
    const int prediction = readPrediction();
    if (prediction == 0) return;

    Heap<Registro, Compare> heap(compare);
    const std::chrono::steady_clock::time_point start =
        std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < records.size(); ++i) {
        heap.push(records[i]);
    }

    const std::size_t fullHeight = heap.height();
    const unsigned long long insertComparisons = heap.comparisonCount();

    std::ofstream output(outputName.c_str());
    if (!output) {
        std::cout << "No se pudo crear " << outputName << ".\n";
        return;
    }

    while (!heap.empty()) {
        const Registro& record = heap.top();
        output << record.month << ' ' << record.day << ' ' << record.year << ' '
               << record.time << ' ' << record.ip << ' ' << record.message << '\n';
        heap.pop();
    }

    output.close();

    const std::chrono::steady_clock::time_point finish =
        std::chrono::steady_clock::now();

    const double milliseconds =
        std::chrono::duration<double, std::milli>(finish - start).count();

    const int expected = predictedClass(records.size());
    const double ratio = records.size() <= 1
        ? 2.0
        : 2.0 * std::log(2.0 * records.size()) /
              std::log(static_cast<double>(records.size()));

    std::cout << "Archivo generado: " << outputName << '\n'
              << "Tiempo: " << std::fixed << std::setprecision(3)
              << milliseconds << " ms\n"
              << "Comparaciones del heap (push + pop): "
              << heap.comparisonCount() << '\n'
              << "Comparaciones durante inserciones: "
              << insertComparisons << '\n'
              << "Altura con todos los registros: "
              << fullHeight << " niveles\n"
              << "Prediccion elegida: "
              << predictionName(prediction) << '\n'
              << "Modelo n log2(n), al duplicar n: "
              << predictionName(expected)
              << " (razon estimada " << std::setprecision(2) << ratio
              << "x); "
              << (prediction == expected ? "coincide" : "no coincide")
              << ".\n";
}

int main(int argc, char* argv[]) {
    const std::string filename =
        argc > 1 ? argv[1] : "log608-3.json";

    BST<std::uint32_t> ipTree;
    ReadReport report;

    try {
        report = readLog(filename, ipTree);
    } catch (const std::exception& error) {
        std::cerr << "Error al leer la bitacora: " << error.what() << '\n'
                  << "Uso: ./evidence3 [ruta-al-json]\n";
        return 1;
    }

    std::cout << "Archivo: " << filename
              << "\nRegistros leidos: " << report.read
              << "\nRegistros validos: " << report.records.size()
              << "\nRegistros invalidos: " << report.invalid.size() << '\n';

    for (std::size_t i = 0; i < report.invalid.size(); ++i) {
        std::cout << "  Posicion " << report.invalid[i].position
                  << ": " << report.invalid[i].reason << '\n';
    }

    int option = -1;

    while (true) {
        std::cout << "\nANALISIS DE BITACORA SOC\n"
                  << "1. Ordenar de mayor a menor (MaxHeap)\n"
                  << "2. Ordenar de menor a mayor (MinHeap)\n"
                  << "5. Salir\n";

        if (!readInteger("Opcion: ", option)) break;

        if (option == 1) {
            runHeapSort(
                report.records,
                "output608-1.out",
                RegistroDescending()
            );
        } else if (option == 2) {
            runHeapSort(
                report.records,
                "output608-2.out",
                RegistroAscending()
            );
        } else if (option == 5) {
            break;
        } else {
            std::cout << "Opcion invalida. Elige 1, 2 o 5.\n";
        }
    }

    std::cout << "Programa terminado.\n";
    return 0;
}