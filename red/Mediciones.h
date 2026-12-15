#pragma once

#include "Busqueda.h"

class Mediciones {
public:
    static double tiempoPromedio(const Grafo& grafo, int origen, int destino,
        Representacion representacion, bool usarBfs);
    static void imprimirCamino(const Grafo& grafo, const std::vector<int>& camino);
};
