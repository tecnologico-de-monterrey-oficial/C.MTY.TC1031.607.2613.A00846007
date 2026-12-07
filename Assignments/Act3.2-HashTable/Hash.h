// Ian Armando Borde Escobar A00846007

#pragma once
#include <iosfwd>
#include <string>

enum class Hash { Numerico, Base31, Fnv1a };

int indice(const std::string& id, int m, Hash hash);

struct Resultado {
    bool exito;
    int pasos;
};

struct Estadisticas {
    int n = 0, vacias = 0, colisiones = 0, mayor = 0, circular = 0, lapidas = 0, accesibles = 0;
    long long pasos = 0;
    void registrar(Resultado resultado);
    void imprimir(std::ostream& out, int m, bool sondeo) const;
};
