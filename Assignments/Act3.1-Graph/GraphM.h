// Ian Armando Borde Escobar A00846007

#pragma once
#include "GraphBase.h"

template<class T = std::string>
class GraphM : public GraphBase<T, MatrixStorage> {
public:
    using GraphBase<T, MatrixStorage>::GraphBase;

    void print() const {
        const auto& vertices = this->vertices;
        if (vertices.empty()) {
            std::cout << "Grafo vacio\n";
            return;
        }
        for (const auto& vertex : vertices) std::cout << '\t' << vertex;
        std::cout << '\n';
        for (Index a = 0; a < vertices.size(); ++a) {
            std::vector<std::optional<int>> row(vertices.size());
            this->arcs.visit(a, [&](Index b, int weight) { row[b] = weight; });
            std::cout << vertices[a];
            for (const auto& weight : row) {
                std::cout << '\t';
                if (weight) std::cout << *weight;
                else std::cout << '.';
            }
            std::cout << '\n';
        }
    }
};