#include "Busqueda.h"
#include "Grafo.h"
#include "Mediciones.h"

#include <iostream>
#include <string>

namespace {
    const char* nombreRepresentacion(Representacion representacion) {
        if (representacion == Representacion::MATRIZ) return "Matriz";
        if (representacion == Representacion::LISTA_ADYACENCIA) return "Lista de adyacencia";
        return "Lista de arcos";
    }

    void mostrarResultado(const Grafo& grafo, int origen, int destino, Representacion representacion) {
        std::cout << "\nRepresentacion: " << nombreRepresentacion(representacion) << '\n';
        std::cout << "BFS: ";
        const auto caminoBfs = Busqueda::bfs(grafo, origen, destino, representacion);
        Mediciones::imprimirCamino(grafo, caminoBfs);
        std::cout << " (" << (caminoBfs.empty() ? 0 : static_cast<int>(caminoBfs.size()) - 1) << " clics)\n";

        std::cout << "DFS: ";
        const auto caminoDfs = Busqueda::dfs(grafo, origen, destino, representacion);
        Mediciones::imprimirCamino(grafo, caminoDfs);
        std::cout << " (" << (caminoDfs.empty() ? 0 : static_cast<int>(caminoDfs.size()) - 1) << " clics)\n";

        std::cout << "Tiempo BFS: " << Mediciones::tiempoPromedio(grafo, origen, destino, representacion, true) << " ms\n";
        std::cout << "Tiempo DFS: " << Mediciones::tiempoPromedio(grafo, origen, destino, representacion, false) << " ms\n";
    }
}

int main(int argc, char* argv[]) {
    const std::string rutaArticulos = argc >= 2 ? argv[1] : "articulos.txt";
    const std::string rutaEnlaces = argc >= 3 ? argv[2] : "enlaces.txt";

    Grafo grafoConsulta;
    if (!grafoConsulta.cargar(rutaArticulos, rutaEnlaces, Representacion::LISTA_ADYACENCIA)) {
        std::cout << "No se pudieron cargar los archivos de datos.\n";
        return 1;
    }

    std::cout << "Articulos cargados: " << grafoConsulta.cantidadArticulos() << '\n';
    std::cout << "Enlaces cargados: " << grafoConsulta.cantidadArcos() << '\n';

    std::string origenNombre;
    std::string destinoNombre;
    std::cout << "\nArticulo de origen: ";
    std::cin >> origenNombre;
    std::cout << "Articulo de destino: ";
    std::cin >> destinoNombre;

    const int origen = grafoConsulta.buscarArticulo(origenNombre);
    const int destino = grafoConsulta.buscarArticulo(destinoNombre);
    if (origen == -1 || destino == -1) {
        std::cout << "El origen o el destino no existe en articulos.txt.\n";
        return 1;
    }

    for (Representacion representacion : { Representacion::MATRIZ,
        Representacion::LISTA_ADYACENCIA, Representacion::LISTA_ARCOS }) {
        Grafo grafo;
        grafo.cargar(rutaArticulos, rutaEnlaces, representacion);
        mostrarResultado(grafo, origen, destino, representacion);
    }
    return 0;
}
