#include "Heuristica.hpp"
#include <cmath>

// Calcula la suma de distancias Manhattan de las fichas 1..8 hacia la meta.
int HeuristicaManhattan::calcular(const Tablero& actual, const Tablero& meta) const {
    int suma = 0;
    for (int f = 0; f < 3; ++f) {
        for (int c = 0; c < 3; ++c) {
            int ficha = actual.obtenerValor(f, c);
            if (ficha != 0) {
                int fMeta = 0, cMeta = 0;
                meta.buscarFicha(ficha, fMeta, cMeta);
                suma += abs(f - fMeta) + abs(c - cMeta);
            }
        }
    }
    return suma;
}
