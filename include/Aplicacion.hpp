#ifndef APLICACION_HPP
#define APLICACION_HPP

#include "GestorPuntuaciones.hpp"
#include "GestorRecursos.hpp"
#include "ModoJuego.hpp"
#include "ComponentesUI.hpp"
#include <memory>
#include <string>

using namespace std;

// Maneja la ventana principal, los menus y el cambio entre pantallas.
class Aplicacion {
private:
    // Pantallas posibles del programa.
    enum class Pantalla {
        MenuPrincipal,
        Jugando,
        Puntuaciones
    };

    const int anchoVentana = 960;
    const int altoVentana = 660;

    Pantalla pantallaActual = Pantalla::MenuPrincipal;
    GestorPuntuaciones gestorPuntos;
    GestorRecursos recursos;
    unique_ptr<ModoJuego> modoActual;

    string aliasJugador = "Jugador1";
    int nivelSeleccionado = 1;
    bool ejecutar = true;

    BotonUI btnManual;
    BotonUI btnInteligente;
    BotonUI btnPuntuaciones;
    BotonUI btnNivel;
    BotonUI btnSonido;
    BotonUI btnSalir;
    BotonUI btnVolverPuntuaciones;

    void inicializarBotones();
    void procesarEntradaAlias();
    void dibujarFondo();
    void dibujarMenu();
    void dibujarPuntuaciones();

public:
    Aplicacion();
    void correr();
};

#endif
