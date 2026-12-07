// Ian Armando Borde Escobar A00846007

#pragma once
#include <list>
#include <ostream>
#include <string>
#include <vector>

class TablaHash {
    struct Entrada {
        std::string clave;
        int indice;
    };

    std::vector<std::list<Entrada>> tabla{11};
    int n = 0;
    int rehashes = 0;
    bool primerCaracter;

    std::size_t hash(const std::string& clave, std::size_t m) const {
        if (primerCaracter) {
            return clave.empty() ? 0 : static_cast<unsigned char>(clave.front()) % m;
        }

        std::size_t h = 0;
        for (unsigned char c : clave) {
            h = (31 * h + c) % m;
        }
        return h;
    }

    static bool primo(std::size_t n) {
        for (std::size_t d = 2; d <= n / d; ++d) {
            if (n % d == 0) return false;
        }
        return n > 1;
    }

    void rehash() {
        auto m = 2 * tabla.size();
        while (!primo(m)) ++m;

        std::vector<std::list<Entrada>> nueva(m);
        for (const auto& lista : tabla) {
            for (const auto& entrada : lista) {
                nueva[hash(entrada.clave, m)].push_back(entrada);
            }
        }
        tabla.swap(nueva);
        ++rehashes;
    }

public:
    explicit TablaHash(bool simple = false) : primerCaracter(simple) {}

    int search(const std::string& clave, int& comparaciones) const {
        comparaciones = 0;
        for (const auto& entrada : tabla[hash(clave, tabla.size())]) {
            ++comparaciones;
            if (entrada.clave == clave) return entrada.indice;
        }
        return -1;
    }

    void insert(const std::string& clave, int indice) {
        int comparaciones;
        if (search(clave, comparaciones) >= 0) return;

        tabla[hash(clave, tabla.size())].push_back({clave, indice});
        ++n;
        if (static_cast<double>(n) / tabla.size() > 0.75) rehash();
    }

    void estadisticas(std::ostream& out) const {
        std::size_t vacias = 0, maxima = 0;
        for (const auto& lista : tabla) {
            if (lista.empty()) ++vacias;
            if (lista.size() > maxima) maxima = lista.size();
        }

        out << "m=" << tabla.size() << ", n=" << n
            << ", alfa=" << static_cast<double>(n) / tabla.size()
            << ", vacias=" << vacias << ", lista mayor=" << maxima
            << ", rehashes=" << rehashes << '\n';
    }
};