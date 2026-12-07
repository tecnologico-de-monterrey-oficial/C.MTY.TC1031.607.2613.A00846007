// Ian Armando Borde Escobar A00846007

#pragma once
#include "Grafo.h"
#include "TablaHash.h"
#include <string>

struct Ciudad {
    std::string nombre, clave;
};

struct Ruta {
    int origen;
    Arista arista;
};

std::string recortar(const std::string& texto);
std::string normalizar(const std::string& nombre);
std::string duracion(long long minutos);

class Red {
    int agregarCiudad(const std::string& nombre);

public:
    TablaHash tabla{};
    Grafo grafo;
    std::vector<Ciudad> ciudades;
    std::vector<Ruta> rutas;

    bool cargar(const std::string& archivo, std::ostream& out);
    int buscar(const std::string& nombre) const;
    bool antes(int a, int b) const;
    std::vector<int> alfabetico(long long& comparaciones, bool original = false) const;
};

template<class T, class Comparador>
void mergeSort(std::vector<T>& datos, Comparador antes, long long& comparaciones,
               std::size_t inicio, std::size_t fin) {
    if (fin - inicio < 2) return;

    auto medio = inicio + (fin - inicio) / 2;
    mergeSort(datos, antes, comparaciones, inicio, medio);
    mergeSort(datos, antes, comparaciones, medio, fin);

    std::vector<T> mezcla;
    mezcla.reserve(fin - inicio);
    auto i = inicio, j = medio;

    while (i < medio && j < fin) {
        ++comparaciones;
        if (antes(datos[j], datos[i])) mezcla.push_back(datos[j++]);
        else mezcla.push_back(datos[i++]);
    }

    while (i < medio) mezcla.push_back(datos[i++]);
    while (j < fin) mezcla.push_back(datos[j++]);
    for (std::size_t k = 0; k < mezcla.size(); ++k) {
        datos[inicio + k] = mezcla[k];
    }
}