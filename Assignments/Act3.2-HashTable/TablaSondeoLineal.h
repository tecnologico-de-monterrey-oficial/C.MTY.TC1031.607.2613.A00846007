// Ian Armando Borde Escobar A00846007

#pragma once
#include "Hash.h"
#include <vector>

enum Estado { VACIA, OCUPADA, BORRADA };

struct Casilla {
    Estado estado = VACIA;
    std::string id;
};

struct ResultadoSondeo {
    bool exito;
    int pasos;
    int casilla;
};

class TablaSondeoLineal {
    Hash hash;
    bool lapidas;
    bool huboBajasSinLapida = false;
    std::vector<Casilla> tabla;

    struct Exploracion {
        int hallada = -1, disponible = -1, pasos = 0;
    };

    Exploracion explorar(const std::string& id, bool revisarTrasVacia = false) const;
public:
    TablaSondeoLineal(int m, Hash funcion, bool conservarLapidas);
    int capacidad() const;
    ResultadoSondeo buscar(const std::string& id) const;
    ResultadoSondeo insertar(const std::string& id);
    ResultadoSondeo eliminar(const std::string& id);
    int posicion(const std::string& id) const;
    void rehash(int m);
    Estadisticas estadisticas() const;
    void imprimir(std::ostream& out) const;
};
