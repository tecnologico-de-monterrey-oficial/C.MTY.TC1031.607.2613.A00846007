// Ian Armando Borde Escobar A00846007

#include "TablaSondeoLineal.h"
#include <algorithm>
#include <ostream>
#include <stdexcept>

using namespace std;

TablaSondeoLineal::Exploracion TablaSondeoLineal::explorar(const string& id, bool revisarTrasVacia) const {
    Exploracion resultado;
    int origen = indice(id, capacidad(), hash);
    for (int k = 0; k < capacidad(); ++k) {
        int i = (origen + k) % capacidad();
        const auto& casilla = tabla[i];
        ++resultado.pasos;
        if (casilla.estado == OCUPADA && casilla.id == id) {
            resultado.hallada = i;
            break;
        }
        if (casilla.estado != OCUPADA && resultado.disponible == -1)
            resultado.disponible = i;
        if (casilla.estado == VACIA && !revisarTrasVacia) break;
    }
    return resultado;
}

TablaSondeoLineal::TablaSondeoLineal(int m, Hash funcion, bool conservarLapidas)
    : hash(funcion), lapidas(conservarLapidas), tabla(m) {}

int TablaSondeoLineal::capacidad() const { return static_cast<int>(tabla.size()); }

ResultadoSondeo TablaSondeoLineal::buscar(const string& id) const {
    auto resultado = explorar(id);
    return {resultado.hallada != -1, resultado.pasos, resultado.hallada};
}

ResultadoSondeo TablaSondeoLineal::insertar(const string& id) {
    auto resultado = explorar(id, huboBajasSinLapida);
    if (resultado.hallada != -1 || resultado.disponible == -1)
        return {false, resultado.pasos, resultado.hallada};
    tabla[resultado.disponible] = {OCUPADA, id};
    return {true, resultado.pasos, resultado.disponible};
}

ResultadoSondeo TablaSondeoLineal::eliminar(const string& id) {
    auto resultado = explorar(id);
    if (resultado.hallada == -1) return {false, resultado.pasos, resultado.hallada};
    tabla[resultado.hallada] = {lapidas ? BORRADA : VACIA, {}};
    huboBajasSinLapida = !lapidas;
    return {true, resultado.pasos, resultado.hallada};
}

int TablaSondeoLineal::posicion(const string& id) const { return explorar(id).hallada; }

void TablaSondeoLineal::rehash(int m) {
    TablaSondeoLineal nueva(m, hash, lapidas);
    for (const auto& casilla : tabla) {
        if (casilla.estado == OCUPADA && !nueva.insertar(casilla.id).exito)
            throw runtime_error("No se pudo reinsertar " + casilla.id);
    }
    tabla.swap(nueva.tabla);
    huboBajasSinLapida = false;
}

Estadisticas TablaSondeoLineal::estadisticas() const {
    Estadisticas datos;
    int racha = 0;
    int prefijo = 0;
    for (int i = 0; i < capacidad(); ++i) {
        const auto& casilla = tabla[i];
        if (casilla.estado == VACIA) {
            ++datos.vacias;
            racha = 0;
        } else {
            datos.mayor = max(datos.mayor, ++racha);
            if (datos.vacias == 0) ++prefijo;
        }
        if (casilla.estado == BORRADA) ++datos.lapidas;
        if (casilla.estado == OCUPADA) {
            ++datos.n;
            datos.colisiones += indice(casilla.id, capacidad(), hash) != i;
            const auto r = buscar(casilla.id);
            datos.registrar({r.exito, r.pasos});
        }
    }
    datos.circular = datos.vacias == 0 ? capacidad() : max(datos.mayor, prefijo + racha);
    return datos;
}

void TablaSondeoLineal::imprimir(ostream& out) const {
    for (int i = 0; i < capacidad(); ++i) {
        const auto& c = tabla[i];
        out << '[' << i << "] ";
        if (c.estado == OCUPADA) out << c.id << " (h=" << indice(c.id, capacidad(), hash) << ')';
        else out << (c.estado == VACIA ? "VACIA" : "BORRADA");
        out << '\n';
    }
    estadisticas().imprimir(out, capacidad(), true);
}