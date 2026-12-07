// Ian Armando Borde Escobar A00846007

#include "Grafo.h"
#include "TablaHash.h"
#include <cassert>
#include <iostream>
#include <sstream>

int main() {
    TablaHash tabla;
    for (int i = 0; i < 9; ++i) {
        tabla.insert("ciudad" + std::to_string(i), i);
    }
    tabla.insert("ciudad8", 100);

    int comparaciones;
    assert(tabla.search("ciudad8", comparaciones) == 8 && comparaciones >= 1);
    assert(tabla.search("fantasma", comparaciones) == -1);

    std::ostringstream stats;
    tabla.estadisticas(stats);
    assert(stats.str().find("m=23, n=9") == 0);
    assert(stats.str().find("rehashes=1") != std::string::npos);

    Heap<int> heap;
    for (int dato : {9, 1, 4, 1, 2}) heap.push(dato);
    for (int esperado : {1, 1, 2, 4, 9}) assert(heap.pop() == esperado);
    assert(heap.empty());

    Grafo g;
    g.ady.resize(4);
    g.ady[0] = {{1, {{5, 4}, {7, 3}}}, {2, {{22, 5}, {-1, -1}}}};
    g.ady[1] = {{2, {{5, 4}, {8, 3}}}};

    assert(g.bfs(0).orden == std::vector<int>({0, 1, 2}));
    assert(g.bfs(0).nivel == std::vector<int>({0, 1, 1, -1}));
    assert(g.dfs(0) == std::vector<int>({0, 1, 2}));

    auto corta = g.dijkstra(0, 2, Tren, Kilometros);
    auto rapida = g.dijkstra(0, 2, Tren, Minutos);
    assert(corta.camino == std::vector<int>({0, 2}));
    assert(corta.km == 5 && corta.minutos == 22);
    assert(rapida.camino == std::vector<int>({0, 1, 2}));
    assert(rapida.km == 8 && rapida.minutos == 10);
    assert(rapida.push == 4 && rapida.pop == 4);
    assert(rapida.descartados == 1 && rapida.relajaciones == 3);
    assert(g.dijkstra(0, 2, Carro, Minutos).km == 6);
    assert(g.dijkstra(2, 0, Tren, Minutos).camino.empty());
    assert(g.dijkstra(0, 3, Carro, Minutos).camino.empty());

    std::cout << "Pruebas correctas\n";
}