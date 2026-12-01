#include "ModoManual.hpp"
#include <algorithm>
#include <cstdio>

// Constructor: recibe el gestor de puntos, los recursos, el alias y el nivel, pone la meta
// del nivel (clasica en el 1, espiral en el 2) y arma la primera partida.
ModoManual::ModoManual(GestorPuntuaciones& gp,
                       GestorRecursos& rec,
                       const string& alias,
                       int nivelInicial)
    : gestorPuntos(gp),
      recursos(rec),
      aliasJugador(alias),
      nivel(nivelInicial) {
    inicializarBotones();
    meta = (nivel == 1) ? Tablero::crearMetaClasica() : Tablero::crearMetaEspiral();
    reiniciar();
}

// Define la posicion, el texto y el color de los botones del panel derecho.
void ModoManual::inicializarBotones() {
    btnMetaClasica  = {{ 725, 284, 155, 36 }, "Meta Clasica", { 70, 90, 130, 255 }, true};
    btnMetaEspiral  = {{ 725, 328, 155, 36 }, "Meta Espiral", { 70, 90, 130, 255 }, true};
    btnNuevo        = {{ 590, 415, 290, 44 }, "Nuevo Tablero Aleatorio", TemaUI::Acento, true};
    btnSugerir      = {{ 590, 470, 290, 44 }, "Sugerir Jugada (A*)", TemaUI::Advertencia, true};
    btnCambiarNivel = {{ 590, 525, 290, 44 }, "Cambiar Nivel (1 / 2)", { 70, 90, 130, 255 }, true};
    btnVolver       = {{ 590, 580, 290, 44 }, "Volver al Menu", TemaUI::Peligro, true};
}

// En el nivel 2 el limite es la solucion optima de A* mas 15 movimientos (45 si A* no termina).
void ModoManual::calcularLimiteNivel2() {
    ResultadoAStar opt = solucionador.resolver(actual, meta, heuristica, 120000);
    if (opt.resuelto && opt.pasos.size() > 1) {
        int optimos = static_cast<int>(opt.pasos.size()) - 1;
        limiteMovimientos = optimos + 15;
    } else {
        limiteMovimientos = 45;
    }
}

// Genera un tablero aleatorio que si tenga solucion hacia la meta actual y pone los contadores en cero.
void ModoManual::reiniciar() {
    actual = Tablero::crearAleatorioResoluble(meta);

    movimientos = 0;
    sugerenciasUsadas = 0;
    ganado = false;
    perdido = false;
    puntosGuardados = false;
    volverMenu = false;
    filaSugerida = -1;
    colSugerida = -1;
    selMetaF = -1;
    selMetaC = -1;

    if (nivel == 2) {
        calcularLimiteNivel2();
        mensajeEstado = "Nivel 2: llega a la meta antes del limite.";
    } else {
        limiteMovimientos = 0;
        mensajeEstado = "Nivel 1: ordena las fichas como en la meta.";
    }
}

// Cambia la meta del juego y empieza una partida nueva con un tablero que pueda llegar a ella.
void ModoManual::cambiarMeta(const Tablero& nuevaMeta) {
    if (nuevaMeta == meta) {
        selMetaF = -1;
        selMetaC = -1;
        mensajeEstado = "Esa ya es la meta actual.";
        return;
    }
    meta = nuevaMeta;
    reiniciar();
    mensajeEstado = "Meta cambiada: tablero nuevo generado.";
}

// Regresa como se llama la meta actual para mostrarlo en el encabezado.
string ModoManual::obtenerNombreMeta() const {
    if (meta == Tablero::crearMetaClasica()) return "clasica";
    if (meta == Tablero::crearMetaEspiral()) return "espiral";
    return "personalizada";
}

// Marca la partida como ganada, calcula los puntos segun el nivel y los guarda una sola vez.
void ModoManual::procesarVictoria() {
    ganado = true;
    recursos.reproducirVictoria();

    if (!puntosGuardados) {
        int puntos = 0;
        if (nivel == 1) {
            puntos = max(100, 350 - movimientos * 3 - sugerenciasUsadas * 25);
        } else {
            int sobrantes = max(0, limiteMovimientos - movimientos);
            puntos = max(150, 550 + sobrantes * 15 - sugerenciasUsadas * 35);
        }
        gestorPuntos.registrarPuntos(aliasJugador, puntos);
        puntosGuardados = true;
        mensajeEstado = "Resuelto! +" + to_string(puntos) + " pts para " + aliasJugador;
    }
}

// Atiende los botones: nuevo tablero, cambiar de nivel o de meta, volver al menu y pedir una sugerencia a A*.
void ModoManual::actualizar(float dt) {
    (void)dt;

    if (btnNuevo.fuePresionado()) {
        recursos.reproducirClic();
        reiniciar();
        return;
    }

    if (btnCambiarNivel.fuePresionado()) {
        recursos.reproducirClic();
        nivel = (nivel == 1) ? 2 : 1;
        meta = (nivel == 1) ? Tablero::crearMetaClasica() : Tablero::crearMetaEspiral();
        reiniciar();
        return;
    }

    if (btnMetaClasica.fuePresionado()) {
        recursos.reproducirClic();
        cambiarMeta(Tablero::crearMetaClasica());
        return;
    }

    if (btnMetaEspiral.fuePresionado()) {
        recursos.reproducirClic();
        cambiarMeta(Tablero::crearMetaEspiral());
        return;
    }

    if (btnVolver.fuePresionado()) {
        recursos.reproducirClic();
        volverMenu = true;
        return;
    }

    if (btnSugerir.fuePresionado() && !ganado && !perdido) {
        int sf = -1, sc = -1;
        if (solucionador.sugerirMovimiento(actual, meta, heuristica, sf, sc)) {
            filaSugerida = sf;
            colSugerida = sc;
            ++sugerenciasUsadas;
            int ficha = actual.obtenerValor(sf, sc);
            mensajeEstado = "Sugerencia A*: mueve la ficha " + to_string(ficha);
            recursos.reproducirSugerencia();
        } else {
            mensajeEstado = "No se pudo calcular sugerencia.";
            recursos.reproducirError();
        }
        return;
    }
}

// Dibuja el tablero y mueve la ficha a la que se le dio clic; en el panel muestra estadisticas,
// la meta (se cambia intercambiando dos de sus casillas o con los botones) y los botones.
void ModoManual::dibujar() {
    // Encabezado superior
    DrawText("8-PUZZLE  |  MODO MANUAL", 45, 25, 28, TemaUI::TextoClaro);
    string sub = "Jugador: " + aliasJugador +
                      "   |   Nivel " + to_string(nivel) +
                      (nivel == 1 ? " (Clasico)" : " (Desafio)") +
                      "   |   Meta " + obtenerNombreMeta();
    DrawText(sub.c_str(), 45, 62, 18, TemaUI::Acento);

    // Tablero principal interactivo
    int fClick = -1, cClick = -1;
    bool clic = dibujarTableroInteractivo(
        actual, meta, recursos,
        65.0f, 115.0f, 145.0f, 12.0f,
        filaSugerida, colSugerida, -1, -1,
        fClick, cClick
    );

    if (clic && !ganado && !perdido) {
        if (actual.moverFicha(fClick, cClick)) {
            ++movimientos;
            filaSugerida = -1;
            colSugerida = -1;
            recursos.reproducirMover();

            if (actual == meta) {
                procesarVictoria();
            } else if (nivel == 2 && movimientos >= limiteMovimientos) {
                perdido = true;
                recursos.reproducirError();
                mensajeEstado = "Se agotaron los movimientos. Intenta de nuevo!";
            }
        } else if (actual.obtenerValor(fClick, cClick) != 0) {
            recursos.reproducirError();
        }
    }

    // Panel derecho de informacion y controles
    DrawRectangleRounded({570, 105, 330, 535}, 0.04f, 8, TemaUI::Panel);
    DrawRectangleRoundedLinesEx({570, 105, 330, 535}, 0.04f, 8, 2.0f, TemaUI::BordePanel);

    DrawText("Estadisticas", 590, 122, 22, TemaUI::TextoClaro);
    DrawText(TextFormat("Movimientos: %d", movimientos), 590, 160, 19, TemaUI::TextoClaro);

    if (nivel == 2) {
        Color colLim = (limiteMovimientos - movimientos <= 5) ? TemaUI::Peligro : TemaUI::Advertencia;
        DrawText(TextFormat("Limite movs: %d", limiteMovimientos), 590, 192, 19, colLim);
    } else {
        DrawText("Limite movs: Sin limite", 590, 192, 19, TemaUI::TextoSecundario);
    }

    DrawText(TextFormat("Sugerencias: %d", sugerenciasUsadas), 590, 224, 19, TemaUI::TextoSecundario);

    // Meta editable: con dos clics se intercambian dos de sus casillas
    DrawText("Meta (clic en 2 casillas):", 590, 256, 16, TemaUI::TextoClaro);
    int fMeta = -1, cMeta = -1;
    if (dibujarTableroInteractivo(meta, meta, recursos,
                                  594.0f, 284.0f, 36.0f, 4.0f,
                                  -1, -1, selMetaF, selMetaC, fMeta, cMeta)) {
        recursos.reproducirClic();
        if (selMetaF == -1) {
            selMetaF = fMeta;
            selMetaC = cMeta;
            mensajeEstado = "Elige otra casilla de la meta.";
        } else if (selMetaF == fMeta && selMetaC == cMeta) {
            selMetaF = -1;
            selMetaC = -1;
        } else {
            Tablero nuevaMeta = meta;
            nuevaMeta.intercambiar(selMetaF, selMetaC, fMeta, cMeta);
            cambiarMeta(nuevaMeta);
        }
    }

    btnSugerir.habilitado = (!ganado && !perdido);
    btnMetaClasica.dibujar(15);
    btnMetaEspiral.dibujar(15);
    btnNuevo.dibujar(17);
    btnSugerir.dibujar(17);
    btnCambiarNivel.dibujar(17);
    btnVolver.dibujar(17);

    // Barra de estado inferior
    Color colMsg = TemaUI::TextoSecundario;
    if (ganado) colMsg = TemaUI::Exito;
    else if (perdido) colMsg = TemaUI::Peligro;
    else if (filaSugerida != -1) colMsg = TemaUI::Advertencia;

    DrawText(mensajeEstado.c_str(), 45, 610, 20, colMsg);
}
