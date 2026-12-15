#pragma once

#include "Grafo.h"

#include <vector>

class Busqueda {
private:
    static std::vector<int> reconstruirCamino(int origen, int destino, const std::vector<int>& anterior);

public:
    static std::vector<int> bfs(const Grafo& grafo, int origen, int destino, Representacion representacion);
    static std::vector<int> dfs(const Grafo& grafo, int origen, int destino, Representacion representacion);
};
