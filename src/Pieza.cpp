#include "../include/Pieza.h"

Pieza::Pieza(int tipo, int filaInicial, int colInicial)
    : tipo(tipo), tamano(3), fila(filaInicial), col(colInicial) {
    if (this->tipo < 1 || this->tipo > 7) {
        this->tipo = 1;
    }
    inicializarForma();
}

void Pieza::inicializarForma() {
    for (int f = 0; f < 4; ++f) {
        for (int c = 0; c < 4; ++c) {
            forma[f][c] = 0;
        }
    }

    switch (tipo) {
        case 1: // I (4x4)
            tamano = 4;
            forma[1][0] = 1; forma[1][1] = 1; forma[1][2] = 1; forma[1][3] = 1;
            break;
        case 2: // O (2x2)
            tamano = 2;
            forma[0][0] = 2; forma[0][1] = 2;
            forma[1][0] = 2; forma[1][1] = 2;
            break;
        case 3: // T (3x3)
            tamano = 3;
            forma[0][1] = 3;
            forma[1][0] = 3; forma[1][1] = 3; forma[1][2] = 3;
            break;
        case 4: // S (3x3)
            tamano = 3;
            forma[0][1] = 4; forma[0][2] = 4;
            forma[1][0] = 4; forma[1][1] = 4;
            break;
        case 5: // Z (3x3)
            tamano = 3;
            forma[0][0] = 5; forma[0][1] = 5;
            forma[1][1] = 5; forma[1][2] = 5;
            break;
        case 6: // J (3x3)
            tamano = 3;
            forma[0][0] = 6;
            forma[1][0] = 6; forma[1][1] = 6; forma[1][2] = 6;
            break;
        case 7: // L (3x3)
            tamano = 3;
            forma[0][2] = 7;
            forma[1][0] = 7; forma[1][1] = 7; forma[1][2] = 7;
            break;
    }
}

void Pieza::rotarHorario() {
    int temp[4][4] = {{0}};
    for (int f = 0; f < tamano; ++f) {
        for (int c = 0; c < tamano; ++c) {
            temp[c][tamano - 1 - f] = forma[f][c];
        }
    }
    for (int f = 0; f < tamano; ++f) {
        for (int c = 0; c < tamano; ++c) {
            forma[f][c] = temp[f][c];
        }
    }
}

void Pieza::rotarAntihorario() {
    int temp[4][4] = {{0}};
    for (int f = 0; f < tamano; ++f) {
        for (int c = 0; c < tamano; ++c) {
            temp[tamano - 1 - c][f] = forma[f][c];
        }
    }
    for (int f = 0; f < tamano; ++f) {
        for (int c = 0; c < tamano; ++c) {
            forma[f][c] = temp[f][c];
        }
    }
}

void Pieza::mover(int deltaFila, int deltaCol) {
    fila += deltaFila;
    col += deltaCol;
}

int Pieza::getCelda(int f, int c) const {
    if (f < 0 || f >= 4 || c < 0 || c >= 4) {
        return 0;
    }
    return forma[f][c];
}

int Pieza::getTipo() const { return tipo; }
int Pieza::getTamano() const { return tamano; }
int Pieza::getFila() const { return fila; }
int Pieza::getCol() const { return col; }

void Pieza::setPosicion(int nuevaFila, int nuevaCol) {
    fila = nuevaFila;
    col = nuevaCol;
}
