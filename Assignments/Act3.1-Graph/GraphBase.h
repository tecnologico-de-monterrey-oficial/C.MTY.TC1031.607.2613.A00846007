// Ian Armando Borde Escobar A00846007

#pragma once
#include "GraphStorage.h"
#include "Edge.h"
#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <utility>


template<class T, class Storage>
class GraphBase {
protected:
    std::vector<T> vertices;
    Storage arcs;
private:
    bool directed;

    Index indexOf(const T& value) const {
        auto pos = std::find(vertices.begin(), vertices.end(), value);
        if (pos == vertices.end()) throw std::invalid_argument("Vertice inexistente");
        return static_cast<Index>(pos - vertices.begin());
    }

public:
    GraphBase(const std::vector<T>& initial = {},
              const std::vector<Edge<T>>& edges = {}, bool isDirected = true)
        : directed(isDirected) {
        for (const auto& vertex : initial) addVertex(vertex);
        for (const auto& edge : edges) addEdge(edge);
    }

    void addVertex(const T& value) {
        if (std::find(vertices.begin(), vertices.end(), value) != vertices.end())
            throw std::invalid_argument("Vertice duplicado");
        vertices.push_back(value);
        arcs.grow();
    }

    void addEdge(const Edge<T>& edge) {
        if (edge.weight < 0) throw std::invalid_argument("Peso negativo");
        Index a = indexOf(edge.source), b = indexOf(edge.target);
        arcs.set(a, b, edge.weight);
        if (!directed) arcs.set(b, a, edge.weight);
    }

    void addEdge(const T& source, const T& target, int weight) {
        addEdge(Edge<T>{source, target, weight});
    }

    void removeVertex(const T& value) {
        Index index = indexOf(value);
        arcs.remove(index);
        vertices.erase(vertices.begin() + index);
    }

    void removeEdge(const Edge<T>& edge) {
        Index a = indexOf(edge.source), b = indexOf(edge.target);
        if (!arcs.erase(a, b)) throw std::invalid_argument("Arco inexistente");
        if (!directed) arcs.erase(b, a);
    }

    void print() const {
        if (vertices.empty()) std::cout << "Grafo vacio\n";
        for (Index a = 0; a < vertices.size(); ++a) {
            std::cout << vertices[a] << ": ";
            bool first = true;
            arcs.visit(a, [&](Index b, int weight) {
                if (!first) std::cout << ", ";
                std::cout << vertices[b] << '-' << weight;
                first = false;
            });
            std::cout << '\n';
        }
    }

    void BFS(const T& start) const {
        Index source = indexOf(start);
        std::queue<Index> pending;
        std::vector<bool> seen(vertices.size());
        pending.push(source);
        seen[source] = true;
        std::cout << "BFS";
        while (!pending.empty()) {
            Index a = pending.front();
            pending.pop();
            std::cout << ' ' << vertices[a];
            arcs.visit(a, [&](Index b, int) {
                if (!seen[b]) {
                    seen[b] = true;
                    pending.push(b);
                }
            });
        }
        std::cout << '\n';
    }

    void DFS(const T& start) const {
        std::vector<Index> pending{indexOf(start)};
        std::vector<bool> seen(vertices.size());
        std::cout << "DFS";
        while (!pending.empty()) {
            Index a = pending.back();
            pending.pop_back();
            if (seen[a]) continue;
            seen[a] = true;
            std::cout << ' ' << vertices[a];
            auto first = pending.size();
            arcs.visit(a, [&](Index b, int) { if (!seen[b]) pending.push_back(b); });
            std::reverse(pending.begin() + first, pending.end());
        }
        std::cout << '\n';
    }

    void Dijkstra(const T& start) const {
        Index source = indexOf(start);
        std::vector<std::optional<long long>> distance(vertices.size());
        std::vector<Index> parent(vertices.size(), source);
        using Entry = std::pair<long long, Index>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
        distance[source] = 0;
        pending.emplace(0, source);
        while (!pending.empty()) {
            auto [cost, a] = pending.top();
            pending.pop();
            if (cost != distance[a]) continue;
            arcs.visit(a, [&](Index b, int weight) {
                long long candidate = cost + weight;
                if (!distance[b] || candidate < *distance[b]) {
                    distance[b] = candidate;
                    parent[b] = a;
                    pending.emplace(candidate, b);
                }
            });
        }
        for (Index b = 0; b < vertices.size(); ++b) {
            std::cout << vertices[b] << ": ";
            if (!distance[b]) {
                std::cout << "inalcanzable\n";
                continue;
            }
            std::vector<Index> path;
            for (Index i = b; i != source; i = parent[i]) path.push_back(i);
            std::cout << *distance[b] << " | " << start;
            for (auto i = path.rbegin(); i != path.rend(); ++i)
                std::cout << " -> " << vertices[*i];
            std::cout << '\n';
        }
    }
};