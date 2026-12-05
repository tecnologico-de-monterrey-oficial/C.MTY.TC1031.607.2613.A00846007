// Ian Armando Borde Escobar

Ambos heaps comienzan con los valores 30, 50, 20, 90, 40, 80, 70. Cuando el menú pida elegir una fila, escribe 1 para Max Heap o 2 para Min Heap.

Que se puede hacer:
Insertar: Inserta -5 dos veces en el Min Heap. Su tamaño pasa de 7 a 9.
Eliminar: Después de esas inserciones, las dos primeras eliminaciones del Min Heap devuelven -5.
Consultar el tope: Con los datos iniciales, el Max Heap muestra 90 y el Min Heap muestra 20. Consultar el tope conserva el tamaño.
Verificar si está vacío: Tras eliminar todos los valores de una fila, esta opción muestra Vacio. Si intentas eliminar otro valor, el programa vuelve al menú.
Obtener el tamaño: Al inicio, cada fila contiene 7 valores. Insertar o eliminar en una fila solo cambia el tamaño de esa fila.
Ordenar el ejemplo: Muestra la lista original en ambos sentidos y conserva los cambios realizados en las filas del menú.
Imprimir el heap y el árbol: Muestra el vector y luego el árbol de lado, con la raíz a la izquierda y el hijo derecho arriba.
Salir: Termina el programa.

La opción 6 produce esta salida:

Ascendente: 20 30 40 50 70 80 90
Descendente: 90 80 70 50 40 30 20

Cómo funciona

Se interpreta «lista dinámica» como std::vector, siguiendo el código de referencia. El vector representa un árbol binario completo. En Heap, cada padre es mayor o igual que sus hijos. En MinHeap, cada padre es menor o igual que sus hijos.

El constructor aplica shiftDown desde el último padre hasta la raíz. push agrega un valor al final y lo sube mientras tenga mayor prioridad que su padre. pop guarda la raíz, coloca el último valor en su lugar, aplica shiftDown y devuelve el valor guardado. top consulta la raíz sin extraerla.

Construir el heap desde un vector cuesta O(n). top, empty y size cuestan O(1). pop cuesta O(log n) y push cuesta O(log n) amortizado. heapSort extrae las raíces de un heap auxiliar. El Min Heap produce el orden ascendente y el Max Heap produce el descendente. Ordenar cuesta O(n log n) y usa O(n) de memoria adicional.

Reflexión personal sobre GitHub Copilot:

Completa este apartado con tu experiencia real. Si no utilizaste Copilot, indícalo en la primera respuesta.

¿Usaste Copilot durante la actividad? Si lo usaste, ¿en qué parte del código?
 Usé ChatGPT para entender el código y saber qué poner en la terminal para probarlo

Si recibiste una sugerencia, ¿cuál fue y por qué decidiste aceptarla, modificarla o descartarla?
 ChatGPT me sugirió meter 100 en el Max Heap. Me sirvió porque el número más grande al inicio era 90, así que era fácil ver si el tope cambiaba

Elige una prueba que hayas ejecutado. ¿Qué esperabas que devolviera el programa, qué devolvió y qué aprendiste del resultado?

 Inserté 100 en el Max Heap y esperaba que quedara arriba. El tope cambió de 90 a 100, y al eliminarlo el programa devolvió 100. Con eso entendí que el Max Heap saca primero el número más grande, no el que metí primero