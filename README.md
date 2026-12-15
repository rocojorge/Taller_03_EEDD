# Taller 3 - Red de articulos de Wikipedia

## Integrantes

Gabriel Melero Montero 40017058-4 @rocojorge ICCI

## Descripcion

El programa construye un grafo dirigido a partir de `articulos.txt` y `enlaces.txt`. Cada consulta crea una sola representacion a la vez: matriz de adyacencia, lista de adyacencia o lista de arcos. Para cada representacion se ejecutan BFS y DFS, se reconstruye el camino y se informa su cantidad de clics y el tiempo promedio de diez repeticiones.

## Estructura

```text
Taller03_EDD_base/
├── CMakeLists.txt
├── README.md
├── INFORME_DISENO.md
├── data/
└── red/
    ├── Arco.h / Arco.cpp
    ├── Grafo.h / Grafo.cpp
    ├── Busqueda.h / Busqueda.cpp
    ├── Mediciones.h / Mediciones.cpp
    └── red.cpp
```

## Compilacion y ejecucion

Desde Visual Studio Community se puede abrir `CMakeLists.txt` como proyecto CMake. El ejecutable acepta las rutas de los archivos como argumentos:

```text
red_wikipedia.exe ruta\articulos.txt ruta\enlaces.txt
```

Si no se entregan argumentos, busca ambos archivos en el directorio de ejecucion.

Al iniciar, el programa presenta un menu:

1. `Consultar un par de articulos`: solicita un origen y un destino, muestra los caminos BFS y DFS para las tres representaciones y calcula sus tiempos promedio.
2. `Ejecutar bateria de 11 pares`: ejecuta automaticamente los diez pares definidos en el enunciado y solicita el par 11, que es de libre eleccion. Para cada representacion imprime los clics de BFS y DFS y el promedio de diez mediciones en milisegundos.
3. `Medir memoria de una representacion`: deja pausado el proceso con ninguna o una sola representacion construida, para registrar su memoria en el Administrador de tareas.
0. `Salir`.

## Notas para la entrega

El enunciado solicita registrar los once pares de prueba, completar las tablas de caminos, tiempos y memoria, y responder las preguntas con mediciones reales. La opcion de bateria deja automatizadas las tablas de caminos y tiempos. Las mediciones de memoria deben levantarse en el Administrador de tareas usando una ejecucion por representacion, incluyendo una ejecucion sin construir el grafo.
