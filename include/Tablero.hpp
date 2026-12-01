#ifndef TABLERO_HPP
#define TABLERO_HPP

#include <array>
#include <cstdint>
#include <string>
#include <vector>

using namespace std;

// Direcciones en las que se puede mover el espacio vacio.
enum class Direccion {
    Arriba = 0,
    Abajo,
    Izquierda,
    Derecha,
    Ninguna
};

// Representa el estado de un tablero 3x3 del 8-puzzle.
// El valor 0 representa el espacio vacio.
class Tablero {
private:
    array<int, 9> celdas;
    int filaVacio;
    int colVacio;

    void localizarVacio();

public:
    Tablero();
    explicit Tablero(const array<int, 9>& configuracion);

    static Tablero crearMetaClasica();
    static Tablero crearMetaEspiral();
    static Tablero crearAleatorioResoluble(const Tablero& meta);

    int obtenerValor(int fila, int col) const;
    void establecerValor(int fila, int col, int valor);

    // Regresa la fila donde esta el espacio vacio.
    int obtenerFilaVacio() const { return filaVacio; }

    // Regresa la columna donde esta el espacio vacio.
    int obtenerColVacio() const { return colVacio; }

    // Regresa las 9 celdas del tablero sin permitir modificarlas.
    const array<int, 9>& obtenerCeldas() const { return celdas; }

    // Busca la posicion (fila, col) de una ficha concreta.
    void buscarFicha(int valor, int& fila, int& col) const;

    // Verifica si una ficha en (fila, col) es adyacente al espacio vacio.
    bool puedeMoverFicha(int fila, int col) const;

    // Desliza la ficha en (fila, col) hacia el espacio vacio si es adyacente.
    bool moverFicha(int fila, int col);

    // Mueve el espacio vacio en la direccion indicada si no sale del tablero.
    bool moverEspacio(Direccion dir);

    // Intercambia dos posiciones cualesquiera (util en el editor del modo inteligente).
    void intercambiar(int f1, int c1, int f2, int c2);

    // Comprueba si el tablero actual tiene solucion respecto a la meta dada.
    bool esResolubleHacia(const Tablero& meta) const;

    // Verifica que contenga exactamente los numeros del 0 al 8 sin repetir.
    bool esValido() const;

    // Convierte el tablero a un entero unico para usarlo como clave en la tabla hash.
    uint64_t obtenerClave() const;

    bool operator==(const Tablero& otro) const;
    bool operator!=(const Tablero& otro) const;
};

#endif
