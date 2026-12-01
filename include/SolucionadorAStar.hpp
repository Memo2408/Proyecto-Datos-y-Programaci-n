#ifndef SOLUCIONADOR_ASTAR_HPP
#define SOLUCIONADOR_ASTAR_HPP

#include "Tablero.hpp"
#include "Heuristica.hpp"
#include <vector>
#include <string>

using namespace std;

// Nodo del arbol de busqueda generado por A*.
struct NodoAStar {
    Tablero estado;
    int g;               // Costo real desde el inicio (movimientos hechos)
    int h;               // Heuristica estimada hasta la meta
    int f;               // Costo total f = g + h
    int indicePadre;     // Indice del nodo padre en el arbol (-1 si es raiz)
    int fichaMovida;     // Numero de ficha que se deslizo para llegar aqui
    int filaMovida;
    int colMovida;
};

// Paso individual de la traza de solucion para visualizarlo en pantalla.
struct PasoSolucion {
    Tablero tablero;
    int g;
    int h;
    int f;
    int fichaMovida;
    int filaMovida;
    int colMovida;
};

// Lo que regresa A*: si encontro la meta, la traza de pasos y cuantos nodos reviso.
struct ResultadoAStar {
    bool resuelto = false;
    bool esResoluble = true;
    int nodosExplorados = 0;
    vector<PasoSolucion> pasos;
    string mensaje;
};

// Elemento ligero para insertar en la cola de prioridad.
struct EntradaCola {
    int indiceNodo;
    int f;
    int h;

    // Tiene mas prioridad la entrada con menor f; si empatan, la de menor h.
    bool operator<(const EntradaCola& otra) const {
        if (f != otra.f) return f < otra.f;
        return h < otra.h; // Desempate favoreciendo menor heuristica
    }
};

// Implementa el algoritmo A* usando MinHeap y TablaHash.
class SolucionadorAStar {
public:
    // Busca el camino mas corto de "inicio" a "meta"; maxNodos controla el tamano del arbol.
    ResultadoAStar resolver(const Tablero& inicio,
                            const Tablero& meta,
                            const Heuristica& heuristica,
                            int maxNodos = 200000) const;

    // Devuelve la posicion (fila, col) de la ficha sugerida para el siguiente movimiento.
    bool sugerirMovimiento(const Tablero& actual,
                           const Tablero& meta,
                           const Heuristica& heuristica,
                           int& outFila,
                           int& outCol,
                           int maxNodos = 60000) const;
};

#endif
