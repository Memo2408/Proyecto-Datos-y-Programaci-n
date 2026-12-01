#ifndef MODO_MANUAL_HPP
#define MODO_MANUAL_HPP

#include "ModoJuego.hpp"
#include "Tablero.hpp"
#include "Heuristica.hpp"
#include "SolucionadorAStar.hpp"
#include "GestorPuntuaciones.hpp"
#include "GestorRecursos.hpp"
#include "ComponentesUI.hpp"
#include <string>

using namespace std;

// Modo donde el jugador mueve las piezas a mano, puede cambiar la meta y pedir sugerencias a A*.
class ModoManual : public ModoJuego {
private:
    Tablero actual;
    Tablero meta;
    HeuristicaManhattan heuristica;
    SolucionadorAStar solucionador;

    GestorPuntuaciones& gestorPuntos;
    GestorRecursos& recursos;

    string aliasJugador;
    int nivel; // 1 = Clasico, 2 = Desafio
    int movimientos = 0;
    int limiteMovimientos = 0; // Solo se usa en Nivel 2
    int sugerenciasUsadas = 0;

    bool ganado = false;
    bool perdido = false;
    bool puntosGuardados = false;
    bool volverMenu = false;

    int filaSugerida = -1;
    int colSugerida = -1;
    int selMetaF = -1;
    int selMetaC = -1;
    string mensajeEstado;

    BotonUI btnNuevo;
    BotonUI btnSugerir;
    BotonUI btnCambiarNivel;
    BotonUI btnVolver;
    BotonUI btnMetaClasica;
    BotonUI btnMetaEspiral;

    void inicializarBotones();
    void calcularLimiteNivel2();
    void procesarVictoria();
    void cambiarMeta(const Tablero& nuevaMeta);
    string obtenerNombreMeta() const;

public:
    ModoManual(GestorPuntuaciones& gp,
               GestorRecursos& rec,
               const string& alias,
               int nivelInicial);

    void reiniciar() override;
    void actualizar(float dt) override;
    void dibujar() override;

    // Regresa el nombre de este modo.
    string obtenerNombre() const override { return "Modo Manual"; }

    // Indica si se presiono "Volver al Menu".
    bool debeVolverAlMenu() const override { return volverMenu; }
};

#endif
