#include "Aplicacion.hpp"
#include "ModoManual.hpp"
#include "ModoInteligente.hpp"
#include "raylib.h"
#include <algorithm>

// Constructor: abre el archivo de puntuaciones y acomoda los botones del menu.
Aplicacion::Aplicacion() : gestorPuntos("data/puntuaciones.txt") {
    inicializarBotones();
}

// Define posicion, texto y color de los botones del menu principal y del reporte.
void Aplicacion::inicializarBotones() {
    btnNivel        = {{ 330, 275, 300, 42 }, "Nivel: 1 (Clasico)", { 70, 90, 130, 255 }, true};
    btnManual       = {{ 330, 330, 300, 48 }, "Jugar Modo Manual", TemaUI::Acento, true};
    btnInteligente  = {{ 330, 390, 300, 48 }, "Modo Inteligente (A*)", TemaUI::Exito, true};
    btnPuntuaciones = {{ 330, 450, 300, 46 }, "Reporte de Puntuaciones", TemaUI::Advertencia, true};
    btnSonido       = {{ 330, 508, 145, 42 }, "Sonido: ON", { 65, 80, 110, 255 }, true};
    btnSalir        = {{ 485, 508, 145, 42 }, "Salir", TemaUI::Peligro, true};

    btnVolverPuntuaciones = {{ 330, 575, 300, 46 }, "Volver al Menu", TemaUI::Acento, true};
}

// Lee las teclas para escribir el alias (maximo 16 caracteres, sin '|') y borra con Retroceso.
void Aplicacion::procesarEntradaAlias() {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        if ((tecla >= 32 && tecla <= 125) && tecla != '|' && aliasJugador.size() < 16) {
            aliasJugador.push_back(static_cast<char>(tecla));
        }
        tecla = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !aliasJugador.empty()) {
        aliasJugador.pop_back();
    }
}

// Limpia la pantalla con el color de fondo y, si existe, pone la imagen de fondo semitransparente.
void Aplicacion::dibujarFondo() {
    ClearBackground(TemaUI::FondoPrincipal);
    if (recursos.hayFondo()) {
        Texture2D bg = recursos.obtenerFondo();
        Rectangle src = { 0, 0, static_cast<float>(bg.width), static_cast<float>(bg.height) };
        Rectangle dst = { 0, 0, static_cast<float>(anchoVentana), static_cast<float>(altoVentana) };
        DrawTexturePro(bg, src, dst, {0, 0}, 0.0f, Fade(WHITE, 0.35f));
    }
}

// Dibuja el menu principal (logo, alias, nivel, modos, reporte, sonido y salir) y atiende sus botones.
void Aplicacion::dibujarMenu() {
    procesarEntradaAlias();

    if (recursos.hayLogo()) {
        Texture2D logo = recursos.obtenerLogo();
        float escala = 80.0f / static_cast<float>(logo.height);
        float w = logo.width * escala;
        DrawTextureEx(logo, { (anchoVentana - w) / 2.0f, 30.0f }, 0.0f, escala, WHITE);
    } else {
        const char* titulo = "8-PUZZLE";
        int tw = MeasureText(titulo, 52);
        DrawText(titulo, (anchoVentana - tw) / 2, 42, 52, TemaUI::TextoClaro);
    }

    const char* subtitulo = "Estructuras de Datos II  |  Busqueda A* con Distancia Manhattan";
    int sw = MeasureText(subtitulo, 18);
    DrawText(subtitulo, (anchoVentana - sw) / 2, 112, 18, TemaUI::Acento);

    // Caja de alias del jugador
    DrawRectangleRounded({ 310, 165, 340, 92 }, 0.08f, 8, TemaUI::Panel);
    DrawRectangleRoundedLinesEx({ 310, 165, 340, 92 }, 0.08f, 8, 2.0f, TemaUI::BordePanel);
    DrawText("Alias del Jugador (escribe para editar):", 330, 178, 15, TemaUI::TextoSecundario);

    DrawRectangleRounded({ 330, 204, 300, 38 }, 0.15f, 6, TemaUI::HuecoVacio);
    DrawRectangleRoundedLinesEx({ 330, 204, 300, 38 }, 0.15f, 6, 1.5f, TemaUI::Acento);
    string textoAlias = aliasJugador.empty() ? "_" : aliasJugador;
    DrawText(textoAlias.c_str(), 344, 213, 20, TemaUI::TextoClaro);

    btnNivel.texto = (nivelSeleccionado == 1)
        ? "Nivel: 1 (Clasico 1-8)"
        : "Nivel: 2 (Desafio Espiral)";
    btnSonido.texto = recursos.estaSilenciado() ? "Sonido: OFF" : "Sonido: ON";

    btnNivel.dibujar(17);
    btnManual.dibujar(18);
    btnInteligente.dibujar(18);
    btnPuntuaciones.dibujar(17);
    btnSonido.dibujar(16);
    btnSalir.dibujar(16);

    if (btnNivel.fuePresionado()) {
        recursos.reproducirClic();
        nivelSeleccionado = (nivelSeleccionado == 1) ? 2 : 1;
    } else if (btnManual.fuePresionado()) {
        recursos.reproducirClic();
        string aliasFinal = aliasJugador.empty() ? "Invitado" : aliasJugador;
        modoActual = make_unique<ModoManual>(gestorPuntos, recursos, aliasFinal, nivelSeleccionado);
        pantallaActual = Pantalla::Jugando;
    } else if (btnInteligente.fuePresionado()) {
        recursos.reproducirClic();
        modoActual = make_unique<ModoInteligente>(recursos);
        pantallaActual = Pantalla::Jugando;
    } else if (btnPuntuaciones.fuePresionado()) {
        recursos.reproducirClic();
        gestorPuntos.cargar();
        pantallaActual = Pantalla::Puntuaciones;
    } else if (btnSonido.fuePresionado()) {
        recursos.alternarSilencio();
        recursos.reproducirClic();
    } else if (btnSalir.fuePresionado()) {
        ejecutar = false;
    }

    const char* pie = "Haz clic en una ficha adyacente al espacio vacio para moverla.";
    int pw = MeasureText(pie, 15);
    DrawText(pie, (anchoVentana - pw) / 2, 615, 15, TemaUI::TextoSecundario);
}

// Muestra la tabla de jugadores ordenada de mayor a menor puntuacion (hasta 11 renglones).
void Aplicacion::dibujarPuntuaciones() {
    const char* titulo = "REPORTE DE PUNTUACIONES (MAYOR A MENOR)";
    int tw = MeasureText(titulo, 26);
    DrawText(titulo, (anchoVentana - tw) / 2, 35, 26, TemaUI::TextoClaro);

    DrawRectangleRounded({ 110, 85, 740, 465 }, 0.04f, 8, TemaUI::Panel);
    DrawRectangleRoundedLinesEx({ 110, 85, 740, 465 }, 0.04f, 8, 2.0f, TemaUI::BordePanel);

    // Encabezados de tabla
    DrawText("#", 140, 108, 18, TemaUI::Acento);
    DrawText("JUGADOR (ALIAS)", 200, 108, 18, TemaUI::Acento);
    DrawText("PUNTUACION", 470, 108, 18, TemaUI::Acento);
    DrawText("ULTIMA FECHA", 640, 108, 18, TemaUI::Acento);
    DrawLine(130, 136, 830, 136, TemaUI::BordePanel);

    vector<RegistroJugador> reporte = gestorPuntos.obtenerReporteOrdenado();
    if (reporte.empty()) {
        const char* vacio = "Aun no hay puntuaciones registradas. Juega en Modo Manual para sumar puntos!";
        int vw = MeasureText(vacio, 18);
        DrawText(vacio, (anchoVentana - vw) / 2, 290, 18, TemaUI::TextoSecundario);
    } else {
        size_t maxFilas = min<size_t>(reporte.size(), 11);
        for (size_t i = 0; i < maxFilas; ++i) {
            int y = 152 + static_cast<int>(i) * 34;
            Color col = (i == 0) ? TemaUI::Advertencia : TemaUI::TextoClaro;
            DrawText(TextFormat("%d", static_cast<int>(i + 1)), 140, y, 18, col);
            DrawText(reporte[i].alias.c_str(), 200, y, 18, col);
            DrawText(TextFormat("%d pts", reporte[i].puntuacion), 470, y, 18, TemaUI::Exito);
            DrawText(reporte[i].fecha.c_str(), 640, y, 17, TemaUI::TextoSecundario);
        }
    }

    btnVolverPuntuaciones.dibujar(18);
    if (btnVolverPuntuaciones.fuePresionado()) {
        recursos.reproducirClic();
        pantallaActual = Pantalla::MenuPrincipal;
    }
}

// Ciclo principal: abre la ventana, actualiza y dibuja la pantalla actual hasta salir, y libera todo al final.
void Aplicacion::correr() {
    InitWindow(anchoVentana, altoVentana, "8-Puzzle - Estructuras de Datos II");
    SetTargetFPS(60);
    recursos.inicializar();

    while (!WindowShouldClose() && ejecutar) {
        float dt = GetFrameTime();
        recursos.actualizarMusica();

        if (pantallaActual == Pantalla::Jugando && modoActual) {
            modoActual->actualizar(dt);
        }

        BeginDrawing();
        dibujarFondo();

        switch (pantallaActual) {
            case Pantalla::MenuPrincipal:
                dibujarMenu();
                break;
            case Pantalla::Jugando:
                if (modoActual) {
                    modoActual->dibujar();
                    if (modoActual->debeVolverAlMenu()) {
                        modoActual.reset();
                        pantallaActual = Pantalla::MenuPrincipal;
                    }
                }
                break;
            case Pantalla::Puntuaciones:
                dibujarPuntuaciones();
                break;
        }

        EndDrawing();
    }

    modoActual.reset();
    recursos.liberar();
    CloseWindow();
}
