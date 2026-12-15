#include "Arco.h"

Arco::Arco(int origen, int destino) : origen(origen), destino(destino) {}

int Arco::getOrigen() const { return origen; }
int Arco::getDestino() const { return destino; }
