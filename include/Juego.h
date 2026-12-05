#ifndef JUEGO_H
#define JUEGO_H

#include "Tablero.h"
#include "Pieza.h"
#include "GestorPuntajes.h"
#include <string>

using namespace std;

enum class EstadoJuego {
    JUGANDO,
    PAUSA,
    GAME_OVER
};

class Juego {
private:
    Tablero tablero;
    Pieza piezaActual;
    Pieza siguientePieza;
    GestorPuntajes gestorPuntajes;

    EstadoJuego estado;
    int puntaje;
    int lineasTotales;
    int nivel;
    float tiempoAcumulado;
    float intervaloCaida;

    int generarTipoAleatorio();
    void generarNuevaPieza();
    void fijarYProcesar();
    int calcularPuntosPorLineas(int lineas) const;
    void actualizarVelocidad();

public:
    Juego(const string& archivoPuntajes = "puntajes.txt");

    void reiniciar();
    void actualizar(float deltaTiempo);

    bool moverIzquierda();
    bool moverDerecha();
    bool moverAbajo();
    bool rotar();
    void caidaRapida();
    void alternarPausa();

    const Tablero& getTablero() const;
    const Pieza& getPiezaActual() const;
    const Pieza& getSiguientePieza() const;
    const GestorPuntajes& getGestorPuntajes() const;
    EstadoJuego getEstado() const;
    int getPuntaje() const;
    int getLineasTotales() const;
    int getNivel() const;
    int getFilaFantasma() const;
};

#endif
