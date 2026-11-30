// Ian Armando Borde Escobar A00846007

Archivos

- Heap.h
- BST.h
- Registro.h
- LectorJSON.h
- main.cpp
- tests.cpp
- experimento_bst.cpp

Compilar y ejecutar

Se requiere un compilador compatible con C++11.

    c++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o evidence3
    ./evidence3 log607-3.json

Las opciones 1 y 2 generan output608-1.out y output608-2.out en el directorio actual.

Pruebas

    c++ -std=c++11 -Wall -Wextra -pedantic tests.cpp -o tests
    ./tests

Historial de commits

1. Estructuras base: Heap.h, BST.h y Registro.h.
2. Lectura y validación JSON: LectorJSON.h.
3. Ordenamientos con MaxHeap y MinHeap: main.cpp.
4. Top 10 y búsqueda por IP con BST: main.cpp.
5. Pruebas y documentación: tests.cpp, README.md y ReflexEvidencia3.pdf.
6. Salidas y evidencia final: archivos .out y PDF completado.

Uso de IA

La IA me ayudó a hacer pruebas y ayudarme con preguntas puntuales, y eso me ahorró tiempo. Al revisar el código generado, detecté que RegistroAscending y RegistroDescending estaban definidos tanto en Registro.h como en main.cpp. Eso provocaba definiciones duplicadas. La corrección fue conservar los comparadores en Registro.h y quitar las definiciones duplicadas de main.cpp. La IA me ayudo a hacer la actividad en menos tiempo, y cada pregunta que le hacia lo entendia hasta que las probe y le encontre logica con lo que me decia