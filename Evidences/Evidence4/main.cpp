// Ian Armando Borde Escobar A00846007

#include "Red.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
std::string pedir(const std::string& mensaje) {
    while (true) {
        std::cout << mensaje << std::flush;
        std::string linea;
        if (!std::getline(std::cin, linea)) throw std::ios_base::failure("Fin de entrada");
        linea = recortar(linea);
        if (!linea.empty()) return linea;
        std::cout << "Escribe una respuesta.\n";
    }
}

int pedirCiudad(const Red& red, const std::string& campo) {
    while (true) {
        auto nombre = pedir(campo + ": ");
        int indice = red.buscar(nombre);
        if (indice >= 0) return indice;
        std::cout << campo << ": la ciudad \"" << nombre << "\" no existe.\n";
    }
}

void guardar(const std::string& archivo, const std::string& contenido) {
    std::ofstream salida(archivo);
    salida << contenido;
    salida.close();
    if (!salida) std::cerr << "No se pudo escribir " << archivo << '\n';
}

void listarCiudades(const Red& red) {
    auto prediccion = pedir("Predice las posiciones de Málaga y Östersund y qué cambia con string original: ");
    long long comparaciones, sinNormalizar;
    auto orden = red.alfabetico(comparaciones);
    auto original = red.alfabetico(sinNormalizar, true);

    std::string contenido;
    for (int i : orden) contenido += red.ciudades[i].nombre + "\n";
    guardar("output602-1.out", contenido);

    std::cout << contenido << "Merge Sort | ciudades: " << orden.size()
              << " | comparaciones: " << comparaciones << '\n';
    std::cout << "Prediccion: " << prediccion << '\n';

    for (const std::string nombre : {"Málaga", "Östersund"}) {
        int id = red.buscar(nombre);
        for (std::size_t i = 0; id >= 0 && i < orden.size(); ++i) {
            if (orden[i] == id) std::cout << nombre << " normalizado: " << i + 1 << '\n';
            if (original[i] == id) std::cout << nombre << " original: " << i + 1 << '\n';
        }
        if (id < 0) std::cout << nombre << " no aparece en el grafo.\n";
    }
}

std::string describir(Peso peso) {
    if (peso.km < 0) return "-";
    return duracion(peso.minutos) + " " + std::to_string(peso.km) + " km";
}

void listarAdyacencias(const Red& red) {
    long long comparaciones;
    std::string contenido;

    for (int u : red.alfabetico(comparaciones)) {
        contenido += red.ciudades[u].nombre + " -> ";
        bool primero = true;

        for (const auto& a : red.grafo.ady[u]) {
            if (!primero) contenido += ", ";
            contenido += red.ciudades[a.destino].nombre + " (tren " + describir(a.pesos[Tren])
                      + " | carro " + describir(a.pesos[Carro]) + ")";
            primero = false;
        }
        if (primero) contenido += "-";
        contenido += '\n';
    }

    guardar("output602-2.out", contenido);
    std::cout << contenido;
    red.tabla.estadisticas(std::cout);
}

void mostrarRecorrido(const Red& red, const std::vector<int>& orden,
                      const std::vector<int>* nivel, const std::string& archivo) {
    std::vector<bool> visto(red.ciudades.size());
    std::string contenido, faltantes;

    for (std::size_t i = 0; i < orden.size(); ++i) {
        int u = orden[i];
        visto[u] = true;
        const auto& nombre = red.ciudades[u].nombre;
        contenido += nombre + "\n";

        if (nivel) std::cout << "Nivel " << (*nivel)[u] << " | " << nombre << '\n';
        else std::cout << i + 1 << " | " << nombre << '\n';
    }

    long long comparaciones;
    for (int u : red.alfabetico(comparaciones)) {
        if (visto[u]) continue;
        if (!faltantes.empty()) faltantes += ", ";
        faltantes += red.ciudades[u].nombre;
    }

    std::string ultima = "No alcanzables: " + (faltantes.empty() ? "-" : faltantes) + "\n";
    std::cout << ultima;
    guardar(archivo, contenido + ultima);
}

void recorrer(const Red& red) {
    int origen = pedirCiudad(red, "Ciudad de inicio");
    auto bfs = red.grafo.bfs(origen);

    std::cout << "BFS\n";
    mostrarRecorrido(red, bfs.orden, &bfs.nivel, "output602-3.out");
    std::cout << "DFS\n";
    mostrarRecorrido(red, red.grafo.dfs(origen), nullptr, "output602-4.out");
}

void mostrarRuta(const Red& red, const Resultado& r, int origen, int destino,
                 const std::string& medio, const std::string& criterio) {
    std::cout << medio << " / " << criterio << " | ";
    if (r.camino.empty()) {
        std::cout << "No hay ruta en " << medio << " de " << red.ciudades[origen].nombre
                  << " a " << red.ciudades[destino].nombre << '\n';
    } else {
        for (std::size_t i = 0; i < r.camino.size(); ++i) {
            if (i > 0) std::cout << " -> ";
            std::cout << red.ciudades[r.camino[i]].nombre;
        }
        std::cout << " | " << r.km << " km | " << duracion(r.minutos)
                  << " h:mm | " << r.camino.size() - 1 << " tramos\n";
    }

    std::cout << "push=" << r.push << ", pop=" << r.pop << ", descartados="
              << r.descartados << ", relajaciones=" << r.relajaciones << '\n';
}

void rutas(const Red& red) {
    int origen = pedirCiudad(red, "Origen");
    int destino = pedirCiudad(red, "Destino");
    while (origen == destino) {
        std::cout << "Origen y destino son la misma ciudad.\n";
        destino = pedirCiudad(red, "Destino");
    }

    auto coincidencia = pedir("Prediccion: ¿coincidiran la mas corta y la mas rapida en cada medio? ");
    auto rapidez = pedir("Prediccion: ¿sera mas rapido el tren o el carro? ");

    auto tk = red.grafo.dijkstra(origen, destino, Tren, Kilometros);
    auto tt = red.grafo.dijkstra(origen, destino, Tren, Minutos);
    auto ck = red.grafo.dijkstra(origen, destino, Carro, Kilometros);
    auto ct = red.grafo.dijkstra(origen, destino, Carro, Minutos);

    mostrarRuta(red, tk, origen, destino, "tren", "mas corta");
    mostrarRuta(red, tt, origen, destino, "tren", "mas rapida");
    mostrarRuta(red, ck, origen, destino, "carro", "mas corta");
    mostrarRuta(red, ct, origen, destino, "carro", "mas rapida");

    if (tk.camino != tt.camino) std::cout << "Las rutas en tren son diferentes.\n";
    if (ck.camino != ct.camino) std::cout << "Las rutas en carro son diferentes.\n";

    if (!tt.camino.empty() && !ct.camino.empty()) {
        if (tt.minutos == ct.minutos) std::cout << "Tren y carro empatan en tiempo.\n";
        else std::cout << "Medio mas rapido: " << (tt.minutos < ct.minutos ? "tren" : "carro") << '\n';
    }
    std::cout << "Predicciones registradas: " << coincidencia << " | " << rapidez << '\n';
}

void experimento(const Red& red) {
    auto prediccion = pedir("Predice la lista mayor para Horner y primer caracter: ");

    for (bool simple : {false, true}) {
        TablaHash tabla(simple);
        for (std::size_t i = 0; i < red.ciudades.size(); ++i) {
            tabla.insert(red.ciudades[i].clave, static_cast<int>(i));
        }

        long long total = 0;
        for (const auto& ciudad : red.ciudades) {
            int comparaciones;
            tabla.search(ciudad.clave, comparaciones);
            total += comparaciones;
        }

        std::cout << (simple ? "Primer caracter | " : "Horner | ");
        tabla.estadisticas(std::cout);
        double promedio = red.ciudades.empty() ? 0.0 : static_cast<double>(total) / red.ciudades.size();
        std::cout << "Comparaciones promedio exitosas: " << promedio << '\n';
    }

    std::cout << "Prediccion: " << prediccion << '\n';
}
}

int main(int argc, char* argv[]) {
    Red red;
    if (!red.cargar(argc > 1 ? argv[1] : "EuropeCities2026.csv", std::cout)) return 1;

    try {
        while (true) {
            std::cout << "\n1. Ciudades\n2. Adyacencias\n3. Recorridos\n4. Rutas\n"
                         "5. Salir\n6. Experimento hash\n";
            auto opcion = pedir("Opcion: ");

            if (opcion == "1") listarCiudades(red);
            else if (opcion == "2") listarAdyacencias(red);
            else if (opcion == "3") recorrer(red);
            else if (opcion == "4") rutas(red);
            else if (opcion == "5") break;
            else if (opcion == "6") experimento(red);
            else std::cout << "Selecciona una opcion del 1 al 6.\n";
        }
    } catch (const std::ios_base::failure&) {
        std::cout << "\nFin de entrada.\n";
    }
}
