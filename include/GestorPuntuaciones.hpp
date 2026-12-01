#ifndef GESTOR_PUNTUACIONES_HPP
#define GESTOR_PUNTUACIONES_HPP

#include "TablaHash.hpp"
#include <string>
#include <vector>

using namespace std;

// Datos que se guardan de cada jugador en el archivo de puntuaciones.
struct RegistroJugador {
    string alias;
    int puntuacion = 0;
    string fecha;
};

// Administra los puntajes de los jugadores usando TablaHash para acumular por alias
// y HeapSort para generar el reporte ordenado de mayor a menor.
class GestorPuntuaciones {
private:
    string rutaArchivo;
    TablaHash<string, RegistroJugador> tablaJugadores;

    static string obtenerFechaActual();
    static string limpiarAlias(const string& alias);

public:
    explicit GestorPuntuaciones(const string& archivo = "data/puntuaciones.txt");

    void cargar();
    void guardar() const;

    // Acumula puntos al jugador (si ya existe suma, si no lo registra) y guarda.
    void registrarPuntos(const string& alias, int puntosGanados);

    // Devuelve los registros ordenados de mayor a menor puntuacion.
    vector<RegistroJugador> obtenerReporteOrdenado() const;
};

#endif
