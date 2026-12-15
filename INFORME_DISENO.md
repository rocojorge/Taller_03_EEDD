# Informe de ideas de diseño - Taller 3

## 1. Lectura del enunciado

El problema modela los articulos como vertices y los enlaces como arcos dirigidos. La direccion es importante: que exista un enlace de `A` a `B` no implica que exista otro de `B` a `A`.

Los requisitos centrales son cargar los datos, construir tres representaciones, implementar BFS y DFS sin librerias que resuelvan grafos, reconstruir el camino y comparar tiempo y memoria.

## 2. Decision general de diseño

La clase `Grafo` concentra los datos y recibe la representacion que debe construir. En una ejecucion se mantiene una sola representacion; el `main` crea y destruye un `Grafo` por separado para matriz, lista de adyacencia y lista de arcos. Esto respeta la medicion de memoria del enunciado.

La clase `Arco` representa un enlace dirigido mediante dos indices enteros. Los indices son mas eficientes que repetir los nombres de los articulos dentro de cada enlace; el vector de nombres se conserva en `Grafo` para mostrar resultados.

## 3. Clases y responsabilidades

| Clase | Responsabilidad |
|---|---|
| `Arco` | Guardar origen y destino de un enlace dirigido. |
| `Grafo` | Leer archivos, asignar indices y construir matriz, lista de adyacencia y lista de arcos. |
| `Busqueda` | Ejecutar BFS y DFS, y reconstruir el camino con el vector de predecesores. |
| `Mediciones` | Repetir cada busqueda diez veces, calcular el promedio e imprimir caminos. |
| `red.cpp` | Mostrar el menu, ejecutar consultas individuales y recorrer la bateria de once pares. |

Se evita usar herencia porque no aporta una relacion real en este dominio. La POO se aplica mediante clases con estado privado, metodos publicos y responsabilidades separadas.

## 4. Representaciones

La matriz usa una posicion `(i, j)` para indicar si existe un arco desde el articulo `i` al articulo `j`. Su ventaja es consultar un enlace en tiempo constante, pero usa espacio cuadratico.

La lista de adyacencia guarda, para cada origen, los destinos directamente alcanzables. Es adecuada para recorridos porque visita los vecinos existentes sin revisar todos los posibles destinos.

La lista de arcos conserva cada enlace como un par origen-destino. Es la representacion mas directa del archivo, pero para obtener los vecinos de un articulo se debe recorrer la lista completa de arcos.

## 5. BFS y DFS

BFS usa una cola y explora por niveles. Por eso, en un grafo no ponderado, el primer camino encontrado hacia un destino es uno de longitud minima en cantidad de clics.

DFS usa una pila y sigue una rama antes de retroceder. Encuentra un camino si existe, pero no garantiza que sea el mas corto. En ambos algoritmos, `visitado` evita ciclos y `anterior` permite reconstruir solamente los articulos del camino final.

El orden de vecinos queda determinado por el archivo y por la representacion. Esto puede hacer que dos representaciones produzcan caminos DFS diferentes, aunque tengan la misma longitud.

## 6. Complejidad esperada

Sea `V` la cantidad de articulos y `E` la cantidad de enlaces.

| Representacion | BFS/DFS esperada |
|---|---|
| Matriz | `O(V^2)`, porque se revisa una fila completa para encontrar vecinos. |
| Lista de adyacencia | `O(V + E)`, porque cada vertice y arco relevante se recorren una vez. |
| Lista de arcos | `O(V * E)` en el peor caso, porque cada vertice visitado puede recorrer toda la lista de arcos. |

La matriz suele ocupar mas memoria por sus `V^2` posiciones. La lista de arcos suele ocupar menos cuando el grafo es disperso. La lista de adyacencia busca un equilibrio entre espacio y velocidad de recorrido.

## 7. Medicion experimental

El cronometro se inicia justo antes de BFS o DFS y se detiene justo despues. No incluye lectura de archivos ni construccion del grafo, como pide el enunciado. Cada combinacion de par, algoritmo y representacion se repite diez veces y se informa el promedio en milisegundos.

Para memoria, la opcion correspondiente del menu permite ejecutar una vez sin construir grafos y una vez construyendo una sola representacion. El proceso queda pausado para medir su `Working Set` en el Administrador de tareas. La medicion debe hacerse con el mismo ejecutable, mismos datos y condiciones comparables. No se deben mezclar memoria de carga de archivos con la memoria propia de una representacion si el objetivo es comparar estructuras.

## 8. Defensa de las hipotesis

Antes de medir, la prediccion razonable es que la lista de adyacencia sea la mas rapida para BFS y DFS, porque el grafo tiene muchos menos enlaces que todas las posibles parejas. La matriz podria ser competitiva en consultas de vecindad, pero obliga a revisar muchos falsos enlaces.

La matriz deberia ocupar mas memoria por su crecimiento cuadratico. La lista de arcos deberia ser compacta, aunque puede ser mas lenta al buscar vecinos. BFS deberia entregar caminos mas cortos o iguales que DFS; solo coincidiran siempre si la exploracion DFS encuentra casualmente un camino minimo.

## 9. Aspectos a completar en el informe final

1. Identificar integrantes, RUT, carrera, usuarios de GitHub y URL del repositorio.
2. Elegir la opcion de bateria del menu y registrar los caminos y clics de los once pares.
3. Completar la tabla de tiempos para BFS y DFS en las tres representaciones usando la salida del programa.
4. Completar la tabla de memoria con ejecuciones controladas.
5. Responder las nueve preguntas usando las mediciones y explicar cualquier resultado inesperado.
