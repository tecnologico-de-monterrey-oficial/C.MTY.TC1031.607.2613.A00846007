// Ian Armando Borde Escobar A00846007

#include "Graph.h"
#include "GraphM.h"
#include <sstream>
#include <string>

std::string line(const char* prompt) {
    std::cout << prompt << '\n';
    std::string value;
    if (!std::getline(std::cin, value)) throw std::ios_base::failure("Fin de entrada");
    if (value.find_first_not_of(" \t\r") == std::string::npos)
        throw std::invalid_argument("Entrada vacia");
    return value;
}

int number(const char* prompt) {
    std::istringstream input(line(prompt));
    int value;
    char extra;
    if (!(input >> value) || (input >> extra)) throw std::invalid_argument("Se esperaba un entero");
    return value;
}

template<class G>
void session(bool directed) {
    G graph({"A", "B", "C", "D", "E"},
            {{"A","B",0}, {"A","C",8}, {"B","D",2}, {"D","C",1}}, directed);
    for (;;) {
        try {
            int option = number("1 Agregar vertice | 2 Agregar arco | 3 Eliminar vertice | 4 Eliminar arco\n5 Imprimir | 6 BFS | 7 DFS | 8 Dijkstra | 0 Volver");
            switch (option) {
                case 0: return;
                case 1: graph.addVertex(line("Vertice")); break;
                case 2: graph.addEdge({line("Origen"), line("Destino"), number("Peso entero")}); break;
                case 3: graph.removeVertex(line("Vertice")); break;
                case 4: graph.removeEdge({line("Origen"), line("Destino")}); break;
                case 5: graph.print(); break;
                case 6: graph.BFS(line("Inicio")); break;
                case 7: graph.DFS(line("Inicio")); break;
                case 8: graph.Dijkstra(line("Inicio")); break;
                default: throw std::invalid_argument("Opcion invalida");
            }
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
        }
    }
}

int main() {
    try {
        for (;;) {
            try {
                int type = number("Nueva sesion con grafo de ejemplo: 1 Lista | 2 Matriz | 0 Salir");
                if (type == 0) return 0;
                if (type != 1 && type != 2) throw std::invalid_argument("Opcion invalida");
                int mode = number("1 Dirigido | 2 No dirigido");
                if (mode != 1 && mode != 2) throw std::invalid_argument("Modo invalido");
                if (type == 1) session<Graph<std::string>>(mode == 1);
                else session<GraphM<std::string>>(mode == 1);
            } catch (const std::invalid_argument& error) {
                std::cout << error.what() << '\n';
            }
        }
    } catch (const std::ios_base::failure&) {
        return std::cin.eof() ? 0 : 1;
    }
}