#include "../include/Tablero.h"

Tablero::Tablero() {
    reiniciar();
}

void Tablero::reiniciar() {
    for (int f = 0; f < FILAS; ++f) {
        for (int c = 0; c < COLUMNAS; ++c) {
            matriz[f][c] = 0;
        }
    }
}

bool Tablero::esPosicionValida(const Pieza& pieza) const {
    int tam = pieza.getTamano();
    for (int f = 0; f < tam; ++f) {
        for (int c = 0; c < tam; ++c) {
            if (pieza.getCelda(f, c) != 0) {
                int filaTablero = pieza.getFila() + f;
                int colTablero = pieza.getCol() + c;

                if (colTablero < 0 || colTablero >= COLUMNAS || filaTablero >= FILAS) {
                    return false;
                }
                if (filaTablero >= 0 && matriz[filaTablero][colTablero] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void Tablero::fijarPieza(const Pieza& pieza) {
    int tam = pieza.getTamano();
    for (int f = 0; f < tam; ++f) {
        for (int c = 0; c < tam; ++c) {
            int valor = pieza.getCelda(f, c);
            if (valor != 0) {
                int filaTablero = pieza.getFila() + f;
                int colTablero = pieza.getCol() + c;
                if (filaTablero >= 0 && filaTablero < FILAS &&
                    colTablero >= 0 && colTablero < COLUMNAS) {
                    matriz[filaTablero][colTablero] = valor;
                }
            }
        }
    }
}

bool Tablero::estaFilaLlena(int fila) const {
    for (int c = 0; c < COLUMNAS; ++c) {
        if (matriz[fila][c] == 0) {
            return false;
        }
    }
    return true;
}

void Tablero::bajarFilasDesde(int fila) {
    for (int f = fila; f > 0; --f) {
        for (int c = 0; c < COLUMNAS; ++c) {
            matriz[f][c] = matriz[f - 1][c];
        }
    }
    for (int c = 0; c < COLUMNAS; ++c) {
        matriz[0][c] = 0;
    }
}

int Tablero::limpiarLineasRecursivo(int fila) {
    if (fila < 0) {
        return 0;
    }
    if (estaFilaLlena(fila)) {
        bajarFilasDesde(fila);
        return 1 + limpiarLineasRecursivo(fila);
    }
    return limpiarLineasRecursivo(fila - 1);
}

int Tablero::limpiarLineas() {
    return limpiarLineasRecursivo(FILAS - 1);
}

int Tablero::calcularFilaFantasmaRecursivo(Pieza copia) const {
    copia.mover(1, 0);
    if (!esPosicionValida(copia)) {
        return copia.getFila() - 1;
    }
    return calcularFilaFantasmaRecursivo(copia);
}

int Tablero::calcularFilaFantasma(const Pieza& pieza) const {
    return calcularFilaFantasmaRecursivo(pieza);
}

int Tablero::getCelda(int fila, int col) const {
    if (fila < 0 || fila >= FILAS || col < 0 || col >= COLUMNAS) {
        return -1;
    }
    return matriz[fila][col];
}
