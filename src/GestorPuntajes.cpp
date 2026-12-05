#include "../include/GestorPuntajes.h"
#include <fstream>
#include <sstream>

using namespace std;

GestorPuntajes::GestorPuntajes(const string& archivo)
    : rutaArchivo(archivo) {
    cargar();
}

// Ordenamiento por insercion (Insertion Sort) de mayor a menor puntaje.
// criterio de ordenamiento en vivo en el while.
void GestorPuntajes::ordenarDescendente() {
    int n = static_cast<int>(registros.size());
    for (int i = 1; i < n; ++i) {
        RegistroPuntaje clave = registros[i];
        int j = i - 1;
        while (j >= 0 && (registros[j].puntos < clave.puntos ||
               (registros[j].puntos == clave.puntos && registros[j].lineas < clave.lineas))) {
            registros[j + 1] = registros[j];
            --j;
        }
        registros[j + 1] = clave;
    }

    if (static_cast<int>(registros.size()) > MAX_REGISTROS) {
        registros.resize(MAX_REGISTROS);
    }
}

void GestorPuntajes::cargar() {
    registros.clear();
    ifstream entrada(rutaArchivo);
    if (!entrada.is_open()) {
        return;
    }

    string linea;
    while (getline(entrada, linea)) {
        istringstream iss(linea);
        RegistroPuntaje reg;
        if (iss >> reg.nombre >> reg.puntos >> reg.lineas) {
            registros.push_back(reg);
        }
    }
    ordenarDescendente();
}

void GestorPuntajes::guardar() const {
    ofstream salida(rutaArchivo);
    if (!salida.is_open()) {
        return;
    }
    for (const auto& reg : registros) {
        salida << reg.nombre << " " << reg.puntos << " " << reg.lineas << "\n";
    }
}

void GestorPuntajes::agregarPuntaje(const string& nombre, int puntos, int lineas) {
    if (puntos <= 0) {
        return;
    }
    RegistroPuntaje nuevo{nombre, puntos, lineas};
    registros.push_back(nuevo);
    ordenarDescendente();
    guardar();
}

// Busqueda lineal por nombre de jugador
int GestorPuntajes::buscarMejorPuntajeDe(const string& nombre) const {
    for (const auto& reg : registros) {
        if (reg.nombre == nombre) {
            return reg.puntos;
        }
    }
    return -1;
}

const vector<RegistroPuntaje>& GestorPuntajes::getRegistros() const {
    return registros;
}
