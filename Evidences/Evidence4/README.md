// Ian Armando Borde Escobar A00846007

Compilar:

Para ejecutar pruebas:

c++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o /tmp/evidence4-tests
/tmp/evidence4-tests

Para abrir el menú:

c++ -std=c++17 -Wall -Wextra -pedantic main.cpp Red.cpp -o /tmp/evidence4-rutas
/tmp/evidence4-rutas

Recorridos

La última ciudad que recorrí fue Madrid. Los archivos output602-3.out y output602-4.out tienen el BFS y el DFS desde esa ciudad

Pruebas de la opción 4

Lisboa ---> Helsinki

- Tren por distancia: 4691 km, 63:50, 15 tramos
- Tren por tiempo: 5642 km, 46:51, 14 tramos
- Carro por distancia: 5207 km, 55:57, 11 tramos
- Carro por tiempo: 5207 km, 55:57, 11 tramos

En tren, la ruta más rápida recorre 951 km más, pero ahorra 16 h 59 min. En carro salió el mismo camino con los dos criterios

Barcelona ---> Sevilla

- Tren por distancia: Barcelona ---> Sevilla, 550 km, 5:40
- Tren por tiempo: Barcelona ---> Madrid ---> Sevilla, 1099 km, 5:20
- Carro por distancia y por tiempo: Barcelona ---> Sevilla, 994 km, 9:49

Sevilla ---> Barcelona

- Tren por distancia: Sevilla ---> Barcelona, 550 km, 5:40
- Tren por tiempo: Sevilla ---> Madrid ---> Barcelona, 1099 km, 5:05
- Carro por distancia: Sevilla ---> Barcelona, 993 km, 10:16
- Carro por tiempo: Sevilla ---> Madrid ---> Barcelona, 1056 km, 9:20

Al invertir el sentido, el tren más rápido tarda 15 minutos menos. En carro también cambia el camino más rápido. De Barcelona a Sevilla conviene ir directo y de Sevilla a Barcelona conviene pasar por Madrid

Madrid ---> Dubrovnik

El programa mostró «No hay ruta en tren de Madrid a Dubrovnik». En carro salió la misma ruta con los dos criterios: 2719 km, 32:22 y 10 tramos

Madrid ---> Reykjavik

El programa mostró «No hay ruta en tren de Madrid a Reykjavik» y «No hay ruta en carro de Madrid a Reykjavik» con ambos criterios

Ciudad de un renglón inválido

Probé Vigo como destino. Solo aparece en la línea 118, que se descartó por tener una distancia negativa en tren. El programa mostró «Destino: la ciudad "VIGO" no existe» y volvió a pedir el destino

Madrid ---> Turku

- Tren por distancia: 4256 km, 38:42, 9 tramos. La ruta pasa por Bordeaux
- Tren por tiempo: 4806 km, 38:16, 12 tramos. La ruta pasa por Barcelona, Marseille y Lyon
- Carro por distancia y por tiempo: 4434 km, 49:27, 9 tramos

Escogí este caso porque en tren la ruta más rápida hace tres tramos más y recorre 550 km adicionales para ahorrar 26 minutos