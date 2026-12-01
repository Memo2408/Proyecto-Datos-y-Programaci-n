#ifndef COMPONENTES_UI_HPP
#define COMPONENTES_UI_HPP

#include "raylib.h"
#include "Tablero.hpp"
#include "GestorRecursos.hpp"
#include <string>

using namespace std;

// Colores base de la interfaz para no repetirlos por todos lados.
namespace TemaUI {
    const Color FondoPrincipal  = { 18, 24, 38, 255 };
    const Color Panel           = { 28, 37, 58, 255 };
    const Color BordePanel      = { 54, 72, 108, 255 };
    const Color Acento          = { 56, 189, 248, 255 };
    const Color AcentoHover     = { 96, 208, 255, 255 };
    const Color Exito           = { 34, 197, 94, 255 };
    const Color Advertencia     = { 245, 158, 11, 255 };
    const Color Peligro         = { 239, 68, 68, 255 };
    const Color FichaNormal     = { 45, 62, 95, 255 };
    const Color FichaCorrecta   = { 30, 105, 85, 255 };
    const Color FichaMovible    = { 60, 84, 130, 255 };
    const Color HuecoVacio      = { 15, 20, 32, 255 };
    const Color TextoClaro      = { 241, 245, 249, 255 };
    const Color TextoSecundario = { 148, 163, 184, 255 };
}

// Boton basico para los menus.
struct BotonUI {
    Rectangle rect{};
    string texto;
    Color colorBase = TemaUI::Acento;
    bool habilitado = true;

    // Indica si el mouse esta encima del boton (solo si esta habilitado).
    bool estaSobre() const {
        return habilitado && CheckCollisionPointRec(GetMousePosition(), rect);
    }

    // Indica si se dio clic izquierdo sobre el boton en este cuadro.
    bool fuePresionado() const {
        return habilitado && estaSobre() && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    }

    // Dibuja el boton con su texto centrado; se aclara al pasar el mouse y se ve gris si esta deshabilitado.
    void dibujar(int tamTexto = 18) const {
        Color fondo = colorBase;
        if (!habilitado) {
            fondo = { 65, 75, 95, 255 };
        } else if (estaSobre()) {
            fondo = ColorBrightness(colorBase, 0.18f);
        }

        DrawRectangleRounded(rect, 0.2f, 8, fondo);
        DrawRectangleRoundedLinesEx(rect, 0.2f, 8, 1.5f, Fade(WHITE, 0.25f));

        int anchoTexto = MeasureText(texto.c_str(), tamTexto);
        int x = static_cast<int>(rect.x + (rect.width - anchoTexto) / 2);
        int y = static_cast<int>(rect.y + (rect.height - tamTexto) / 2);
        Color colTxt = habilitado ? WHITE : TemaUI::TextoSecundario;
        DrawText(texto.c_str(), x, y, tamTexto, colTxt);
    }
};

// Dibuja el tablero 3x3 y avisa si el usuario hizo clic en alguna casilla.
inline bool dibujarTableroInteractivo(const Tablero& tablero,
                                      const Tablero& meta,
                                      const GestorRecursos& recursos,
                                      float x,
                                      float y,
                                      float tamCelda,
                                      float espacio,
                                      int filaSugerida,
                                      int colSugerida,
                                      int filaSeleccionada,
                                      int colSeleccionada,
                                      int& outFilaClick,
                                      int& outColClick) {
    outFilaClick = -1;
    outColClick = -1;
    bool huboClic = false;

    float anchoTotal = tamCelda * 3 + espacio * 4;
    DrawRectangleRounded({x - espacio, y - espacio, anchoTotal, anchoTotal}, 0.06f, 8, TemaUI::Panel);
    DrawRectangleRoundedLinesEx({x - espacio, y - espacio, anchoTotal, anchoTotal}, 0.06f, 8, 2.0f, TemaUI::BordePanel);

    Vector2 mouse = GetMousePosition();

    for (int f = 0; f < 3; ++f) {
        for (int c = 0; c < 3; ++c) {
            Rectangle r = {
                x + c * (tamCelda + espacio),
                y + f * (tamCelda + espacio),
                tamCelda,
                tamCelda
            };

            int valor = tablero.obtenerValor(f, c);
            bool hover = CheckCollisionPointRec(mouse, r);

            if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                outFilaClick = f;
                outColClick = c;
                huboClic = true;
            }

            if (valor == 0) {
                DrawRectangleRounded(r, 0.14f, 8, TemaUI::HuecoVacio);
                if (f == filaSeleccionada && c == colSeleccionada) {
                    DrawRectangleRoundedLinesEx(r, 0.14f, 8, 3.0f, TemaUI::Acento);
                } else {
                    DrawRectangleRoundedLinesEx(r, 0.14f, 8, 1.5f, Fade(TemaUI::BordePanel, 0.6f));
                }
                continue;
            }

            bool enSuLugar = (valor == meta.obtenerValor(f, c));
            bool movible = tablero.puedeMoverFicha(f, c);

            Color colorFicha = TemaUI::FichaNormal;
            if (enSuLugar) colorFicha = TemaUI::FichaCorrecta;
            else if (movible) colorFicha = TemaUI::FichaMovible;

            if (hover) colorFicha = ColorBrightness(colorFicha, 0.15f);

            DrawRectangleRounded(r, 0.14f, 8, colorFicha);

            if (recursos.hayImagenFicha(valor)) {
                Texture2D tex = recursos.obtenerImagenFicha(valor);
                Rectangle src = {0, 0, static_cast<float>(tex.width), static_cast<float>(tex.height)};
                Rectangle dst = {r.x + 4, r.y + 4, r.width - 8, r.height - 8};
                DrawTexturePro(tex, src, dst, {0, 0}, 0.0f, WHITE);

                // Numerito en la esquina para ubicar facil la ficha sobre la imagen.
                string numStr = to_string(valor);
                int badgeSize = max(16, static_cast<int>(tamCelda * 0.22f));
                int fontSize = max(12, static_cast<int>(tamCelda * 0.17f));
                DrawRectangleRounded({r.x + 6, r.y + 6, static_cast<float>(badgeSize + 4), static_cast<float>(badgeSize + 2)},
                                     0.3f, 4, Fade(BLACK, 0.72f));
                int tw = MeasureText(numStr.c_str(), fontSize);
                DrawText(numStr.c_str(),
                         static_cast<int>(r.x + 6 + (badgeSize + 4 - tw) / 2),
                         static_cast<int>(r.y + 6 + (badgeSize + 2 - fontSize) / 2),
                         fontSize, WHITE);
            } else {
                string numStr = to_string(valor);
                int fontSize = static_cast<int>(tamCelda * 0.45f);
                int tw = MeasureText(numStr.c_str(), fontSize);
                DrawText(numStr.c_str(),
                         static_cast<int>(r.x + (r.width - tw) / 2),
                         static_cast<int>(r.y + (r.height - fontSize) / 2),
                         fontSize, TemaUI::TextoClaro);
            }

            if (f == filaSugerida && c == colSugerida) {
                DrawRectangleRoundedLinesEx(r, 0.14f, 8, 4.0f, TemaUI::Advertencia);
            } else if (f == filaSeleccionada && c == colSeleccionada) {
                DrawRectangleRoundedLinesEx(r, 0.14f, 8, 3.5f, TemaUI::Acento);
            } else {
                DrawRectangleRoundedLinesEx(r, 0.14f, 8, 1.5f, Fade(WHITE, 0.18f));
            }
        }
    }
    return huboClic;
}

#endif
