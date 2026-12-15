#pragma once

#include "Arco.h"

#include <string>
#include <vector>

enum class Representacion {
    MATRIZ,
    LISTA_ADYACENCIA,
    LISTA_ARCOS
};

class Grafo {
private:
    std::vector<std::string> articulos;
    std::vector<std::vector<bool>> matrizAdyacencia;
    std::vector<std::vector<int>> listaAdyacencia;
    std::vector<Arco> listaArcos;
    Representacion representacion;
    int cantidadEnlaces;

    void cargarArticulos(const std::string& ruta);
    void cargarEnlaces(const std::string& ruta);

public:
    Grafo();
    bool cargar(const std::string& rutaArticulos, const std::string& rutaEnlaces,
        Representacion representacion);

    int cantidadArticulos() const;
    int cantidadArcos() const;
    int buscarArticulo(const std::string& articulo) const;
    const std::string& getArticulo(int indice) const;

    const std::vector<std::vector<bool>>& getMatrizAdyacencia() const;
    const std::vector<std::vector<int>>& getListaAdyacencia() const;
    const std::vector<Arco>& getListaArcos() const;
};
