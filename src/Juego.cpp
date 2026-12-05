#include "../include/Juego.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

Juego::Juego(const string& archivoPuntajes)
    : gestorPuntajes(archivoPuntajes),
      estado(EstadoJuego::JUGANDO),
      puntaje(0),
      lineasTotales(0),
      nivel(1),
      tiempoAcumulado(0.0f),
      intervaloCaida(0.75f) {
    static bool semillaInicializada = false;
    if (!semillaInicializada) {
        srand(static_cast<unsigned int>(time(nullptr)));
        semillaInicializada = true;
    }
    reiniciar();
}

int Juego::generarTipoAleatorio() {
    return (rand() % 7) + 1;
}

void Juego::reiniciar() {
    tablero.reiniciar();
    puntaje = 0;
    lineasTotales = 0;
    nivel = 1;
    tiempoAcumulado = 0.0f;
    estado = EstadoJuego::JUGANDO;
    actualizarVelocidad();

    piezaActual = Pieza(generarTipoAleatorio(), 0, 3);
    siguientePieza = Pieza(generarTipoAleatorio(), 0, 3);

    if (!tablero.esPosicionValida(piezaActual)) {
        estado = EstadoJuego::GAME_OVER;
    }
}

// Velocidad de caida segun el nivel actual
void Juego::actualizarVelocidad() {
    intervaloCaida = max(0.10f, 0.75f - (nivel - 1) * 0.06f);
}

// Regla de puntuacion segun cantidad de lineas limpiadas de golpe
int Juego::calcularPuntosPorLineas(int lineas) const {
    switch (lineas) {
        case 1: return 100 * nivel;
        case 2: return 300 * nivel;
        case 3: return 500 * nivel;
        case 4: return 800 * nivel;
        default: return 0;
    }
}

// Genera la siguiente pieza y verifica condicion de derrota (Game Over)
void Juego::generarNuevaPieza() {
    piezaActual = siguientePieza;
    piezaActual.setPosicion(0, 3);
    siguientePieza = Pieza(generarTipoAleatorio(), 0, 3);

    if (!tablero.esPosicionValida(piezaActual)) {
        estado = EstadoJuego::GAME_OVER;
        gestorPuntajes.agregarPuntaje("Jugador", puntaje, lineasTotales);
    }
}

void Juego::fijarYProcesar() {
    tablero.fijarPieza(piezaActual);
    int lineasLimpiadas = tablero.limpiarLineas();
    if (lineasLimpiadas > 0) {
        lineasTotales += lineasLimpiadas;
        puntaje += calcularPuntosPorLineas(lineasLimpiadas);
        nivel = 1 + (lineasTotales / 10);
        actualizarVelocidad();
    }
    generarNuevaPieza();
}

void Juego::actualizar(float deltaTiempo) {
    if (estado != EstadoJuego::JUGANDO) {
        return;
    }

    tiempoAcumulado += deltaTiempo;
    if (tiempoAcumulado >= intervaloCaida) {
        tiempoAcumulado = 0.0f;
        if (!moverAbajo()) {
            fijarYProcesar();
        }
    }
}

bool Juego::moverIzquierda() {
    if (estado != EstadoJuego::JUGANDO) return false;
    Pieza prueba = piezaActual;
    prueba.mover(0, -1);
    if (tablero.esPosicionValida(prueba)) {
        piezaActual = prueba;
        return true;
    }
    return false;
}

bool Juego::moverDerecha() {
    if (estado != EstadoJuego::JUGANDO) return false;
    Pieza prueba = piezaActual;
    prueba.mover(0, 1);
    if (tablero.esPosicionValida(prueba)) {
        piezaActual = prueba;
        return true;
    }
    return false;
}

bool Juego::moverAbajo() {
    if (estado != EstadoJuego::JUGANDO) return false;
    Pieza prueba = piezaActual;
    prueba.mover(1, 0);
    if (tablero.esPosicionValida(prueba)) {
        piezaActual = prueba;
        return true;
    }
    return false;
}

bool Juego::rotar() {
    if (estado != EstadoJuego::JUGANDO) return false;
    Pieza prueba = piezaActual;
    prueba.rotarHorario();

    // Intento normal y ajuste lateral basico (wall kick)
    const int desplazamientos[] = {0, -1, 1, -2, 2};
    for (int dc : desplazamientos) {
        Pieza ajustada = prueba;
        ajustada.mover(0, dc);
        if (tablero.esPosicionValida(ajustada)) {
            piezaActual = ajustada;
            return true;
        }
    }
    return false;
}

void Juego::caidaRapida() {
    if (estado != EstadoJuego::JUGANDO) return;
    int filaDestino = tablero.calcularFilaFantasma(piezaActual);
    int distancia = filaDestino - piezaActual.getFila();
    if (distancia > 0) {
        puntaje += distancia * 2;
    }
    piezaActual.setPosicion(filaDestino, piezaActual.getCol());
    fijarYProcesar();
    tiempoAcumulado = 0.0f;
}

void Juego::alternarPausa() {
    if (estado == EstadoJuego::JUGANDO) {
        estado = EstadoJuego::PAUSA;
    } else if (estado == EstadoJuego::PAUSA) {
        estado = EstadoJuego::JUGANDO;
    }
}

const Tablero& Juego::getTablero() const { return tablero; }
const Pieza& Juego::getPiezaActual() const { return piezaActual; }
const Pieza& Juego::getSiguientePieza() const { return siguientePieza; }
const GestorPuntajes& Juego::getGestorPuntajes() const { return gestorPuntajes; }
EstadoJuego Juego::getEstado() const { return estado; }
int Juego::getPuntaje() const { return puntaje; }
int Juego::getLineasTotales() const { return lineasTotales; }
int Juego::getNivel() const { return nivel; }

int Juego::getFilaFantasma() const {
    return tablero.calcularFilaFantasma(piezaActual);
}
