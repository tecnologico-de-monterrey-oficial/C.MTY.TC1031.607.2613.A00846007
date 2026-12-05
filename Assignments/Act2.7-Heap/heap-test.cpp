// Ian Armando Borde Escobar A00846007

#include "heap.h"
#include <sstream>

using namespace std;

bool leer(const char* mensaje, int& valor) {
    string linea;
    while (cout << mensaje && getline(cin, linea)) {
        istringstream entrada(linea);
        char extra;
        if (entrada >> valor && !(entrada >> extra)) return true;
        cout << "Escribe un entero valido.\n";
    }
    return false;
}

template<class Cola>
bool operar(Cola& heap, int opcion) {
    if (opcion == 1) {
        int dato;
        if (!leer("Valor: ", dato)) return false;
        heap.push(dato);
    } else if (opcion == 5) {
        cout << "Tamano: " << heap.size() << '\n';
    } else if (opcion == 4 || heap.empty()) {
        cout << (heap.empty() ? "Vacio" : "Con datos") << '\n';
    } else if (opcion == 2) {
        cout << "Eliminado: " << heap.pop() << '\n';
    } else if (opcion == 3) {
        cout << "Tope: " << heap.top() << '\n';
    } else {
        heap.print();
        heap.printTree(0, 0);
    }
    return true;
}

void imprimir(const vector<int>& datos) {
    for (int dato : datos) cout << ' ' << dato;
    cout << '\n';
}

int main() {
    vector<int> list{30, 50, 20, 90, 40, 80, 70};
    Heap<int> maximos(list);
    MinHeap<int> minimos(list);
    int opcion;
    while (leer("\n1 Insertar | 2 Eliminar | 3 Tope | 4 Vacio | 5 Tamano\n6 Ordenar ejemplo | 7 Imprimir heap y arbol | 0 Salir\nOpcion: ", opcion)) {
        if (opcion == 0) break;
        if (opcion == 6) {
            cout << "Ascendente:";
            imprimir(heapSort<MinHeap<int>>(list));
            cout << "Descendente:";
            imprimir(heapSort<Heap<int>>(list));
            continue;
        }
        if (opcion < 1 || opcion > 7) {
            cout << "Opcion desconocida.\n";
            continue;
        }
        int tipo;
        if (!leer("1 Max Heap | 2 Min Heap: ", tipo)) break;
        if (tipo == 1) {
            if (!operar(maximos, opcion)) break;
        } else if (tipo == 2) {
            if (!operar(minimos, opcion)) break;
        } else {
            cout << "Heap desconocido.\n";
        }
    }
}