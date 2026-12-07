// Ian Armando Borde Escobar A00846007

Compilar y ejecutar

Para compilar, hay que estar en `Act3.2-HashTable` y ejecutar:

    c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror main.cpp Hash.cpp TablaEncadenamiento.cpp TablaSondeoLineal.cpp -o hash
    ./hash

Predicciones

1. Con 28 matrículas en 31 casillas, esperaría que una búsqueda exitosa me tomara más pasos en sondeo lineal que en encadenamiento. Como casi toda la tabla está ocupada, podría encontrar bloques largos que tendría que recorrer. En encadenamiento solo tendría que revisar la lista de la casilla que le toca a la matrícula

2. Después de las bajas, esperaría que me fallaran cuatro búsquedas sin lápidas. Tres serían falsos negativos porque las matrículas de las casillas 30, 0 y 1 siguen activas, pero al buscarlas me detendría en el hueco de la casilla 29. La cuarta sería la búsqueda de la matrícula que sí di de baja

3. Con el hash polinomial base 31 y una tabla de tamaño 31, esperaría que solo influyera el último carácter. En cada paso multiplico el acumulador por 31, así que su aporte desaparece al calcular el módulo. Como las matrículas terminan en un dígito, esperaría hasta diez casillas de origen distintas

Comparación de las funciones hash

Cargué las mismas 28 matrículas de prueba desde cero con cada función, primero en una tabla de 31 casillas y luego en una de 67. Como no hice bajas, en sondeo obtuve 3 casillas vacías con el primer tamaño y 39 con el segundo

Con el hash numérico, en la tabla de 31 obtuve 11 listas vacías. La lista más larga tuvo 4 matrículas y el bloque circular más largo ocupó 28 casillas. Al usar 67, obtuve 45 listas vacías, una lista máxima de 2 matrículas y un bloque máximo de 9 casillas

Con el polinomial base 31, incluyendo la A, obtuve 22 listas vacías en la tabla de 31. La lista más larga tuvo 6 matrículas y el bloque circular llegó a 28 casillas. En la de 67 obtuve 45 listas vacías, una lista máxima de 3 matrículas y un bloque circular máximo de 5 casillas

Con FNV-1a obtuve 14 listas vacías en la tabla de 31. La lista más larga tuvo 4 matrículas y el bloque circular llegó a 23 casillas. En la de 67 obtuve 47 listas vacías, una lista máxima de 3 matrículas y un bloque circular máximo de 7 casillas

Preguntas y respuestas

Pregunta 1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?

En sondeo lineal, dejo de buscar cuando encuentro una casilla `VACIA`. Si al dar de baja una matrícula dejo un hueco, me puedo detener antes de llegar a otra matrícula que sigue activa y quedó más adelante por una colisión. Si dejo una lápida, puedo seguir buscando. En encadenamiento, cuando borro un nodo, los demás siguen enlazados y puedo recorrer el resto de la lista

Pregunta 2. En el paso 3, buscar A01287161, que se dio de baja, cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?

Cuando encuentro una lápida, sigo buscando hasta llegar a una casilla vacía o completar una vuelta. Al buscar la baja equivalente en mis datos de prueba, `A00918931`, hice 28 sondeos con lápidas y 1 sin ellas. Si hiciera cientos de bajas en una tabla más grande, podría acumular tantas lápidas que me tomaría más pasos confirmar que una matrícula no está. Al hacer el rehash, vuelvo a insertar las matrículas activas y elimino las lápidas

Pregunta 3. ¿Qué habría pasado en el paso 4 con A00846007 si se usara la primera lápida sin seguir buscando?

Si hubiera insertado la matrícula al encontrar la primera lápida, habría creado un duplicado si la misma matrícula seguía más adelante. Por eso guardo la posición de la lápida y sigo buscando. En mi prueba, encontré `A00654346` en la casilla 0 y rechacé el alta después de tres sondeos

Pregunta 4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?

En mi prueba vi que el sondeo lineal se degradó más porque para varias búsquedas tuve que recorrer los mismos bloques de casillas ocupadas. Después de las altas, medí un promedio de 3.750 sondeos con lápidas y 1.500 comparaciones en encadenamiento por búsqueda exitosa. Cuando hice el rehash a 67, la carga bajó de 0.903 a 0.418. El bloque circular más largo pasó de 28 a 12 y los promedios bajaron a 1.321 sondeos y 1.179 comparaciones

Pregunta 5. ¿Qué hace buena o mala a una función hash para matrículas?

Para evaluar una función, me fijo en cómo reparte las matrículas aunque compartan un prefijo o tengan dígitos parecidos. Con 31 casillas, vi que FNV-1a dejó un bloque más corto que el hash numérico, de 23 en lugar de 28. En encadenamiento, vi que el numérico usó más listas, porque dejó 11 vacías frente a las 14 de FNV-1a

Con el polinomial y 31 casillas, obtuve 22 listas vacías y una lista de hasta 6 matrículas porque solo influyó el último dígito. Con 67 casillas, esa misma función me dio el bloque más corto de la comparación, de 5 casillas. Por eso, al comparar funciones, tomo en cuenta el tamaño de la tabla y qué estoy midiendo