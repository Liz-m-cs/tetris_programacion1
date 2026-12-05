#ifndef INTERFAZ_SFML_H
#define INTERFAZ_SFML_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Juego.h"

using namespace std;

class InterfazSFML {
private:
    static const int TAM_CELDA = 30;
    static const int MARGEN_X = 30;
    static const int MARGEN_Y = 30;
    static const int ANCHO_VENTANA = 680;
    static const int ALTO_VENTANA = 660;

    sf::RenderWindow ventana;
    sf::Font fuente;
    bool fuenteCargada;
    Juego juego;

    void cargarFuente();
    sf::Color obtenerColorPieza(int tipo) const;
    void procesarEventos();
    void renderizar();
    void dibujarTablero();
    void dibujarPiezaFantasma();
    void dibujarPiezaActual();
    void dibujarPanelLateral();
    void dibujarTexto(const string& texto, float x, float y, unsigned int tamano, sf::Color color);
    void dibujarSuperposicionEstado();

public:
    InterfazSFML();
    void ejecutar();
};

#endif
