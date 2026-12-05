// Ian Armando Borde Escobar A00846007

#pragma once
#include <string>

template<class T = std::string>
struct Edge {
    T source{};
    T target{};
    int weight = 0;

    Edge() = default;
    Edge(const T& origin, const T& destination, int cost = 1)
        : source(origin), target(destination), weight(cost) {}
};