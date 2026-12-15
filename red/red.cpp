#include "Busqueda.h"
#include "Grafo.h"
#include "Mediciones.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

namespace {
    struct ParPrueba {
        std::string origen;
        std::string destino;
    };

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

    int cantidadClics(const std::vector<int>& camino) {
        if (camino.empty()) return -1;
        return static_cast<int>(camino.size()) - 1;
    }

    void ejecutarConsultaIndividual(const std::string& rutaArticulos,
        const std::string& rutaEnlaces) {
        Grafo grafoConsulta;
        if (!grafoConsulta.cargar(rutaArticulos, rutaEnlaces,
            Representacion::LISTA_ADYACENCIA)) {
            std::cout << "No se pudieron cargar los archivos de datos.\n";
            return;
        }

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
            return;
        }

        for (Representacion representacion : { Representacion::MATRIZ,
            Representacion::LISTA_ADYACENCIA, Representacion::LISTA_ARCOS }) {
            Grafo grafo;
            grafo.cargar(rutaArticulos, rutaEnlaces, representacion);
            mostrarResultado(grafo, origen, destino, representacion);
        }
    }

    void ejecutarBateria(const std::string& rutaArticulos,
        const std::string& rutaEnlaces) {
        std::vector<ParPrueba> pares = {
            { "Isaac_Newton", "The_Simpsons" },
            { "Easter_Island", "Star_Wars" },
            { "Linux", "Toy_Story" },
            { "Toy_Story", "Linux" },
            { "Google", "Vampire" },
            { "Vampire", "Google" },
            { "Scheme_programming_language", "Black_panther" },
            { "Guitar", "AC_DC" },
            { "Color_Graphics_Adapter", "Computer" },
            { "Chile", "Chile" }
        };

        ParPrueba parLibre;
        std::cout << "\nPar 11 - articulo de origen: ";
        std::cin >> parLibre.origen;
        std::cout << "Par 11 - articulo de destino: ";
        std::cin >> parLibre.destino;
        pares.push_back(parLibre);

        for (Representacion representacion : { Representacion::MATRIZ,
            Representacion::LISTA_ADYACENCIA, Representacion::LISTA_ARCOS }) {
            Grafo grafo;
            if (!grafo.cargar(rutaArticulos, rutaEnlaces, representacion)) {
                std::cout << "No se pudo construir la representacion del grafo.\n";
                return;
            }

            std::cout << "\n=== " << nombreRepresentacion(representacion) << " ===\n";
            std::cout << std::left << std::setw(6) << "Par"
                << std::setw(12) << "BFS clics"
                << std::setw(12) << "DFS clics"
                << std::setw(14) << "BFS ms"
                << std::setw(14) << "DFS ms" << '\n';

            for (int i = 0; i < static_cast<int>(pares.size()); ++i) {
                const int origen = grafo.buscarArticulo(pares[i].origen);
                const int destino = grafo.buscarArticulo(pares[i].destino);
                if (origen == -1 || destino == -1) {
                    std::cout << std::left << std::setw(6) << i + 1
                        << "Articulo no encontrado\n";
                    continue;
                }

                const std::vector<int> caminoBfs = Busqueda::bfs(
                    grafo, origen, destino, representacion);
                const std::vector<int> caminoDfs = Busqueda::dfs(
                    grafo, origen, destino, representacion);
                const double tiempoBfs = Mediciones::tiempoPromedio(
                    grafo, origen, destino, representacion, true);
                const double tiempoDfs = Mediciones::tiempoPromedio(
                    grafo, origen, destino, representacion, false);

                std::cout << std::left << std::setw(6) << i + 1
                    << std::setw(12) << (cantidadClics(caminoBfs) == -1
                        ? std::string("sin camino")
                        : std::to_string(cantidadClics(caminoBfs)))
                    << std::setw(12) << (cantidadClics(caminoDfs) == -1
                        ? std::string("sin camino")
                        : std::to_string(cantidadClics(caminoDfs)))
                    << std::fixed << std::setprecision(4)
                    << std::setw(14) << tiempoBfs
                    << std::setw(14) << tiempoDfs << '\n';
            }
        }
    }

    void ejecutarMedicionMemoria(const std::string& rutaArticulos,
        const std::string& rutaEnlaces) {
        int opcion = -1;
        std::cout << "\n=== Medicion de memoria ===\n";
        std::cout << "1. Sin construir ningun grafo\n";
        std::cout << "2. Solo matriz de adyacencia\n";
        std::cout << "3. Solo lista de adyacencia\n";
        std::cout << "4. Solo lista de arcos\n";
        std::cout << "0. Volver al menu\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;

        if (opcion == 0) return;

        Grafo grafo;
        if (opcion == 1) {
            std::cout << "No se construira ningun grafo.\n";
        } else {
            Representacion representacion = Representacion::MATRIZ;
            if (opcion == 3) representacion = Representacion::LISTA_ADYACENCIA;
            if (opcion == 4) representacion = Representacion::LISTA_ARCOS;

            if (!grafo.cargar(rutaArticulos, rutaEnlaces, representacion)) {
                std::cout << "No se pudieron cargar los archivos de datos.\n";
                return;
            }
            std::cout << "Grafo construido con " << grafo.cantidadArticulos()
                << " articulos y " << grafo.cantidadArcos() << " enlaces.\n";
        }

        std::cout << "Mida la memoria de red_wikipedia.exe en el Administrador"
            << " de tareas.\n";
        std::cout << "Presione ENTER para volver al menu...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }
}

int main(int argc, char* argv[]) {
    const std::string rutaArticulos = argc >= 2 ? argv[1] : "articulos.txt";
    const std::string rutaEnlaces = argc >= 3 ? argv[2] : "enlaces.txt";

    int opcion = -1;
    while (opcion != 0) {
        std::cout << "\n=== Menu principal ===\n";
        std::cout << "1. Consultar un par de articulos\n";
        std::cout << "2. Ejecutar bateria de 11 pares\n";
        std::cout << "3. Medir memoria de una representacion\n";
        std::cout << "0. Salir\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;

        if (opcion == 1) {
            ejecutarConsultaIndividual(rutaArticulos, rutaEnlaces);
        } else if (opcion == 2) {
            ejecutarBateria(rutaArticulos, rutaEnlaces);
        } else if (opcion == 3) {
            ejecutarMedicionMemoria(rutaArticulos, rutaEnlaces);
        } else if (opcion != 0) {
            std::cout << "Opcion no valida.\n";
        }
    }

    return 0;
}
