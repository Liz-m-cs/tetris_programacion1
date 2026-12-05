#include "../include/InterfazSFML.h"
#include <string>

using namespace std;

InterfazSFML::InterfazSFML()
    : ventana(sf::VideoMode(ANCHO_VENTANA, ALTO_VENTANA), "Tetris - Programacion I", sf::Style::Titlebar | sf::Style::Close),
      fuenteCargada(false) {
    ventana.setFramerateLimit(60);
    cargarFuente();
}

void InterfazSFML::cargarFuente() {
    const char* rutas[] = {
        "assets/arial.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/consola.ttf"
    };
    for (const char* ruta : rutas) {
        if (fuente.loadFromFile(ruta)) {
            fuenteCargada = true;
            return;
        }
    }
}

sf::Color InterfazSFML::obtenerColorPieza(int tipo) const {
    switch (tipo) {
        case 1: return sf::Color(0, 229, 255);   // I - Cian
        case 2: return sf::Color(255, 213, 0);   // O - Amarillo
        case 3: return sf::Color(170, 0, 255);   // T - Morado
        case 4: return sf::Color(0, 230, 118);   // S - Verde
        case 5: return sf::Color(255, 59, 48);   // Z - Rojo
        case 6: return sf::Color(41, 121, 255);  // J - Azul
        case 7: return sf::Color(255, 145, 0);   // L - Naranja
        default: return sf::Color(35, 42, 62);   // Vacio
    }
}

void InterfazSFML::procesarEventos() {
    sf::Event evento;
    while (ventana.pollEvent(evento)) {
        if (evento.type == sf::Event::Closed) {
            ventana.close();
        } else if (evento.type == sf::Event::KeyPressed) {
            switch (evento.key.code) {
                case sf::Keyboard::Left:
                case sf::Keyboard::A:
                    juego.moverIzquierda();
                    break;
                case sf::Keyboard::Right:
                case sf::Keyboard::D:
                    juego.moverDerecha();
                    break;
                case sf::Keyboard::Down:
                case sf::Keyboard::S:
                    juego.moverAbajo();
                    break;
                case sf::Keyboard::Up:
                case sf::Keyboard::W:
                    juego.rotar();
                    break;
                case sf::Keyboard::Space:
                    juego.caidaRapida();
                    break;
                case sf::Keyboard::P:
                    juego.alternarPausa();
                    break;
                case sf::Keyboard::R:
                    juego.reiniciar();
                    break;
                case sf::Keyboard::Escape:
                    ventana.close();
                    break;
                default:
                    break;
            }
        }
    }
}

void InterfazSFML::dibujarTablero() {
    sf::RectangleShape fondoTablero(sf::Vector2f(Tablero::COLUMNAS * TAM_CELDA, Tablero::FILAS * TAM_CELDA));
    fondoTablero.setPosition(MARGEN_X, MARGEN_Y);
    fondoTablero.setFillColor(sf::Color(20, 25, 38));
    fondoTablero.setOutlineThickness(2.0f);
    fondoTablero.setOutlineColor(sf::Color(70, 85, 120));
    ventana.draw(fondoTablero);

    const Tablero& tablero = juego.getTablero();
    sf::RectangleShape celda(sf::Vector2f(TAM_CELDA - 2, TAM_CELDA - 2));

    for (int f = 0; f < Tablero::FILAS; ++f) {
        for (int c = 0; c < Tablero::COLUMNAS; ++c) {
            int valor = tablero.getCelda(f, c);
            celda.setPosition(MARGEN_X + c * TAM_CELDA + 1, MARGEN_Y + f * TAM_CELDA + 1);
            if (valor == 0) {
                celda.setFillColor(sf::Color(26, 32, 48));
            } else {
                celda.setFillColor(obtenerColorPieza(valor));
            }
            ventana.draw(celda);
        }
    }
}

void InterfazSFML::dibujarPiezaFantasma() {
    if (juego.getEstado() != EstadoJuego::JUGANDO) return;

    const Pieza& pieza = juego.getPiezaActual();
    int filaFantasma = juego.getFilaFantasma();
    int tam = pieza.getTamano();

    sf::RectangleShape celda(sf::Vector2f(TAM_CELDA - 2, TAM_CELDA - 2));
    sf::Color colorBase = obtenerColorPieza(pieza.getTipo());
    celda.setFillColor(sf::Color(colorBase.r, colorBase.g, colorBase.b, 45));
    celda.setOutlineThickness(1.0f);
    celda.setOutlineColor(sf::Color(colorBase.r, colorBase.g, colorBase.b, 140));

    for (int f = 0; f < tam; ++f) {
        for (int c = 0; c < tam; ++c) {
            if (pieza.getCelda(f, c) != 0) {
                int filaTab = filaFantasma + f;
                int colTab = pieza.getCol() + c;
                if (filaTab >= 0) {
                    celda.setPosition(MARGEN_X + colTab * TAM_CELDA + 1, MARGEN_Y + filaTab * TAM_CELDA + 1);
                    ventana.draw(celda);
                }
            }
        }
    }
}

void InterfazSFML::dibujarPiezaActual() {
    if (juego.getEstado() == EstadoJuego::GAME_OVER) return;

    const Pieza& pieza = juego.getPiezaActual();
    int tam = pieza.getTamano();

    sf::RectangleShape celda(sf::Vector2f(TAM_CELDA - 2, TAM_CELDA - 2));
    celda.setFillColor(obtenerColorPieza(pieza.getTipo()));

    for (int f = 0; f < tam; ++f) {
        for (int c = 0; c < tam; ++c) {
            if (pieza.getCelda(f, c) != 0) {
                int filaTab = pieza.getFila() + f;
                int colTab = pieza.getCol() + c;
                if (filaTab >= 0) {
                    celda.setPosition(MARGEN_X + colTab * TAM_CELDA + 1, MARGEN_Y + filaTab * TAM_CELDA + 1);
                    ventana.draw(celda);
                }
            }
        }
    }
}

void InterfazSFML::dibujarTexto(const string& texto, float x, float y, unsigned int tamano, sf::Color color) {
    if (!fuenteCargada) return;
    sf::Text txt;
    txt.setFont(fuente);
    txt.setString(texto);
    txt.setCharacterSize(tamano);
    txt.setFillColor(color);
    txt.setPosition(x, y);
    ventana.draw(txt);
}

void InterfazSFML::dibujarPanelLateral() {
    float panelX = MARGEN_X + Tablero::COLUMNAS * TAM_CELDA + 30.0f;

    dibujarTexto("TETRIS", panelX, 30.0f, 28, sf::Color(0, 229, 255));
    dibujarTexto("SIGUIENTE PIEZA", panelX, 80.0f, 16, sf::Color(190, 200, 220));

    // Caja de vista previa
    sf::RectangleShape caja(sf::Vector2f(140, 110));
    caja.setPosition(panelX, 108.0f);
    caja.setFillColor(sf::Color(20, 25, 38));
    caja.setOutlineThickness(1.5f);
    caja.setOutlineColor(sf::Color(70, 85, 120));
    ventana.draw(caja);

    const Pieza& sig = juego.getSiguientePieza();
    int tam = sig.getTamano();
    int tamMini = 24;
    float baseX = panelX + (140 - tam * tamMini) / 2.0f;
    float baseY = 108.0f + (110 - tam * tamMini) / 2.0f;

    sf::RectangleShape miniCelda(sf::Vector2f(tamMini - 2, tamMini - 2));
    miniCelda.setFillColor(obtenerColorPieza(sig.getTipo()));
    for (int f = 0; f < tam; ++f) {
        for (int c = 0; c < tam; ++c) {
            if (sig.getCelda(f, c) != 0) {
                miniCelda.setPosition(baseX + c * tamMini + 1, baseY + f * tamMini + 1);
                ventana.draw(miniCelda);
            }
        }
    }

    // Estadisticas
    dibujarTexto("PUNTAJE: " + to_string(juego.getPuntaje()), panelX, 240.0f, 18, sf::Color::White);
    dibujarTexto("NIVEL:   " + to_string(juego.getNivel()), panelX, 270.0f, 18, sf::Color::White);
    dibujarTexto("LINEAS:  " + to_string(juego.getLineasTotales()), panelX, 300.0f, 18, sf::Color::White);

    // Top 5 puntajes
    dibujarTexto("TOP 5 PUNTAJES", panelX, 350.0f, 16, sf::Color(255, 213, 0));
    const auto& registros = juego.getGestorPuntajes().getRegistros();
    if (registros.empty()) {
        dibujarTexto("Sin registros aun", panelX, 378.0f, 14, sf::Color(140, 150, 170));
    } else {
        for (size_t i = 0; i < registros.size(); ++i) {
            string filaTxt = to_string(i + 1) + ". " + registros[i].nombre + " - " + to_string(registros[i].puntos);
            dibujarTexto(filaTxt, panelX, 378.0f + i * 22.0f, 14, sf::Color(210, 220, 235));
        }
    }

    // Controles
    dibujarTexto("CONTROLES", panelX, 505.0f, 15, sf::Color(190, 200, 220));
    dibujarTexto("Flechas / WASD: Mover", panelX, 530.0f, 13, sf::Color(150, 165, 190));
    dibujarTexto("Arriba / W: Rotar", panelX, 550.0f, 13, sf::Color(150, 165, 190));
    dibujarTexto("Espacio: Caida rapida", panelX, 570.0f, 13, sf::Color(150, 165, 190));
    dibujarTexto("P: Pausa | R: Reiniciar", panelX, 590.0f, 13, sf::Color(150, 165, 190));
}

void InterfazSFML::dibujarSuperposicionEstado() {
    if (juego.getEstado() == EstadoJuego::JUGANDO) return;

    sf::RectangleShape velo(sf::Vector2f(Tablero::COLUMNAS * TAM_CELDA, Tablero::FILAS * TAM_CELDA));
    velo.setPosition(MARGEN_X, MARGEN_Y);
    velo.setFillColor(sf::Color(10, 14, 22, 190));
    ventana.draw(velo);

    if (juego.getEstado() == EstadoJuego::PAUSA) {
        dibujarTexto("PAUSA", MARGEN_X + 95.0f, MARGEN_Y + 250.0f, 32, sf::Color(255, 213, 0));
        dibujarTexto("Presiona P para continuar", MARGEN_X + 45.0f, MARGEN_Y + 300.0f, 16, sf::Color::White);
    } else if (juego.getEstado() == EstadoJuego::GAME_OVER) {
        dibujarTexto("GAME OVER", MARGEN_X + 55.0f, MARGEN_Y + 240.0f, 32, sf::Color(255, 59, 48));
        dibujarTexto("Puntaje final: " + to_string(juego.getPuntaje()), MARGEN_X + 65.0f, MARGEN_Y + 290.0f, 18, sf::Color::White);
        dibujarTexto("Presiona R para reiniciar", MARGEN_X + 45.0f, MARGEN_Y + 325.0f, 16, sf::Color(0, 229, 255));
    }
}

void InterfazSFML::renderizar() {
    ventana.clear(sf::Color(14, 18, 28));
    dibujarTablero();
    dibujarPiezaFantasma();
    dibujarPiezaActual();
    dibujarPanelLateral();
    dibujarSuperposicionEstado();
    ventana.display();
}

void InterfazSFML::ejecutar() {
    sf::Clock reloj;
    while (ventana.isOpen()) {
        float dt = reloj.restart().asSeconds();
        procesarEventos();
        juego.actualizar(dt);
        renderizar();
    }
}
