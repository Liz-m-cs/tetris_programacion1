#include <cassert>
#include <iostream>
#include <cstdio>
#include "../include/Pieza.h"
#include "../include/Tablero.h"
#include "../include/GestorPuntajes.h"
#include "../include/Juego.h"

int main() {
    // 1. Prueba de Pieza y rotacion matricial
    Pieza t(3, 0, 3);
    assert(t.getCelda(0, 1) == 3);
    t.rotarHorario();
    assert(t.getCelda(1, 2) == 3);

    // 2. Prueba de Tablero: colision, fijacion y limpieza recursiva de lineas
    Tablero tablero;
    // Llenamos las filas 18 y 19 con piezas O (tipo 2, 2x2) en las 5 columnas dobles
    for (int col = 0; col < Tablero::COLUMNAS; col += 2) {
        Pieza bloqueO(2, Tablero::FILAS - 2, col);
        assert(tablero.esPosicionValida(bloqueO));
        tablero.fijarPieza(bloqueO);
    }
    int limpiadas = tablero.limpiarLineas();
    assert(limpiadas == 2);
    assert(tablero.getCelda(Tablero::FILAS - 1, 0) == 0);

    // 3. Prueba de fila fantasma recursiva
    Pieza p(2, 0, 4);
    int filaFantasma = tablero.calcularFilaFantasma(p);
    assert(filaFantasma == Tablero::FILAS - 2);

    // 4. Prueba de GestorPuntajes (ordenamiento descendente y busqueda)
    const std::string archivoPrueba = "/tmp/test_puntajes_tetris.txt";
    std::remove(archivoPrueba.c_str());
    GestorPuntajes gp(archivoPrueba);
    gp.agregarPuntaje("Ana", 400, 3);
    gp.agregarPuntaje("Luis", 1200, 8);
    gp.agregarPuntaje("Carlos", 800, 5);
    assert(gp.getRegistros().size() == 3);
    assert(gp.getRegistros()[0].nombre == "Luis");
    assert(gp.getRegistros()[1].nombre == "Carlos");
    assert(gp.buscarMejorPuntajeDe("Ana") == 400);
    assert(gp.buscarMejorPuntajeDe("Inexistente") == -1);
    std::remove(archivoPrueba.c_str());

    // 5. Prueba de Juego (movimiento y caida rapida)
    Juego juego("/tmp/test_juego_puntajes.txt");
    assert(juego.getEstado() == EstadoJuego::JUGANDO);
    juego.caidaRapida();
    assert(juego.getPuntaje() > 0);
    std::remove("/tmp/test_juego_puntajes.txt");

    std::cout << "Todas las pruebas unitarias de logica pasaron correctamente.\n";
    return 0;
}
