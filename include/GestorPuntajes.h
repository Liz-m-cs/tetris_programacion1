#ifndef GESTOR_PUNTAJES_H
#define GESTOR_PUNTAJES_H

#include <string>
#include <vector>

using namespace std;

struct RegistroPuntaje {
    string nombre;
    int puntos;
    int lineas;
};

class GestorPuntajes {
private:
    vector<RegistroPuntaje> registros;
    string rutaArchivo;
    static const int MAX_REGISTROS = 5;

    void ordenarDescendente();

public:
    GestorPuntajes(const string& archivo = "puntajes.txt");

    void cargar();
    void guardar() const;
    void agregarPuntaje(const string& nombre, int puntos, int lineas);

    int buscarMejorPuntajeDe(const string& nombre) const;
    const vector<RegistroPuntaje>& getRegistros() const;
};

#endif
