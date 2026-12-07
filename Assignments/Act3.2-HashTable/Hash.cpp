// Ian Armando Borde Escobar A00846007

#include "Hash.h"
#include <cstdint>
#include <iomanip>
#include <ostream>

using namespace std;

int indice(const string& id, int m, Hash hash) {
    if (hash == Hash::Fnv1a) {
        uint32_t valor = 2166136261u;
        for (unsigned char c : id) valor = (valor ^ c) * 16777619u;
        return valor % m;
    }
    int valor = 0;
    if (hash == Hash::Base31) {
        for (unsigned char c : id) valor = (valor * 31 + c) % m;
    } else {
        for (size_t i = 1; i < id.size(); ++i)
            valor = (valor * 10 + id[i] - '0') % m;
    }
    return valor;
}

void Estadisticas::registrar(Resultado resultado) {
    if (resultado.exito) {
        ++accesibles;
        pasos += resultado.pasos;
    }
}

void Estadisticas::imprimir(ostream& out, int m, bool sondeo) const {
    out << "m=" << m << " n=" << n << " carga=" << fixed << setprecision(3)
        << double(n) / m << " vacias=" << vacias
        << " colisiones=" << colisiones;
    if (sondeo)
        out << " bloque_lineal=" << mayor << " bloque_circular=" << circular
            << " lapidas=" << lapidas;
    else
        out << " lista_mayor=" << mayor;
    out << " alcanzables=" << accesibles << " promedio_exitoso=";
    if (accesibles == 0) out << "NA\n";
    else out << double(pasos) / accesibles << '\n';
}