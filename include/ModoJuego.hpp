#ifndef MODO_JUEGO_HPP
#define MODO_JUEGO_HPP

#include <string>

using namespace std;

// Clase base para los dos modos de juego (Manual e Inteligente).
class ModoJuego {
public:
    // Destructor virtual para liberar bien el modo derivado desde un puntero a ModoJuego.
    virtual ~ModoJuego() = default;

    // Empieza de nuevo el modo (tablero nuevo o configuracion inicial).
    virtual void reiniciar() = 0;

    // Revisa botones y avanza la logica del modo; dt son los segundos desde el cuadro anterior.
    virtual void actualizar(float dt) = 0;

    // Dibuja la pantalla del modo.
    virtual void dibujar() = 0;

    // Regresa el nombre del modo.
    virtual string obtenerNombre() const = 0;

    // Indica si el jugador pidio regresar al menu principal.
    virtual bool debeVolverAlMenu() const = 0;
};

#endif
