#pragma once

class Arco {
private:
    int origen;
    int destino;

public:
    Arco(int origen, int destino);
    int getOrigen() const;
    int getDestino() const;
};
