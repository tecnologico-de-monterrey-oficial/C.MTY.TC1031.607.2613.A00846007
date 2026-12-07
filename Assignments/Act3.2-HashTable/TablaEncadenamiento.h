// Ian Armando Borde Escobar A00846007

#pragma once
#include "Hash.h"
#include <list>
#include <vector>

class TablaEncadenamiento {
    Hash hash;
    std::vector<std::list<std::string>> listas;
public:
    TablaEncadenamiento(int m, Hash funcion);
    int capacidad() const;
    Resultado buscar(const std::string& id) const;
    Resultado insertar(const std::string& id);
    Resultado eliminar(const std::string& id);
    int posicion(const std::string& id) const;
    void rehash(int m);
    Estadisticas estadisticas() const;
    void imprimir(std::ostream& out) const;
};