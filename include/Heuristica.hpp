#ifndef HEURISTICA_HPP
#define HEURISTICA_HPP

#include "Tablero.hpp"
#include <string>

using namespace std;

// Clase base abstracta para calcular la heuristica en A* (polimorfismo).
class Heuristica {
public:
    // Destructor virtual para poder borrar heuristicas derivadas desde un puntero a la base.
    virtual ~Heuristica() = default;

    // Estima cuantos movimientos faltan para llegar de "actual" a "meta" (h(n)).
    virtual int calcular(const Tablero& actual, const Tablero& meta) const = 0;

    // Regresa el nombre de la heuristica para mostrarlo en pantalla.
    virtual string obtenerNombre() const = 0;
};

// Distancia Manhattan: suma de |fila_actual - fila_meta| + |col_actual - col_meta|.
class HeuristicaManhattan : public Heuristica {
public:
    int calcular(const Tablero& actual, const Tablero& meta) const override;

    // Regresa el nombre de esta heuristica.
    string obtenerNombre() const override { return "Distancia Manhattan"; }
};

#endif
