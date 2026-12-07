// Ian Armando Borde Escobar A00846007

#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>

using namespace std;

struct Escenario {
    array<string, 3> bajas;
    array<string, 6> consultas;
    array<string, 4> altas;
};

const Escenario original{
    {"A01287161", "A01287044", "A00844802"},
    {"A01724225", "A00846007", "A00844457", "A00845422", "A00843645", "A01287161"},
    {"A00846007", "A01700026", "A01287161", "A01700009"}
};

const Escenario prueba{
    {"A00918931", "A00665764", "A00359586"},
    {"A00271434", "A00654346", "A00284702", "A00271839", "A00682931", "A00918931"},
    {"A00654346", "A00848592", "A00918931", "A00701450"}
};

vector<string> leer(const string& ruta) {
    ifstream in(ruta);
    if (!in) throw runtime_error("No se pudo abrir " + ruta);

    vector<string> ids;
    string id;
    while (getline(in, id)) {
        if (!id.empty() && id.back() == '\r') id.pop_back();
        if (ids.empty() && id.compare(0, 3, "\xEF\xBB\xBF") == 0) id.erase(0, 3);
        if (id.size() != 9 || id.front() != 'A' ||
            !all_of(id.begin() + 1, id.end(), [](char c) { return c >= '0' && c <= '9'; }))
            throw runtime_error("Matricula invalida en la linea " + to_string(ids.size() + 1));
        if (find(ids.begin(), ids.end(), id) != ids.end())
            throw runtime_error("Matricula repetida en Students.csv: " + id);
        ids.push_back(id);
    }

    if (!in.eof() || ids.size() != 28) throw runtime_error("Se esperaban 28 matriculas");
    return ids;
}

template<class Tabla>
void ejecutar(Tabla tabla, const vector<string>& ids, const Escenario& e, ostream& out,
              bool sondeo) {
    const char* unidad = sondeo ? "sondeos" : "comparaciones";

    out << "\n1. Carga inicial (m=31)\n";
    for (const auto& id : ids) tabla.insertar(id);
    tabla.imprimir(out);

    out << "\n2. Bajas\n";
    for (const auto& id : e.bajas) {
        auto r = tabla.eliminar(id);
        out << id << ' ' << (r.exito ? "eliminada" : "no encontrada")
            << " | " << unidad << '=' << r.pasos << '\n';
    }
    tabla.imprimir(out);

    out << "\n3. Busquedas\n";
    for (const auto& id : e.consultas) {
        auto r = tabla.buscar(id);
        int pos = r.exito ? tabla.posicion(id) : -1;
        out << id << ' ' << (r.exito ? "encontrada" : "no encontrada")
            << " | casilla=" << pos << " | " << unidad << '=' << r.pasos << '\n';
    }

    out << "\n4. Altas\n";
    for (const auto& id : e.altas) {
        auto r = tabla.insertar(id);
        int pos = tabla.posicion(id);
        if constexpr (is_same_v<Tabla, TablaSondeoLineal>) pos = r.casilla;
        out << id << ' ' << (r.exito ? "insertada" : "rechazada")
            << " | casilla=" << pos << " | " << unidad << '=' << r.pasos << '\n';
    }

    out << "\n5. Estadisticas despues de altas\n";
    tabla.estadisticas().imprimir(out, tabla.capacidad(), sondeo);

    out << "\n6. Rehash (m=67)\n";
    tabla.rehash(67);
    tabla.imprimir(out);
}

string comparar(const vector<string>& ids) {
    ostringstream out;
    out << "| Funcion | m | Vacias (enc.) | Vacias (sondeo) | Lista mas larga | Bloque circular mas largo |\n"
        << "|---|---:|---:|---:|---:|---:|\n";

    const array<Hash, 3> funciones{Hash::Numerico, Hash::Base31, Hash::Fnv1a};
    const array<string, 3> nombres{"Numero mod m", "Polinomial base 31", "FNV-1a"};

    for (size_t i = 0; i < funciones.size(); ++i) {
        for (int m : {31, 67}) {
            TablaEncadenamiento c(m, funciones[i]);
            TablaSondeoLineal s(m, funciones[i], true);
            for (const auto& id : ids) {
                c.insertar(id);
                s.insertar(id);
            }

            auto a = c.estadisticas();
            auto b = s.estadisticas();
            out << "| " << nombres[i] << " | " << m << " | " << a.vacias << " | "
                << b.vacias << " | " << a.mayor << " | " << b.circular << " |\n";
        }
    }
    return out.str();
}

void guardar(const string& ruta, const string& texto) {
    ofstream out(ruta);
    out << texto;
    out.close();
    if (!out) throw runtime_error("No se pudo escribir " + ruta);
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 2) throw runtime_error("Uso: ./hash [Students.csv]");

        const auto ids = leer(argc == 2 ? argv[1] : "Students.csv");
        const bool sintetico = ids.front() == prueba.bajas.front() &&
            find(ids.begin(), ids.end(), prueba.consultas[2]) != ids.end();
        const auto& e = sintetico ? prueba : original;

        ostringstream enc, son;
        enc << "Encadenamiento\n";
        son << "Sondeo lineal con lapidas\n";

        ejecutar(TablaEncadenamiento(31, Hash::Numerico), ids, e, enc, false);
        ejecutar(TablaSondeoLineal(31, Hash::Numerico, true), ids, e, son, true);

        son << "\nSondeo lineal sin lapidas\n";
        ejecutar(TablaSondeoLineal(31, Hash::Numerico, false), ids, e, son, true);

        auto tabla = comparar(ids);
        guardar("encadenamiento.out", enc.str());
        guardar("sondeo.out", son.str());
        cout << enc.str() << '\n' << son.str() << "\nComparacion sin bajas\n" << tabla;
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}