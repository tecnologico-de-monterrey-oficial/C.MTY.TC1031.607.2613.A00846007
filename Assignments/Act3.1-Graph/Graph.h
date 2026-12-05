// Ian Armando Borde Escobar A00846007

#pragma once
#include "GraphBase.h"

template<class T = std::string>
class Graph : public GraphBase<T, ListStorage> {
public:
    using GraphBase<T, ListStorage>::GraphBase;
};