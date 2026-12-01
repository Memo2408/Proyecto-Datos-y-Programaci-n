#include "ModoInteligente.hpp"

// Constructor: guarda los recursos, acomoda los botones y prepara inicio y meta.
ModoInteligente::ModoInteligente(GestorRecursos& rec)
    : recursos(rec) {
    inicializarBotones();
    reiniciar();
}

// Define posicion, texto y color de los botones de configuracion y de reproduccion.
void ModoInteligente::inicializarBotones() {
    btnInicioAleatorio = {{ 65, 515, 250, 40 }, "Inicio Aleatorio", TemaUI::Acento, true};
    btnMetaClasica     = {{ 375, 515, 145, 40 }, "Meta Clasica", { 70, 90, 130, 255 }, true};
    btnMetaEspiral     = {{ 530, 515, 145, 40 }, "Meta Espiral", { 70, 90, 130, 255 }, true};
    btnResolver        = {{ 705, 460, 210, 48 }, "Resolver con A*", TemaUI::Exito, true};
    btnVolver          = {{ 705, 520, 210, 44 }, "Volver al Menu", TemaUI::Peligro, true};

    btnPlayPausa      = {{ 590, 390, 290, 44 }, "Play / Pausar", TemaUI::Exito, true};
    btnPasoAnt        = {{ 590, 444, 140, 42 }, "< Anterior", TemaUI::Acento, true};
    btnPasoSig        = {{ 740, 444, 140, 42 }, "Siguiente >", TemaUI::Acento, true};
    btnReiniciarTraza = {{ 590, 496, 290, 42 }, "Reiniciar Traza", { 70, 90, 130, 255 }, true};
    btnEditar         = {{ 590, 548, 290, 42 }, "Cambiar Inicio / Meta", TemaUI::Advertencia, true};
}

// Regresa a la configuracion con meta clasica y un inicio aleatorio que si tiene solucion.
void ModoInteligente::reiniciar() {
    fase = Fase::Configuracion;
    tableroMeta = Tablero::crearMetaClasica();
    tableroInicio = Tablero::crearAleatorioResoluble(tableroMeta);
    selInicioF = selInicioC = -1;
    selMetaF = selMetaC = -1;
    pasoActual = 0;
    reproduciendo = false;
    temporizadorPaso = 0.0f;
    volverMenu = false;
    mensajeEstado = "Haz clic en dos fichas de un tablero para intercambiarlas o pulsa Resolver.";
}

// Corre A* del inicio a la meta; si hay solucion pasa a la reproduccion, si no muestra el aviso.
void ModoInteligente::ejecutarAStar() {
    resultado = solucionador.resolver(tableroInicio, tableroMeta, heuristica, 220000);
    if (!resultado.esResoluble) {
        recursos.reproducirError();
        mensajeEstado = "Sin solucion: la configuracion inicial no es alcanzable hacia esa meta.";
        return;
    }
    if (!resultado.resuelto || resultado.pasos.empty()) {
        recursos.reproducirError();
        mensajeEstado = resultado.mensaje;
        return;
    }

    fase = Fase::Reproduccion;
    pasoActual = 0;
    reproduciendo = true;
    temporizadorPaso = 0.0f;
    recursos.reproducirSugerencia();
    mensajeEstado = "Solucion encontrada en " + to_string(resultado.pasos.size() - 1) + " pasos.";
}

// Atiende los botones de cada fase y avanza la traza sola cada intervaloPaso segundos.
void ModoInteligente::actualizar(float dt) {
    if (btnVolver.fuePresionado()) {
        recursos.reproducirClic();
        volverMenu = true;
        return;
    }

    if (fase == Fase::Configuracion) {
        if (btnInicioAleatorio.fuePresionado()) {
            recursos.reproducirClic();
            tableroInicio = Tablero::crearAleatorioResoluble(tableroMeta);
            selInicioF = selInicioC = -1;
            mensajeEstado = "Nuevo tablero inicial aleatorio generado.";
        } else if (btnMetaClasica.fuePresionado()) {
            recursos.reproducirClic();
            tableroMeta = Tablero::crearMetaClasica();
            selMetaF = selMetaC = -1;
            mensajeEstado = "Meta establecida en orden clasico (1-8).";
        } else if (btnMetaEspiral.fuePresionado()) {
            recursos.reproducirClic();
            tableroMeta = Tablero::crearMetaEspiral();
            selMetaF = selMetaC = -1;
            mensajeEstado = "Meta establecida en orden espiral.";
        } else if (btnResolver.fuePresionado()) {
            ejecutarAStar();
        }
        return;
    }

    // Fase de reproduccion paso a paso
    if (btnEditar.fuePresionado()) {
        recursos.reproducirClic();
        fase = Fase::Configuracion;
        reproduciendo = false;
        btnVolver.rect = { 705, 520, 210, 44 };
        mensajeEstado = "Edita los tableros de inicio o meta y vuelve a resolver.";
        return;
    }

    if (btnPlayPausa.fuePresionado()) {
        recursos.reproducirClic();
        reproduciendo = !reproduciendo;
        if (reproduciendo && pasoActual + 1 >= resultado.pasos.size()) {
            pasoActual = 0;
        }
    }

    if (btnPasoAnt.fuePresionado() && pasoActual > 0) {
        reproduciendo = false;
        --pasoActual;
        recursos.reproducirMover();
    }

    if (btnPasoSig.fuePresionado() && pasoActual + 1 < resultado.pasos.size()) {
        reproduciendo = false;
        ++pasoActual;
        recursos.reproducirMover();
        if (pasoActual + 1 == resultado.pasos.size()) {
            recursos.reproducirVictoria();
        }
    }

    if (btnReiniciarTraza.fuePresionado()) {
        recursos.reproducirClic();
        pasoActual = 0;
        reproduciendo = false;
        temporizadorPaso = 0.0f;
    }

    if (reproduciendo) {
        temporizadorPaso += dt;
        if (temporizadorPaso >= intervaloPaso) {
            temporizadorPaso = 0.0f;
            if (pasoActual + 1 < resultado.pasos.size()) {
                ++pasoActual;
                recursos.reproducirMover();
                if (pasoActual + 1 == resultado.pasos.size()) {
                    reproduciendo = false;
                    recursos.reproducirVictoria();
                }
            } else {
                reproduciendo = false;
            }
        }
    }
}

// En configuracion dibuja los tableros de inicio y meta (con intercambio de fichas por clic);
// en reproduccion dibuja el paso actual con g(n), h(n) y f(n).
void ModoInteligente::dibujar() {
    DrawText("8-PUZZLE  |  MODO INTELIGENTE (ALGORITMO A*)", 45, 25, 26, TemaUI::TextoClaro);
    DrawText("Heuristica: Distancia Manhattan   |   f(n) = g(n) + h(n)", 45, 60, 18, TemaUI::Acento);

    if (fase == Fase::Configuracion) {
        DrawText("1. Punto de Inicio (clic en 2 celdas para intercambiar)", 45, 115, 18, TemaUI::TextoClaro);
        DrawText("2. Meta Deseada (clic en 2 celdas para personalizar)", 375, 115, 18, TemaUI::TextoClaro);

        int f1 = -1, c1 = -1;
        if (dibujarTableroInteractivo(tableroInicio, tableroMeta, recursos,
                                      60.0f, 155.0f, 100.0f, 10.0f,
                                      -1, -1, selInicioF, selInicioC, f1, c1)) {
            recursos.reproducirClic();
            if (selInicioF == -1) {
                selInicioF = f1;
                selInicioC = c1;
            } else {
                tableroInicio.intercambiar(selInicioF, selInicioC, f1, c1);
                selInicioF = selInicioC = -1;
            }
        }

        int f2 = -1, c2 = -1;
        if (dibujarTableroInteractivo(tableroMeta, tableroMeta, recursos,
                                      380.0f, 155.0f, 100.0f, 10.0f,
                                      -1, -1, selMetaF, selMetaC, f2, c2)) {
            recursos.reproducirClic();
            if (selMetaF == -1) {
                selMetaF = f2;
                selMetaC = c2;
            } else {
                tableroMeta.intercambiar(selMetaF, selMetaC, f2, c2);
                selMetaF = selMetaC = -1;
            }
        }

        // Panel de compatibilidad
        DrawRectangleRounded({705, 150, 210, 290}, 0.05f, 8, TemaUI::Panel);
        DrawRectangleRoundedLinesEx({705, 150, 210, 290}, 0.05f, 8, 2.0f, TemaUI::BordePanel);

        bool resoluble = tableroInicio.esResolubleHacia(tableroMeta);
        int hIni = heuristica.calcular(tableroInicio, tableroMeta);

        DrawText("Diagnostico", 725, 170, 20, TemaUI::TextoClaro);
        DrawText(resoluble ? "Estado: Resoluble" : "Estado: Sin solucion",
                 725, 210, 18, resoluble ? TemaUI::Exito : TemaUI::Peligro);
        DrawText(TextFormat("h(inicio): %d", hIni), 725, 245, 18, TemaUI::Acento);
        DrawText("Selecciona inicio", 725, 290, 15, TemaUI::TextoSecundario);
        DrawText("y meta, luego", 725, 310, 15, TemaUI::TextoSecundario);
        DrawText("presiona Resolver.", 725, 330, 15, TemaUI::TextoSecundario);

        btnInicioAleatorio.dibujar(16);
        btnMetaClasica.dibujar(15);
        btnMetaEspiral.dibujar(15);
        btnResolver.dibujar(18);
        btnVolver.dibujar(17);
    } else {
        const PasoSolucion& paso = resultado.pasos[pasoActual];
        int fIgn = -1, cIgn = -1;

        // Resaltamos la ficha que se movio en el siguiente paso si existe.
        int sugF = -1, sugC = -1;
        if (pasoActual + 1 < resultado.pasos.size()) {
            sugF = resultado.pasos[pasoActual + 1].filaMovida;
            sugC = resultado.pasos[pasoActual + 1].colMovida;
        }

        dibujarTableroInteractivo(
            paso.tablero, tableroMeta, recursos,
            65.0f, 115.0f, 145.0f, 12.0f,
            sugF, sugC, -1, -1, fIgn, cIgn
        );

        DrawRectangleRounded({570, 105, 330, 535}, 0.04f, 8, TemaUI::Panel);
        DrawRectangleRoundedLinesEx({570, 105, 330, 535}, 0.04f, 8, 2.0f, TemaUI::BordePanel);

        int totalPasos = static_cast<int>(resultado.pasos.size()) - 1;
        DrawText("Traza de Solucion", 590, 122, 22, TemaUI::TextoClaro);
        DrawText(TextFormat("Paso actual: %d / %d", static_cast<int>(pasoActual), totalPasos),
                 590, 160, 20, TemaUI::Acento);
        DrawText(TextFormat("g(n) costo real: %d", paso.g), 590, 198, 18, TemaUI::TextoClaro);
        DrawText(TextFormat("h(n) Manhattan:  %d", paso.h), 590, 226, 18, TemaUI::TextoClaro);
        DrawText(TextFormat("f(n) = g + h:    %d", paso.f), 590, 254, 18, TemaUI::Exito);
        DrawText(TextFormat("Nodos explorados: %d", resultado.nodosExplorados),
                 590, 290, 17, TemaUI::TextoSecundario);

        if (pasoActual == 0) {
            DrawText("Movimiento: Estado inicial", 590, 325, 17, TemaUI::TextoSecundario);
        } else {
            DrawText(TextFormat("Movimiento: Ficha %d deslizada", paso.fichaMovida),
                     590, 325, 17, TemaUI::Advertencia);
        }

        btnPlayPausa.texto = reproduciendo ? "Pausar" : "Play Automatico";
        btnPasoAnt.habilitado = (pasoActual > 0);
        btnPasoSig.habilitado = (pasoActual + 1 < resultado.pasos.size());

        btnPlayPausa.dibujar(17);
        btnPasoAnt.dibujar(16);
        btnPasoSig.dibujar(16);
        btnReiniciarTraza.dibujar(16);
        btnEditar.dibujar(16);
        btnVolver.rect = { 590, 598, 290, 36 };
        btnVolver.dibujar(16);
    }

    DrawText(mensajeEstado.c_str(), 45, 610, 18, TemaUI::TextoSecundario);
}
