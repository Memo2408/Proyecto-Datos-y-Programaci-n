#ifndef GESTOR_RECURSOS_HPP
#define GESTOR_RECURSOS_HPP

#include "raylib.h"
#include <array>
#include <string>

using namespace std;

// Se encarga de cargar las imagenes y sonidos de assets/.
// Si no hay archivos propios, genera tonos simples en memoria para que no falle.
class GestorRecursos {
private:
    Texture2D texFondo{};
    bool tieneFondo = false;

    Texture2D texLogo{};
    bool tieneLogo = false;

    array<Texture2D, 9> texFichas{};
    array<bool, 9> tieneFicha{};

    Sound sndMover{};
    Sound sndClic{};
    Sound sndSugerencia{};
    Sound sndVictoria{};
    Sound sndError{};
    bool audioActivo = false;

    Music musicaFondo{};
    bool tieneMusica = false;
    bool musicaSilenciada = false;

    Sound crearTonoSintetico(float frecuenciaHz, float duracionSeg, float volumen);
    Sound cargarSonidoOGenerar(const string& ruta, float freq, float dur, float vol);

public:
    // Constructor vacio: los recursos se cargan en inicializar(), cuando ya existe la ventana.
    GestorRecursos() = default;
    ~GestorRecursos();

    void inicializar();
    void liberar();
    void actualizarMusica();

    void reproducirMover() const;
    void reproducirClic() const;
    void reproducirSugerencia() const;
    void reproducirVictoria() const;
    void reproducirError() const;

    void alternarSilencio();

    // Indica si el sonido esta apagado.
    bool estaSilenciado() const { return musicaSilenciada; }

    // Indica si se cargo una imagen de fondo.
    bool hayFondo() const { return tieneFondo; }

    // Regresa la textura del fondo.
    Texture2D obtenerFondo() const { return texFondo; }

    // Indica si se cargo el logo del menu.
    bool hayLogo() const { return tieneLogo; }

    // Regresa la textura del logo.
    Texture2D obtenerLogo() const { return texLogo; }

    bool hayImagenFicha(int numero) const;
    Texture2D obtenerImagenFicha(int numero) const;
};

#endif
