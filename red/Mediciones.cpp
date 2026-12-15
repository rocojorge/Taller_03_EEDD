#include "Mediciones.h"

#include <chrono>
#include <iostream>

double Mediciones::tiempoPromedio(const Grafo& grafo, int origen, int destino,
    Representacion representacion, bool usarBfs) {
    double acumulado = 0.0;
    for (int repeticion = 0; repeticion < 10; ++repeticion) {
        const auto inicio = std::chrono::steady_clock::now();
        if (usarBfs) Busqueda::bfs(grafo, origen, destino, representacion);
        else Busqueda::dfs(grafo, origen, destino, representacion);
        const auto fin = std::chrono::steady_clock::now();
        acumulado += std::chrono::duration<double, std::milli>(fin - inicio).count();
    }
    return acumulado / 10.0;
}

void Mediciones::imprimirCamino(const Grafo& grafo, const std::vector<int>& camino) {
    if (camino.empty()) {
        std::cout << "sin camino";
        return;
    }

    for (int i = 0; i < static_cast<int>(camino.size()); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << grafo.getArticulo(camino[i]);
    }
}
