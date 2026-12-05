#ifndef PIEZA_H
#define PIEZA_H

class Pieza {
private:
    int forma[4][4];
    int tipo;
    int tamano;
    int fila;
    int col;

    void inicializarForma();

public:
    Pieza(int tipo = 1, int filaInicial = 0, int colInicial = 3);

    void rotarHorario();
    void rotarAntihorario();
    void mover(int deltaFila, int deltaCol);

    int getCelda(int f, int c) const;
    int getTipo() const;
    int getTamano() const;
    int getFila() const;
    int getCol() const;

    void setPosicion(int nuevaFila, int nuevaCol);
};

#endif
