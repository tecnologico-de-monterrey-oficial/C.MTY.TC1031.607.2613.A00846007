// Ian Armando Borde Escobar A00846007

#pragma once
#include <functional>
#include <queue>
#include <utility>
#include <vector>

template<class T, class Prioridad = std::less<T>>
class Heap {
    std::vector<T> datos;
    Prioridad precede;

public:
    bool empty() const { return datos.empty(); }

    void push(const T& dato) {
        datos.push_back(dato);
        for (auto i = datos.size() - 1; i > 0;) {
            auto padre = (i - 1) / 2;
            if (!precede(datos[i], datos[padre])) break;
            std::swap(datos[i], datos[padre]);
            i = padre;
        }
    }

    T pop() {
        T primero = datos.front();
        datos.front() = datos.back();
        datos.pop_back();

        for (std::size_t i = 0; i < datos.size() / 2;) {
            auto hijo = 2 * i + 1;
            if (hijo + 1 < datos.size() && precede(datos[hijo + 1], datos[hijo]))
                ++hijo;
            if (!precede(datos[hijo], datos[i])) break;
            std::swap(datos[hijo], datos[i]);
            i = hijo;
        }
        return primero;
    }
};

enum Medio { Tren, Carro };
enum Metrica { Kilometros, Minutos };

struct Peso {
    int minutos = -1;
    int km = -1;
};

struct Arista {
    int destino;
    Peso pesos[2];
};

struct Recorrido {
    std::vector<int> orden, nivel;
};

struct Resultado {
    std::vector<int> camino;
    long long km = 0, minutos = 0;
    std::size_t push = 0, pop = 0, descartados = 0, relajaciones = 0;
};

class Grafo {
    void dfsDesde(int u, std::vector<bool>& visto, std::vector<int>& orden) const {
        visto[u] = true;
        orden.push_back(u);
        for (const auto& arista : ady[u]) {
            if (!visto[arista.destino]) dfsDesde(arista.destino, visto, orden);
        }
    }

public:
    std::vector<std::vector<Arista>> ady;

    Recorrido bfs(int origen) const {
        Recorrido r;
        r.nivel.assign(ady.size(), -1);
        std::queue<int> pendientes;
        pendientes.push(origen);
        r.nivel[origen] = 0;

        while (!pendientes.empty()) {
            int u = pendientes.front();
            pendientes.pop();
            r.orden.push_back(u);
            for (const auto& arista : ady[u]) {
                int v = arista.destino;
                if (r.nivel[v] != -1) continue;
                r.nivel[v] = r.nivel[u] + 1;
                pendientes.push(v);
            }
        }
        return r;
    }

    std::vector<int> dfs(int origen) const {
        std::vector<bool> visto(ady.size());
        std::vector<int> orden;
        dfsDesde(origen, visto, orden);
        return orden;
    }

    Resultado dijkstra(int origen, int destino, Medio medio, Metrica metrica) const {
        Resultado r;
        using Entrada = std::pair<long long, int>;
        Heap<Entrada> pendientes;
        std::vector<long long> costo(ady.size(), -1);
        std::vector<int> padre(ady.size(), -1);
        std::vector<Peso> tramo(ady.size());

        costo[origen] = 0;
        pendientes.push({0, origen});
        ++r.push;

        while (!pendientes.empty()) {
            auto [actual, u] = pendientes.pop();
            ++r.pop;
            if (actual != costo[u]) {
                ++r.descartados;
                continue;
            }

            for (const auto& arista : ady[u]) {
                int v = arista.destino;
                Peso peso = arista.pesos[medio];
                if (peso.km < 0) continue;

                long long candidato = actual + (metrica == Kilometros ? peso.km : peso.minutos);
                if (costo[v] >= 0 && candidato >= costo[v]) continue;

                costo[v] = candidato;
                padre[v] = u;
                tramo[v] = peso;
                pendientes.push({candidato, v});
                ++r.push;
                ++r.relajaciones;
            }
        }

        if (costo[destino] < 0) return r;

        std::vector<int> inverso;
        for (int v = destino; v != origen; v = padre[v]) {
            inverso.push_back(v);
            r.km += tramo[v].km;
            r.minutos += tramo[v].minutos;
        }
        inverso.push_back(origen);
        r.camino.assign(inverso.rbegin(), inverso.rend());
        return r;
    }
};