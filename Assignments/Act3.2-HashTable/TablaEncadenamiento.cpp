// Ian Armando Borde Escobar A00846007

#include "TablaEncadenamiento.h"
#include <algorithm>
#include <ostream>

using namespace std;

TablaEncadenamiento::TablaEncadenamiento(int m, Hash funcion) : hash(funcion), listas(m) {}

int TablaEncadenamiento::capacidad() const { return static_cast<int>(listas.size()); }

Resultado TablaEncadenamiento::buscar(const string& id) const {
    int pasos = 0;
    for (const auto& actual : listas[indice(id, capacidad(), hash)]) {
        ++pasos;
        if (actual == id) return {true, pasos};
    }
    return {false, pasos};
}

Resultado TablaEncadenamiento::insertar(const string& id) {
    auto resultado = buscar(id);
    if (resultado.exito) return {false, resultado.pasos};
    listas[indice(id, capacidad(), hash)].push_back(id);
    return {true, resultado.pasos};
}

Resultado TablaEncadenamiento::eliminar(const string& id) {
    auto& lista = listas[indice(id, capacidad(), hash)];
    int pasos = 0;
    for (auto it = lista.begin(); it != lista.end(); ++it) {
        ++pasos;
        if (*it == id) {
            lista.erase(it);
            return {true, pasos};
        }
    }
    return {false, pasos};
}

void TablaEncadenamiento::rehash(int m) {
    TablaEncadenamiento nueva(m, hash);
    for (const auto& lista : listas)
        for (const auto& id : lista) nueva.insertar(id);
    listas.swap(nueva.listas);
}

Estadisticas TablaEncadenamiento::estadisticas() const {
    Estadisticas datos;
    for (const auto& lista : listas) {
        const int cantidad = static_cast<int>(lista.size());
        datos.n += cantidad;
        datos.vacias += cantidad == 0;
        datos.colisiones += max(0, cantidad - 1);
        datos.mayor = max(datos.mayor, cantidad);
        for (const auto& id : lista) datos.registrar(buscar(id));
    }
    return datos;
}

int TablaEncadenamiento::posicion(const string& id) const {
    return buscar(id).exito ? indice(id, capacidad(), hash) : -1;
}

void TablaEncadenamiento::imprimir(ostream& out) const {
    for (int i = 0; i < capacidad(); ++i) {
        out << '[' << i << "] ";
        if (listas[i].empty()) out << '-';
        bool primera = true;
        for (const auto& id : listas[i]) {
            if (!primera) out << " -> ";
            out << id;
            primera = false;
        }
        out << '\n';
    }
    estadisticas().imprimir(out, capacidad(), false);
}