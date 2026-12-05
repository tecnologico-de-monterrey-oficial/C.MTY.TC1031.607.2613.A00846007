// Ian Armando Borde Escobar A00846007

#pragma once
#include <cstddef>
#include <map>
#include <vector>
#include <optional>

using Index = std::size_t;

class ListStorage {
    std::vector<std::map<Index, int>> rows;

public:
    void grow() { rows.emplace_back(); }
    void set(Index a, Index b, int weight) { rows[a][b] = weight; }
    bool erase(Index a, Index b) { return rows[a].erase(b) != 0; }

    void remove(Index index) {
        rows.erase(rows.begin() + index);
        for (auto& row : rows) {
            std::map<Index, int> updated;
            for (auto [target, weight] : row) {
                if (target != index)
                    updated.emplace(target > index ? target - 1 : target, weight);
            }
            row.swap(updated);
        }
    }

    template<class Visitor>
    void visit(Index a, Visitor visitor) const {
        for (auto [target, weight] : rows[a]) visitor(target, weight);
    }
};

class MatrixStorage {
    std::vector<std::vector<std::optional<int>>> rows;

public:
    void grow() {
        for (auto& row : rows) row.emplace_back();
        rows.emplace_back(rows.size() + 1);
    }

    void set(Index a, Index b, int weight) { rows[a][b] = weight; }

    bool erase(Index a, Index b) {
        bool existed = rows[a][b].has_value();
        rows[a][b].reset();
        return existed;
    }

    void remove(Index index) {
        rows.erase(rows.begin() + index);
        for (auto& row : rows) row.erase(row.begin() + index);
    }

    template<class Visitor>
    void visit(Index a, Visitor visitor) const {
        for (Index b = 0; b < rows.size(); ++b)
            if (rows[a][b]) visitor(b, *rows[a][b]);
    }
};