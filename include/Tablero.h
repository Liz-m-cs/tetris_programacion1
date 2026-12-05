#ifndef TABLERO_H
#define TABLERO_H

#include "Pieza.h"

class Tablero {
public:
    static const int FILAS = 20;
    static const int COLUMNAS = 10;

private:
    int matriz[FILAS][COLUMNAS];

    bool estaFilaLlena(int fila) const;
    void bajarFilasDesde(int fila);
    int limpiarLineasRecursivo(int fila);
    int calcularFilaFantasmaRecursivo(Pieza copia) const;

public:
    Tablero();

    void reiniciar();
    bool esPosicionValida(const Pieza& pieza) const;
    void fijarPieza(const Pieza& pieza);
    int limpiarLineas();
    int calcularFilaFantasma(const Pieza& pieza) const;

    int getCelda(int fila, int col) const;
};

#endif
