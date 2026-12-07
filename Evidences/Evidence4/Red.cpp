// Ian Armando Borde Escobar A00846007

#include "Red.h"
#include <charconv>
#include <fstream>
#include <limits>

std::string recortar(const std::string& texto) {
    auto inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return {};
    return texto.substr(inicio, texto.find_last_not_of(" \t\r\n") - inicio + 1);
}

std::string normalizar(const std::string& nombre) {
    static const std::string grupos[] = {
        "ÀÁÂÃÄÅàáâãäå", "Çç", "ÈÉÊËèéêë", "ÌÍÎÏìíîï",
        "Ññ", "ÒÓÔÕÖØòóôõöø", "ÙÚÛÜùúûü", "Ýýÿ"
    };
    const std::string letras = "aceinouy";
    std::string clave;

    for (std::size_t i = 0; i < nombre.size();) {
        unsigned char c = nombre[i];

        if (c < 128) {
            clave += c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c;
            ++i;
            continue;
        }

        if (c == 0xCC && i + 1 < nombre.size()) {
            unsigned char marca = nombre[i + 1];
            if (marca >= 0x80 && marca <= 0xBF) {
                i += 2;
                continue;
            }
        }

        if (c == 0xC3 && i + 1 < nombre.size()) {
            auto par = nombre.substr(i, 2);
            bool encontrado = false;
            for (std::size_t j = 0; j < letras.size(); ++j) {
                if (grupos[j].find(par) == std::string::npos) continue;
                clave += letras[j];
                encontrado = true;
                break;
            }
            if (encontrado) {
                i += 2;
                continue;
            }
        }

        clave += nombre[i++];
    }

    return recortar(clave);
}

std::string duracion(long long minutos) {
    return std::to_string(minutos / 60) + ":" + (minutos % 60 < 10 ? "0" : "")
        + std::to_string(minutos % 60);
}

namespace {
std::vector<std::string> separar(const std::string& linea) {
    std::vector<std::string> campos;
    std::size_t inicio = 0;
    for (auto fin = linea.find(','); fin != std::string::npos; fin = linea.find(',', inicio)) {
        campos.push_back(recortar(linea.substr(inicio, fin - inicio)));
        inicio = fin + 1;
    }
    campos.push_back(recortar(linea.substr(inicio)));
    return campos;
}

bool entero(const std::string& texto, int& numero) {
    if (texto.empty() || texto.front() < '0' || texto.front() > '9') return false;
    auto fin = texto.data() + texto.size();
    auto r = std::from_chars(texto.data(), fin, numero);
    return r.ec == std::errc() && r.ptr == fin;
}

bool tiempo(const std::string& texto, int& minutos) {
    auto separador = texto.find(':');
    if (separador == std::string::npos || texto.size() - separador != 3) return false;

    int h, m;
    if (!entero(texto.substr(0, separador), h) ||
        !entero(texto.substr(separador + 1), m) || m > 59 ||
        h > (std::numeric_limits<int>::max() - m) / 60) return false;

    minutos = 60 * h + m;
    return true;
}

bool leerPeso(const std::string& t, const std::string& d, Peso& peso) {
    if (t.empty() && d.empty()) return true;
    return tiempo(t, peso.minutos) && entero(d, peso.km) && peso.km > 0;
}
}

int Red::buscar(const std::string& nombre) const {
    int comparaciones;
    return tabla.search(normalizar(nombre), comparaciones);
}

int Red::agregarCiudad(const std::string& nombre) {
    int indice = buscar(nombre);
    if (indice >= 0) return indice;

    indice = static_cast<int>(ciudades.size());
    ciudades.push_back({nombre, normalizar(nombre)});
    tabla.insert(ciudades.back().clave, indice);
    grafo.ady.emplace_back();
    return indice;
}

bool Red::antes(int a, int b) const {
    if (ciudades[a].clave != ciudades[b].clave) return ciudades[a].clave < ciudades[b].clave;
    return ciudades[a].nombre < ciudades[b].nombre;
}

std::vector<int> Red::alfabetico(long long& comparaciones, bool original) const {
    std::vector<int> orden;
    for (std::size_t i = 0; i < ciudades.size(); ++i) {
        orden.push_back(static_cast<int>(i));
    }

    comparaciones = 0;
    mergeSort(orden, [&](int a, int b) {
        return original ? ciudades[a].nombre < ciudades[b].nombre : antes(a, b);
    }, comparaciones, 0, orden.size());

    return orden;
}

bool Red::cargar(const std::string& archivo, std::ostream& out) {
    std::ifstream entrada(archivo);
    std::string linea;
    if (!std::getline(entrada, linea)) {
        out << "No se pudo leer el encabezado de " << archivo << '\n';
        return false;
    }

    *this = Red{};
    int numero = 1;
    while (std::getline(entrada, linea)) {
        ++numero;
        auto campos = separar(linea);
        std::string motivo;
        Arista arista{};
        int a = -1, b = -1;

        if (campos.size() != 6) motivo = "se esperaban seis campos";
        else {
            auto origen = normalizar(campos[0]), destino = normalizar(campos[1]);
            if (origen.empty() || destino.empty()) motivo = "ciudad vacia";
            else if (origen == destino) motivo = "origen y destino iguales";
            else if (!leerPeso(campos[2], campos[3], arista.pesos[Tren]))
                motivo = "tiempo o distancia de tren invalido";
            else if (!leerPeso(campos[4], campos[5], arista.pesos[Carro]))
                motivo = "tiempo o distancia de carro invalido";
            else if (arista.pesos[Tren].km < 0 && arista.pesos[Carro].km < 0)
                motivo = "sin datos de tren y carro";
            else {
                a = buscar(campos[0]);
                b = buscar(campos[1]);
                if (a >= 0 && b >= 0) {
                    for (const auto& existente : grafo.ady[a]) {
                        if (existente.destino != b) continue;
                        motivo = "conexion dirigida repetida";
                        break;
                    }
                }
            }
        }

        if (!motivo.empty()) {
            out << "Linea " << numero << ": " << motivo << " [" << linea << "]\n";
            continue;
        }

        if (a < 0) a = agregarCiudad(campos[0]);
        if (b < 0) b = agregarCiudad(campos[1]);
        arista.destino = b;
        rutas.push_back({a, arista});
        grafo.ady[a].push_back(arista);
    }

    if (entrada.bad()) {
        out << "Error de lectura en " << archivo << '\n';
        return false;
    }

    for (auto& vecinos : grafo.ady) {
        long long comparaciones = 0;
        mergeSort(vecinos, [&](const Arista& a, const Arista& b) {
            return antes(a.destino, b.destino);
        }, comparaciones, 0, vecinos.size());
    }

    out << "Leidos: " << numero - 1 << ", validos: " << rutas.size()
        << ", descartados: " << numero - 1 - rutas.size()
        << ", ciudades: " << ciudades.size() << '\n';
    tabla.estadisticas(out);
    return true;
}