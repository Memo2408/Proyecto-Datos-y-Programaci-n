#include "GestorPuntuaciones.hpp"
#include "MinHeap.hpp"
#include <fstream>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <filesystem>

// Constructor: guarda la ruta del archivo y carga las puntuaciones que ya existan.
GestorPuntuaciones::GestorPuntuaciones(const string& archivo)
    : rutaArchivo(archivo), tablaJugadores(53) {
    cargar();
}

// Regresa la fecha y hora actuales con el formato AAAA-MM-DD HH:MM.
string GestorPuntuaciones::obtenerFechaActual() {
    time_t ahora = time(nullptr);
    tm* tiempoLocal = localtime(&ahora);
    char buffer[20];
    if (tiempoLocal != nullptr) {
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", tiempoLocal);
        return string(buffer);
    }
    return "2026-01-01 00:00";
}

// Quita del alias los caracteres que romperian el archivo ('|' y saltos de linea) y los espacios de las orillas.
string GestorPuntuaciones::limpiarAlias(const string& alias) {
    string limpio;
    for (char c : alias) {
        if (c != '|' && c != '\n' && c != '\r') {
            limpio.push_back(c);
        }
    }
    // Quitamos espacios al inicio y al final.
    size_t inicio = limpio.find_first_not_of(' ');
    if (inicio == string::npos) return "Invitado";
    size_t fin = limpio.find_last_not_of(' ');
    return limpio.substr(inicio, fin - inicio + 1);
}

// Lee el archivo linea por linea (alias|puntos|fecha) y acumula los puntos de cada alias en la tabla hash.
void GestorPuntuaciones::cargar() {
    tablaJugadores.clear();
    ifstream entrada(rutaArchivo);
    if (!entrada.is_open()) return;

    string linea;
    while (getline(entrada, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string alias, puntosStr, fecha;

        if (getline(ss, alias, '|') &&
            getline(ss, puntosStr, '|') &&
            getline(ss, fecha)) {
            try {
                int puntos = stoi(puntosStr);
                string aliasLimpio = limpiarAlias(alias);
                RegistroJugador* existente = tablaJugadores.buscar(aliasLimpio);
                if (existente != nullptr) {
                    existente->puntuacion += puntos;
                    existente->fecha = fecha;
                } else {
                    tablaJugadores.insertar(aliasLimpio, {aliasLimpio, puntos, fecha});
                }
            } catch (...) {
                // Ignora lineas corruptas sin detener la carga.
            }
        }
    }
}

// Reescribe el archivo con todos los jugadores ya ordenados de mayor a menor puntuacion.
void GestorPuntuaciones::guardar() const {
    // Si la carpeta del archivo no existe (por ejemplo data/), se crea antes de escribir.
    error_code errorCarpeta;
    filesystem::path carpeta = filesystem::path(rutaArchivo).parent_path();
    if (!carpeta.empty()) {
        filesystem::create_directories(carpeta, errorCarpeta);
    }

    ofstream salida(rutaArchivo, ios::trunc);
    if (!salida.is_open()) return;

    vector<RegistroJugador> lista = obtenerReporteOrdenado();
    for (const auto& reg : lista) {
        salida << reg.alias << "|" << reg.puntuacion << "|" << reg.fecha << "\n";
    }
}

// Suma los puntos al alias (o lo da de alta si es nuevo), actualiza la fecha y guarda el archivo.
void GestorPuntuaciones::registrarPuntos(const string& alias, int puntosGanados) {
    if (puntosGanados <= 0) return;
    string aliasLimpio = limpiarAlias(alias);
    string fecha = obtenerFechaActual();

    RegistroJugador* existente = tablaJugadores.buscar(aliasLimpio);
    if (existente != nullptr) {
        existente->puntuacion += puntosGanados;
        existente->fecha = fecha;
    } else {
        tablaJugadores.insertar(aliasLimpio, {aliasLimpio, puntosGanados, fecha});
    }
    guardar();
}

// Saca todos los jugadores de la tabla hash y los ordena con HeapSort de mayor a menor puntuacion.
vector<RegistroJugador> GestorPuntuaciones::obtenerReporteOrdenado() const {
    vector<RegistroJugador> lista = tablaJugadores.obtenerValores();
    // Ordenamos de mayor a menor puntuacion usando HeapSort.
    auto compMayor = [](const RegistroJugador& a, const RegistroJugador& b) {
        if (a.puntuacion != b.puntuacion) return a.puntuacion > b.puntuacion;
        return a.alias < b.alias;
    };
    heapSort(lista, compMayor);
    return lista;
}
