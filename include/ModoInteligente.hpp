#ifndef MODO_INTELIGENTE_HPP
#define MODO_INTELIGENTE_HPP

#include "ModoJuego.hpp"
#include "Tablero.hpp"
#include "Heuristica.hpp"
#include "SolucionadorAStar.hpp"
#include "GestorRecursos.hpp"
#include "ComponentesUI.hpp"
#include <string>

using namespace std;

// Modo automatico: deja elegir inicio y meta, y luego muestra la solucion paso a paso.
class ModoInteligente : public ModoJuego {
private:
    // Configuracion = se eligen inicio y meta; Reproduccion = se muestra la traza de A*.
    enum class Fase {
        Configuracion,
        Reproduccion
    };

    Fase fase = Fase::Configuracion;
    Tablero tableroInicio;
    Tablero tableroMeta;
    HeuristicaManhattan heuristica;
    SolucionadorAStar solucionador;
    ResultadoAStar resultado;

    GestorRecursos& recursos;

    int selInicioF = -1, selInicioC = -1;
    int selMetaF = -1, selMetaC = -1;

    size_t pasoActual = 0;
    bool reproduciendo = false;
    float temporizadorPaso = 0.0f;
    float intervaloPaso = 0.65f;

    bool volverMenu = false;
    string mensajeEstado;

    BotonUI btnInicioAleatorio;
    BotonUI btnMetaClasica;
    BotonUI btnMetaEspiral;
    BotonUI btnResolver;
    BotonUI btnVolver;

    BotonUI btnPlayPausa;
    BotonUI btnPasoAnt;
    BotonUI btnPasoSig;
    BotonUI btnReiniciarTraza;
    BotonUI btnEditar;

    void inicializarBotones();
    void ejecutarAStar();

public:
    explicit ModoInteligente(GestorRecursos& rec);

    void reiniciar() override;
    void actualizar(float dt) override;
    void dibujar() override;

    // Regresa el nombre de este modo.
    string obtenerNombre() const override { return "Modo Inteligente (A*)"; }

    // Indica si se presiono "Volver al Menu".
    bool debeVolverAlMenu() const override { return volverMenu; }
};

#endif
