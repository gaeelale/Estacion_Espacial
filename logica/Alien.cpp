
#include "Alien.h"
#include "../interfaz/Jugador.h"

#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

// Constructor del alien
Alien::Alien(float v, float d, float r)
    : velocidad(v), danio(d), radio(r)
{
}

// Destructor
Alien::~Alien()
{
    // Liberar las 12 imagenes
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (imagenes[i][j])
                al_destroy_bitmap(imagenes[i][j]);
        }
    }

    // Detener los sonidos
    if (al_is_audio_installed())
        al_stop_samples();

    // Liberar los sonidos
    if (sonidoPaso)
        al_destroy_sample(sonidoPaso);

    if (sonidoDetectar)
        al_destroy_sample(sonidoDetectar);

    if (sonidoContacto)
        al_destroy_sample(sonidoContacto);
}

// Cargar imagenes y sonidos del alien
bool Alien::cargar(const std::string& color)
{
    const char* direcciones[] =
    {
        "Frente",
        "Atras",
        "Izquierda",
        "Derecha"
    };

    bool correcto = true;

    // Cargar tres fotogramas por direccion
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (imagenes[i][j])
                al_destroy_bitmap(imagenes[i][j]);

            std::string ruta =
                "imagenes/enemigos/Alien_" +
                color + "_" +
                direcciones[i] + "_" +
                std::to_string(j + 1) + ".png";

            imagenes[i][j] =
                al_load_bitmap(ruta.c_str());

            if (!imagenes[i][j])
            {
                std::cout << "Error al cargar: "
                          << ruta << std::endl;

                correcto = false;
            }
        }
    }

    // =====================================
    // CARGAR SONIDOS DE SLIME
    // =====================================

    if (al_is_audio_installed())
    {
        al_stop_samples();

        if (sonidoPaso)
            al_destroy_sample(sonidoPaso);

        if (sonidoDetectar)
            al_destroy_sample(sonidoDetectar);

        if (sonidoContacto)
            al_destroy_sample(sonidoContacto);

        sonidoPaso =
            al_load_sample("sonidos/Slime_Paso.wav");

        sonidoDetectar =
            al_load_sample("sonidos/Slime_Detectar.wav");

        sonidoContacto =
            al_load_sample("sonidos/Slime_Contacto.wav");

        // Comprobar los sonidos
        if (!sonidoPaso)
            std::cout << "Falta Slime_Paso.wav\n";

        if (!sonidoDetectar)
            std::cout << "Falta Slime_Detectar.wav\n";

        if (!sonidoContacto)
            std::cout << "Falta Slime_Contacto.wav\n";
    }

    return correcto;
}

// =====================================
// INICIAR AL ALIEN
// =====================================

void Alien::iniciar(const Jugador& jugador, int zona)
{
    // Aparecer en una de las ocho zonas
    x = (zona % 4) * 300 + 40 + std::rand() % 150;

    y = 40 + (zona / 4) * 400 + std::rand() % 250;

    // Evitar aparecer demasiado cerca del jugador
    if (std::hypot(
        x + 35 - jugador.obtenerX() - 35,
        y + 35 - jugador.obtenerY() - 35) < 180)
    {
        x = zona % 4 < 2
            ? zona % 4 * 300 + 10
            : zona % 4 * 300 + 220;

        y = zona / 4 == 0 ? 10 : 720;
    }

    // Reiniciar variables
    direccion = 0;
    espera = 0;
    pasos = 0;

    fotograma = 0;
    contadorAnimacion = 0;
    contadorSonido = 0;

    dxLibre = 0;
    dyLibre = 0;

    detectando = false;
}

// =====================================
// ACTUALIZAR COMPORTAMIENTO DEL ALIEN
// =====================================

void Alien::actualizar(Jugador& jugador)
{
    // Detenerse si termina la partida
    if (!jugador.estaVivo())
        return;

    // Tiempo de espera entre contactos
    if (espera > 0)
        espera--;

    // Tiempo de espera entre sonidos
    if (contadorSonido > 0)
        contadorSonido--;

    // Calcular distancia entre jugador y alien
    float dx = jugador.obtenerX() + 35 - x - 35;
    float dy = jugador.obtenerY() + 35 - y - 35;

    float distancia = std::hypot(dx, dy);

    // =====================================
    // DETECTAR AL JUGADOR
    // =====================================

    if (distancia <= radio)
    {
        // Reproducir sonido al detectar al jugador
        if (!detectando && sonidoDetectar)
        {
            al_play_sample(
                sonidoDetectar,
                0.40f,
                0.0f,
                1.0f,
                ALLEGRO_PLAYMODE_ONCE,
                nullptr);
        }

        detectando = true;
    }
    else
    {
        detectando = false;
    }

    // =====================================
    // CONTACTO CON EL JUGADOR
    // =====================================

    if (distancia <= 45)
    {
        if (espera == 0)
        {
            // Reducir salud del jugador
            jugador.recibirDanio(danio);

            // Esperar un segundo
            espera = 60;

            // Reproducir sonido de contacto
            if (sonidoContacto)
            {
                al_play_sample(
                    sonidoContacto,
                    0.45f,
                    0.0f,
                    1.0f,
                    ALLEGRO_PLAYMODE_ONCE,
                    nullptr);
            }
        }

        // Detener animacion de caminata
        fotograma = 0;
        contadorAnimacion = 0;

        return;
    }

    // =====================================
    // MOVIMIENTO ALEATORIO
    // =====================================

    // Caminar libremente cuando no detecta al jugador
    if (distancia > radio)
    {
        if (pasos <= 0)
        {
            // Elegir una direccion aleatoria
            int rumbo = std::rand() % 4;

            dxLibre = (rumbo == 0) - (rumbo == 1);
            dyLibre = (rumbo == 2) - (rumbo == 3);

            pasos = 60 + std::rand() % 90;
        }

        pasos--;

        dx = dxLibre;
        dy = dyLibre;
    }

    float longitud = std::hypot(dx, dy);

    // Guardar posicion anterior
    float xAnterior = x;
    float yAnterior = y;

    // =====================================
    // MOVIMIENTO Y PERSECUCION
    // =====================================

    if (longitud > 0)
    {
        // Aumentar velocidad al detectar al jugador
        float v = distancia <= radio
            ? velocidad
            : velocidad * 0.45f;

        // Actualizar posicion y respetar limites
        x = std::max(
            0.0f,
            std::min(1130.0f, x + dx / longitud * v));

        y = std::max(
            0.0f,
            std::min(730.0f, y + dy / longitud * v));

        // Cambiar direccion del alien
        if (std::abs(dx) > std::abs(dy))
        {
            // Izquierda o derecha
            direccion = dx < 0 ? 2 : 3;
        }
        else
        {
            // Atras o frente
            direccion = dy < 0 ? 1 : 0;
        }
    }

    // Comprobar si realmente esta caminando
    bool caminando =
        x != xAnterior || y != yAnterior;

    // =====================================
    // ANIMACION DE CAMINATA
    // =====================================

    if (caminando)
    {
        contadorAnimacion++;

        // Cambiar fotograma cada ocho ciclos
        if (contadorAnimacion >= 8)
        {
            fotograma = (fotograma + 1) % 3;

            contadorAnimacion = 0;
        }

        // =================================
        // SONIDO DE PASOS DEL SLIME
        // =================================

        if (sonidoPaso &&
            distancia < 350 &&
            contadorSonido <= 0)
        {
            // Aumentar volumen conforme se acerca
            float volumen =
                0.40f * (1.0f - distancia / 350.0f);

            volumen = std::max(0.0f, volumen);

            // Variar ligeramente el tono
            // para evitar sonidos repetitivos
            float tono =
                0.90f + (std::rand() % 21) / 100.0f;

            al_play_sample(
                sonidoPaso,
                volumen,
                0.0f,
                tono,
                ALLEGRO_PLAYMODE_ONCE,
                nullptr);

            // Reproducir cada 0.4 segundos
            contadorSonido = 24;
        }
    }
    else
    {
        // Regresar a la imagen de reposo
        fotograma = 0;
        contadorAnimacion = 0;
        contadorSonido = 0;
    }
}

// =====================================
// DIBUJAR AL ALIEN
// =====================================

void Alien::dibujar() const
{
    // Seleccionar imagen segun direccion y animacion
    ALLEGRO_BITMAP* imagen =
        imagenes[direccion][fotograma];

    if (imagen)
    {
        // Dibujar alien de 70 x 70 pixeles
        al_draw_scaled_bitmap(
            imagen,
            0,
            0,
            al_get_bitmap_width(imagen),
            al_get_bitmap_height(imagen),
            x,
            y,
            70,
            70,
            0);
    }
    else
    {
        // Mostrar circulo verde si falta una imagen
        al_draw_filled_circle(
            x + 35,
            y + 35,
            25,
            al_map_rgb(120, 220, 100));
    }
}
