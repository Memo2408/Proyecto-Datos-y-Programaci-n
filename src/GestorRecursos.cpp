#include "GestorRecursos.hpp"
#include <cmath>
#include <vector>

// Destructor: libera texturas y sonidos si todavia estan cargados.
GestorRecursos::~GestorRecursos() {
    liberar();
}

// Genera en memoria un tono senoidal que se va apagando, para usarlo cuando no hay archivo .wav.
Sound GestorRecursos::crearTonoSintetico(float frecuenciaHz, float duracionSeg, float volumen) {
    const int sampleRate = 44100;
    int totalMuestras = static_cast<int>(sampleRate * duracionSeg);
    vector<short> muestras(totalMuestras);

    for (int i = 0; i < totalMuestras; ++i) {
        float t = static_cast<float>(i) / sampleRate;
        // Envolvente suave para evitar chasquidos al inicio y al final.
        float envolvente = 1.0f - (static_cast<float>(i) / totalMuestras);
        float valor = sin(2.0f * 3.14159265f * frecuenciaHz * t) * envolvente * volumen;
        muestras[i] = static_cast<short>(valor * 32767.0f);
    }

    Wave onda{};
    onda.frameCount = totalMuestras;
    onda.sampleRate = sampleRate;
    onda.sampleSize = 16;
    onda.channels = 1;
    onda.data = muestras.data();

    return LoadSoundFromWave(onda);
}

// Carga el sonido desde la ruta si el archivo existe; si no, genera un tono con los datos dados.
Sound GestorRecursos::cargarSonidoOGenerar(const string& ruta, float freq, float dur, float vol) {
    if (FileExists(ruta.c_str())) {
        return LoadSound(ruta.c_str());
    }
    return crearTonoSintetico(freq, dur, vol);
}

// Abre el dispositivo de audio y carga el fondo, el logo, las fichas, los efectos y la musica de assets/.
void GestorRecursos::inicializar() {
    InitAudioDevice();
    audioActivo = IsAudioDeviceReady();

    if (FileExists("assets/images/fondo.png")) {
        texFondo = LoadTexture("assets/images/fondo.png");
        tieneFondo = true;
    }
    if (FileExists("assets/images/logo.png")) {
        texLogo = LoadTexture("assets/images/logo.png");
        tieneLogo = true;
    }
    for (int i = 1; i <= 8; ++i) {
        string ruta = "assets/images/ficha_" + to_string(i) + ".png";
        if (FileExists(ruta.c_str())) {
            texFichas[i] = LoadTexture(ruta.c_str());
            tieneFicha[i] = true;
        }
    }

    if (audioActivo) {
        sndMover      = cargarSonidoOGenerar("assets/sounds/mover.wav", 420.0f, 0.08f, 0.25f);
        sndClic       = cargarSonidoOGenerar("assets/sounds/clic.wav", 620.0f, 0.05f, 0.20f);
        sndSugerencia = cargarSonidoOGenerar("assets/sounds/sugerencia.wav", 780.0f, 0.14f, 0.25f);
        sndVictoria   = cargarSonidoOGenerar("assets/sounds/victoria.wav", 880.0f, 0.35f, 0.30f);
        sndError      = cargarSonidoOGenerar("assets/sounds/error.wav", 190.0f, 0.18f, 0.28f);

        const char* rutasMusica[] = {
            "assets/sounds/musica.mp3",
            "assets/sounds/musica.ogg",
            "assets/sounds/musica.wav"
        };
        for (const char* ruta : rutasMusica) {
            if (FileExists(ruta)) {
                musicaFondo = LoadMusicStream(ruta);
                musicaFondo.looping = true;
                SetMusicVolume(musicaFondo, 0.4f);
                PlayMusicStream(musicaFondo);
                tieneMusica = true;
                break;
            }
        }
    }
}

// Descarga todas las texturas, sonidos y la musica, y cierra el dispositivo de audio.
void GestorRecursos::liberar() {
    if (tieneFondo) {
        UnloadTexture(texFondo);
        tieneFondo = false;
    }
    if (tieneLogo) {
        UnloadTexture(texLogo);
        tieneLogo = false;
    }
    for (int i = 1; i <= 8; ++i) {
        if (tieneFicha[i]) {
            UnloadTexture(texFichas[i]);
            tieneFicha[i] = false;
        }
    }
    if (audioActivo) {
        UnloadSound(sndMover);
        UnloadSound(sndClic);
        UnloadSound(sndSugerencia);
        UnloadSound(sndVictoria);
        UnloadSound(sndError);
        if (tieneMusica) {
            UnloadMusicStream(musicaFondo);
            tieneMusica = false;
        }
        CloseAudioDevice();
        audioActivo = false;
    }
}

// Mantiene sonando la musica de fondo; se llama en cada cuadro del juego.
void GestorRecursos::actualizarMusica() {
    if (audioActivo && tieneMusica && !musicaSilenciada) {
        UpdateMusicStream(musicaFondo);
    }
}

// Reproduce el sonido de mover una ficha.
void GestorRecursos::reproducirMover() const {
    if (audioActivo && !musicaSilenciada) PlaySound(sndMover);
}

// Reproduce el sonido de clic en un boton.
void GestorRecursos::reproducirClic() const {
    if (audioActivo && !musicaSilenciada) PlaySound(sndClic);
}

// Reproduce el sonido de sugerencia de A*.
void GestorRecursos::reproducirSugerencia() const {
    if (audioActivo && !musicaSilenciada) PlaySound(sndSugerencia);
}

// Reproduce el sonido de victoria.
void GestorRecursos::reproducirVictoria() const {
    if (audioActivo && !musicaSilenciada) PlaySound(sndVictoria);
}

// Reproduce el sonido de error (ficha que no se puede mover o movimientos agotados).
void GestorRecursos::reproducirError() const {
    if (audioActivo && !musicaSilenciada) PlaySound(sndError);
}

// Prende o apaga el sonido; tambien pausa o reanuda la musica de fondo.
void GestorRecursos::alternarSilencio() {
    musicaSilenciada = !musicaSilenciada;
    if (audioActivo && tieneMusica) {
        if (musicaSilenciada) PauseMusicStream(musicaFondo);
        else ResumeMusicStream(musicaFondo);
    }
}

// Indica si la ficha (1 a 8) tiene una imagen propia cargada.
bool GestorRecursos::hayImagenFicha(int numero) const {
    if (numero < 1 || numero > 8) return false;
    return tieneFicha[numero];
}

// Regresa la textura de la ficha indicada.
Texture2D GestorRecursos::obtenerImagenFicha(int numero) const {
    return texFichas[numero];
}
