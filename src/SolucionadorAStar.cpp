#include "SolucionadorAStar.hpp"
#include "MinHeap.hpp"
#include "TablaHash.hpp"
#include <stack>

// Algoritmo A*: saca de la cola de prioridad el nodo con menor f = g + h, genera sus
// sucesores (los 4 movimientos del vacio) y repite hasta llegar a la meta o al limite de nodos.
ResultadoAStar SolucionadorAStar::resolver(const Tablero& inicio,
                                           const Tablero& meta,
                                           const Heuristica& heuristica,
                                           int maxNodos) const {
    ResultadoAStar resultado;

    if (!inicio.esResolubleHacia(meta)) {
        resultado.resuelto = false;
        resultado.esResoluble = false;
        resultado.mensaje = "La configuracion no tiene solucion hacia la meta elegida.";
        return resultado;
    }

    vector<NodoAStar> arbol;
    arbol.reserve(4096);

    MinHeap<EntradaCola> abiertos;
    TablaHash<uint64_t, int> mejorG(4099);

    int hInicial = heuristica.calcular(inicio, meta);
    arbol.push_back({inicio, 0, hInicial, hInicial, -1, 0, -1, -1});
    abiertos.push({0, hInicial, hInicial});
    mejorG.insertar(inicio.obtenerClave(), 0);

    const Direccion dirs[4] = {
        Direccion::Arriba, Direccion::Abajo, Direccion::Izquierda, Direccion::Derecha
    };

    int indiceMeta = -1;
    int mejorIndiceParcial = 0;

    while (!abiertos.empty()) {
        EntradaCola actual = abiertos.pop();
        // Se copia el nodo porque el vector arbol puede crecer (y moverse en memoria) al agregar sucesores.
        const NodoAStar nodoActual = arbol[actual.indiceNodo];

        // Si ya encontramos un camino mas corto a este estado, ignoramos esta entrada vieja.
        int* gRegistrado = mejorG.buscar(nodoActual.estado.obtenerClave());
        if (gRegistrado != nullptr && nodoActual.g > *gRegistrado) {
            continue;
        }

        ++resultado.nodosExplorados;

        if (nodoActual.h < arbol[mejorIndiceParcial].h ||
            (nodoActual.h == arbol[mejorIndiceParcial].h && nodoActual.f < arbol[mejorIndiceParcial].f)) {
            mejorIndiceParcial = actual.indiceNodo;
        }

        if (nodoActual.estado == meta) {
            indiceMeta = actual.indiceNodo;
            break;
        }

        if (resultado.nodosExplorados >= maxNodos) {
            break;
        }

        // Expansion de sucesores con los 4 movimientos legales.
        for (Direccion d : dirs) {
            Tablero siguiente = nodoActual.estado;
            int filaVacio = siguiente.obtenerFilaVacio();
            int colVacio = siguiente.obtenerColVacio();

            if (!siguiente.moverEspacio(d)) {
                continue;
            }

            // La ficha que se movio ahora esta donde estaba el vacio.
            int fichaMovida = siguiente.obtenerValor(filaVacio, colVacio);
            // Y su posicion antes del movimiento es donde quedo el nuevo vacio.
            int filaOrigen = siguiente.obtenerFilaVacio();
            int colOrigen = siguiente.obtenerColVacio();

            int nuevoG = nodoActual.g + 1;
            uint64_t clave = siguiente.obtenerClave();

            int* gPrevio = mejorG.buscar(clave);
            if (gPrevio != nullptr && nuevoG >= *gPrevio) {
                continue;
            }

            mejorG.insertar(clave, nuevoG);
            int nuevoH = heuristica.calcular(siguiente, meta);
            int nuevoF = nuevoG + nuevoH;

            int nuevoIdx = static_cast<int>(arbol.size());
            arbol.push_back({
                siguiente, nuevoG, nuevoH, nuevoF,
                actual.indiceNodo, fichaMovida, filaOrigen, colOrigen
            });
            abiertos.push({nuevoIdx, nuevoF, nuevoH});
        }
    }

    int objetivo = (indiceMeta != -1) ? indiceMeta : mejorIndiceParcial;
    resultado.resuelto = (indiceMeta != -1);

    // Reconstruimos la ruta usando una pila desde el nodo objetivo hasta la raiz.
    stack<PasoSolucion> pila;
    int cursor = objetivo;
    while (cursor != -1) {
        const NodoAStar& n = arbol[cursor];
        pila.push({n.estado, n.g, n.h, n.f, n.fichaMovida, n.filaMovida, n.colMovida});
        cursor = n.indicePadre;
    }

    while (!pila.empty()) {
        resultado.pasos.push_back(pila.top());
        pila.pop();
    }

    if (resultado.resuelto) {
        resultado.mensaje = "Solucion optima encontrada.";
    } else {
        resultado.mensaje = "Limite de nodos alcanzado; mostrando mejor aproximacion.";
    }

    return resultado;
}

// Corre A* desde el tablero actual y regresa la ficha del primer movimiento de la ruta encontrada.
bool SolucionadorAStar::sugerirMovimiento(const Tablero& actual,
                                          const Tablero& meta,
                                          const Heuristica& heuristica,
                                          int& outFila,
                                          int& outCol,
                                          int maxNodos) const {
    if (actual == meta) return false;
    ResultadoAStar res = resolver(actual, meta, heuristica, maxNodos);
    if (res.pasos.size() < 2) return false;

    // El paso 0 es el estado actual; el paso 1 es la jugada recomendada.
    outFila = res.pasos[1].filaMovida;
    outCol = res.pasos[1].colMovida;
    return true;
}
