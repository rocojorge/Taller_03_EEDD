#include "Busqueda.h"

#include <algorithm>
#include <queue>
#include <stack>

std::vector<int> Busqueda::reconstruirCamino(int origen, int destino, const std::vector<int>& anterior) {
    std::vector<int> camino;
    if (origen == destino) return { origen };
    if (anterior[destino] == -1) return camino;

    int actual = destino;
    while (actual != -1) {
        camino.push_back(actual);
        actual = anterior[actual];
    }

    std::reverse(camino.begin(), camino.end());
    return camino;
}

static void agregarVecinos(const Grafo& grafo, int actual, Representacion representacion, std::vector<int>& vecinos) {
    if (representacion == Representacion::LISTA_ADYACENCIA) {
        vecinos = grafo.getListaAdyacencia()[actual];
        return;
    }

    if (representacion == Representacion::MATRIZ) {
        const auto& matriz = grafo.getMatrizAdyacencia();
        for (int i = 0; i < grafo.cantidadArticulos(); ++i) {
            if (matriz[actual][i]) vecinos.push_back(i);
        }
        return;
    }

    for (const Arco& arco : grafo.getListaArcos()) {
        if (arco.getOrigen() == actual) vecinos.push_back(arco.getDestino());
    }
}

std::vector<int> Busqueda::bfs(const Grafo& grafo, int origen, int destino, Representacion representacion) {
    std::vector<bool> visitado(grafo.cantidadArticulos(), false);
    std::vector<int> anterior(grafo.cantidadArticulos(), -1);
    std::queue<int> pendientes;

    visitado[origen] = true;
    pendientes.push(origen);

    while (!pendientes.empty()) {
        int actual = pendientes.front();
        pendientes.pop();
        if (actual == destino) break;

        std::vector<int> vecinos;
        agregarVecinos(grafo, actual, representacion, vecinos);
        for (int vecino : vecinos) {
            if (!visitado[vecino]) {
                visitado[vecino] = true;
                anterior[vecino] = actual;
                pendientes.push(vecino);
            }
        }
    }

    return reconstruirCamino(origen, destino, anterior);
}

std::vector<int> Busqueda::dfs(const Grafo& grafo, int origen, int destino, Representacion representacion) {
    std::vector<bool> visitado(grafo.cantidadArticulos(), false);
    std::vector<int> anterior(grafo.cantidadArticulos(), -1);
    std::stack<int> pendientes;

    pendientes.push(origen);
    while (!pendientes.empty()) {
        int actual = pendientes.top();
        pendientes.pop();
        if (visitado[actual]) continue;
        visitado[actual] = true;
        if (actual == destino) break;

        std::vector<int> vecinos;
        agregarVecinos(grafo, actual, representacion, vecinos);
        for (auto iterador = vecinos.rbegin(); iterador != vecinos.rend(); ++iterador) {
            if (!visitado[*iterador]) {
                if (anterior[*iterador] == -1) anterior[*iterador] = actual;
                pendientes.push(*iterador);
            }
        }
    }

    return reconstruirCamino(origen, destino, anterior);
}
