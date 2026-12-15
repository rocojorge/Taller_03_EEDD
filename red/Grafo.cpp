#include "Grafo.h"

#include <fstream>
#include <iostream>
#include <unordered_map>

Grafo::Grafo() : representacion(Representacion::MATRIZ), cantidadEnlaces(0) {}

bool Grafo::cargar(const std::string& rutaArticulos, const std::string& rutaEnlaces,
    Representacion nuevaRepresentacion) {
    articulos.clear();
    matrizAdyacencia.clear();
    listaAdyacencia.clear();
    listaArcos.clear();
    cantidadEnlaces = 0;
    representacion = nuevaRepresentacion;

    cargarArticulos(rutaArticulos);
    cargarEnlaces(rutaEnlaces);

    return !articulos.empty() && cantidadEnlaces > 0;
}

void Grafo::cargarArticulos(const std::string& ruta) {
    std::ifstream archivo(ruta);
    std::string articulo;

    while (std::getline(archivo, articulo)) {
        if (!articulo.empty() && articulo.back() == '\r') articulo.pop_back();
        if (!articulo.empty()) articulos.push_back(articulo);
    }
}

void Grafo::cargarEnlaces(const std::string& ruta) {
    std::ifstream archivo(ruta);
    std::string origen;
    std::string destino;
    std::unordered_map<std::string, int> indices;

    for (int i = 0; i < static_cast<int>(articulos.size()); ++i) {
        indices[articulos[i]] = i;
    }

    while (archivo >> origen >> destino) {
        auto origenEncontrado = indices.find(origen);
        auto destinoEncontrado = indices.find(destino);
        if (origenEncontrado != indices.end() && destinoEncontrado != indices.end()) {
            const int indiceOrigen = origenEncontrado->second;
            const int indiceDestino = destinoEncontrado->second;
            ++cantidadEnlaces;

            if (representacion == Representacion::MATRIZ) {
                if (matrizAdyacencia.empty()) {
                    matrizAdyacencia.assign(cantidadArticulos(), std::vector<bool>(cantidadArticulos(), false));
                }
                matrizAdyacencia[indiceOrigen][indiceDestino] = true;
            }
            else if (representacion == Representacion::LISTA_ADYACENCIA) {
                if (listaAdyacencia.empty()) {
                    listaAdyacencia.assign(cantidadArticulos(), std::vector<int>());
                }
                listaAdyacencia[indiceOrigen].push_back(indiceDestino);
            }
            else {
                listaArcos.emplace_back(indiceOrigen, indiceDestino);
            }
        }
    }
}

int Grafo::cantidadArticulos() const { return static_cast<int>(articulos.size()); }
int Grafo::cantidadArcos() const { return cantidadEnlaces; }

int Grafo::buscarArticulo(const std::string& articulo) const {
    for (int i = 0; i < cantidadArticulos(); ++i) {
        if (articulos[i] == articulo) return i;
    }
    return -1;
}

const std::string& Grafo::getArticulo(int indice) const { return articulos.at(indice); }

const std::vector<std::vector<bool>>& Grafo::getMatrizAdyacencia() const { return matrizAdyacencia; }
const std::vector<std::vector<int>>& Grafo::getListaAdyacencia() const { return listaAdyacencia; }
const std::vector<Arco>& Grafo::getListaArcos() const { return listaArcos; }
