#ifndef ALIEN_H
#define ALIEN_H

#include "Enemigo.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include <string>

class Alien : public Enemigo
{
private:
    // Cuatro direcciones y tres fotogramas
    ALLEGRO_BITMAP* imagenes[4][3] = {};

    // Sonidos del alien
    ALLEGRO_SAMPLE* sonidoPaso = nullptr;
    ALLEGRO_SAMPLE* sonidoDetectar = nullptr;
    ALLEGRO_SAMPLE* sonidoContacto = nullptr;

    float velocidad;
    float danio;
    float radio;

    static constexpr float TAM_ALIEN = 48.0f;

    int direccion = 0;
    int espera = 0;
    int pasos = 0;

    // Variables para la animacion
    int fotograma = 0;
    int contadorAnimacion = 0;
    int contadorSonido = 0;

    float dxLibre = 0;
    float dyLibre = 0;

    bool detectando = false;

public:
    Alien(float velocidad, float danio, float radio);

    ~Alien() override;

    Alien(const Alien&) = delete;
    Alien& operator=(const Alien&) = delete;

    bool cargar(const std::string& color);

    void iniciar(const Jugador& jugador, int zona, const Mapa& mapa);

    void actualizar(Jugador& jugador, const Mapa& mapa) override;

    void dibujar() const override;
};

#endif