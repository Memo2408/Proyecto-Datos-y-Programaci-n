#include "Tablero.hpp"
#include <algorithm>
#include <cmath>
#include <random>

// Constructor por defecto: deja el tablero ordenado con el vacio en la esquina inferior derecha.
Tablero::Tablero() : celdas{1, 2, 3, 4, 5, 6, 7, 8, 0}, filaVacio(2), colVacio(2) {}

// Constructor que recibe las 9 celdas y ubica donde quedo el espacio vacio.
Tablero::Tablero(const array<int, 9>& configuracion) : celdas(configuracion) {
    localizarVacio();
}

// Recorre las celdas para guardar la fila y la columna del espacio vacio (valor 0).
void Tablero::localizarVacio() {
    filaVacio = 0;
    colVacio = 0;
    for (int i = 0; i < 9; ++i) {
        if (celdas[i] == 0) {
            filaVacio = i / 3;
            colVacio = i % 3;
            return;
        }
    }
}

// Regresa la meta clasica: 1 2 3 / 4 5 6 / 7 8 _.
Tablero Tablero::crearMetaClasica() {
    return Tablero({1, 2, 3, 4, 5, 6, 7, 8, 0});
}

// Regresa la meta en espiral: 1 2 3 / 8 _ 4 / 7 6 5.
Tablero Tablero::crearMetaEspiral() {
    return Tablero({1, 2, 3, 8, 0, 4, 7, 6, 5});
}

// Revuelve las fichas de la meta hasta obtener un tablero distinto a ella que si tenga solucion.
Tablero Tablero::crearAleatorioResoluble(const Tablero& meta) {
    static mt19937 rng(random_device{}());
    array<int, 9> arr = meta.obtenerCeldas();

    // Mezclamos hasta obtener un tablero resoluble y distinto a la meta.
    do {
        shuffle(arr.begin(), arr.end(), rng);
        Tablero candidato(arr);
        if (candidato != meta && candidato.esResolubleHacia(meta)) {
            return candidato;
        }
    } while (true);
}

// Regresa la ficha que hay en (fila, col), o -1 si la posicion esta fuera del tablero.
int Tablero::obtenerValor(int fila, int col) const {
    if (fila < 0 || fila >= 3 || col < 0 || col >= 3) return -1;
    return celdas[fila * 3 + col];
}

// Escribe una ficha en (fila, col); si se escribe un 0 se actualiza la posicion del vacio.
void Tablero::establecerValor(int fila, int col, int valor) {
    if (fila < 0 || fila >= 3 || col < 0 || col >= 3) return;
    celdas[fila * 3 + col] = valor;
    if (valor == 0) {
        filaVacio = fila;
        colVacio = col;
    }
}

// Busca en que fila y columna esta la ficha indicada; deja -1, -1 si no la encuentra.
void Tablero::buscarFicha(int valor, int& fila, int& col) const {
    for (int i = 0; i < 9; ++i) {
        if (celdas[i] == valor) {
            fila = i / 3;
            col = i % 3;
            return;
        }
    }
    fila = -1;
    col = -1;
}

// Una ficha se puede mover si esta a distancia 1 del vacio (arriba, abajo, izquierda o derecha).
bool Tablero::puedeMoverFicha(int fila, int col) const {
    if (fila < 0 || fila >= 3 || col < 0 || col >= 3) return false;
    int dist = abs(fila - filaVacio) + abs(col - colVacio);
    return dist == 1;
}

// Intercambia la ficha con el vacio si es un movimiento legal y regresa si se pudo mover.
bool Tablero::moverFicha(int fila, int col) {
    if (!puedeMoverFicha(fila, col)) return false;
    int idxFicha = fila * 3 + col;
    int idxVacio = filaVacio * 3 + colVacio;
    swap(celdas[idxFicha], celdas[idxVacio]);
    filaVacio = fila;
    colVacio = col;
    return true;
}

// Calcula la casilla vecina en la direccion dada y mueve esa ficha hacia el vacio.
bool Tablero::moverEspacio(Direccion dir) {
    int nf = filaVacio;
    int nc = colVacio;
    switch (dir) {
        case Direccion::Arriba:    nf--; break;
        case Direccion::Abajo:     nf++; break;
        case Direccion::Izquierda: nc--; break;
        case Direccion::Derecha:   nc++; break;
        default: return false;
    }
    return moverFicha(nf, nc);
}

// Intercambia el contenido de dos casillas validas y vuelve a ubicar el vacio.
void Tablero::intercambiar(int f1, int c1, int f2, int c2) {
    if (f1 < 0 || f1 >= 3 || c1 < 0 || c1 >= 3) return;
    if (f2 < 0 || f2 >= 3 || c2 < 0 || c2 >= 3) return;
    swap(celdas[f1 * 3 + c1], celdas[f2 * 3 + c2]);
    localizarVacio();
}

// Cuenta las inversiones respecto al orden de la meta: si el numero es par, el tablero tiene solucion.
bool Tablero::esResolubleHacia(const Tablero& meta) const {
    if (!esValido() || !meta.esValido()) return false;

    // Mapeamos cada ficha (1..8) a su orden de aparicion en la meta.
    array<int, 9> ordenMeta{};
    int pos = 0;
    for (int val : meta.celdas) {
        if (val != 0) {
            ordenMeta[val] = pos++;
        }
    }

    vector<int> secuencia;
    secuencia.reserve(8);
    for (int val : celdas) {
        if (val != 0) {
            secuencia.push_back(ordenMeta[val]);
        }
    }

    int inversiones = 0;
    for (size_t i = 0; i < secuencia.size(); ++i) {
        for (size_t j = i + 1; j < secuencia.size(); ++j) {
            if (secuencia[i] > secuencia[j]) {
                ++inversiones;
            }
        }
    }
    return (inversiones % 2) == 0;
}

// Revisa que cada numero del 0 al 8 aparezca una sola vez.
bool Tablero::esValido() const {
    array<bool, 9> visto{};
    for (int val : celdas) {
        if (val < 0 || val > 8 || visto[val]) return false;
        visto[val] = true;
    }
    return true;
}

// Junta las 9 celdas como digitos de un solo numero (por ejemplo 123456780).
uint64_t Tablero::obtenerClave() const {
    uint64_t clave = 0;
    for (int val : celdas) {
        clave = clave * 10 + static_cast<uint64_t>(val);
    }
    return clave;
}

// Dos tableros son iguales si tienen las mismas fichas en las mismas casillas.
bool Tablero::operator==(const Tablero& otro) const {
    return celdas == otro.celdas;
}

// Dos tableros son diferentes si alguna casilla no coincide.
bool Tablero::operator!=(const Tablero& otro) const {
    return !(*this == otro);
}
