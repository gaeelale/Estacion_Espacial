
#include "Alien.h"
#include "../interfaz/Jugador.h"
#include "../mapa/mapa.h"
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

void Alien::iniciar(const Jugador& jugador, int zona, const Mapa& mapa){
    const float offsetX = 14.0f;
    const float offsetY = 34.0f;
    const float ancho = 20.0f;
    const float alto = 12.0f;

    bool posicionEncontrada = false;
    auto fueraDeEvacuacion = [&](float px, float py) {
        return mapa.obtenerHabitacionEn(px + 24, py + 40) != 1760;
    };

    // Dividir el mapa en ocho zonas
    int columnaZona = zona % 4;
    int filaZona = zona / 4;

    float minX = columnaZona * 400.0f;
    float maxX = (columnaZona + 1) * 400.0f - TAM_ALIEN;

    float minY = filaZona * 560.0f;
    float maxY = (filaZona + 1) * 560.0f - TAM_ALIEN;

    for (int intento = 0; intento < 500; intento++){
        float candidatoX = minX + std::rand() % (static_cast<int>(maxX - minX) + 1);
        float candidatoY = minY + std::rand() % (static_cast<int>(maxY - minY) + 1);
        float distanciaJugador = std::hypot(
            candidatoX + TAM_ALIEN / 2 - jugador.obtenerX() - 16,
            candidatoY + TAM_ALIEN / 2 - jugador.obtenerY() - 16);

        if (distanciaJugador >= 180 && fueraDeEvacuacion(candidatoX, candidatoY) && mapa.puedeCaminar(
                candidatoX + offsetX, candidatoY + offsetY,
                ancho, alto)){
            x = candidatoX;
            y = candidatoY;
            posicionEncontrada = true;
            break;
        }
    }

    if (!posicionEncontrada){
        for (int fila = 0; fila < FILAS && !posicionEncontrada; fila++){
            for (int columna = 0; columna < COLUMNAS; columna++){
                float candidatoX = columna * TAM_TILE;
                float candidatoY = fila * TAM_TILE - 24.0f;

                if (candidatoX > 1552 || candidatoY < 0 || candidatoY > 1072){
                    continue;
                }

                float distanciaJugador = std::hypot(
                    candidatoX + TAM_ALIEN / 2 - jugador.obtenerX() - 16,
                    candidatoY + TAM_ALIEN / 2 - jugador.obtenerY() - 16);

                if (distanciaJugador >= 180 && fueraDeEvacuacion(candidatoX, candidatoY) && mapa.puedeCaminar( // moverlo a 180px del jugador
                        candidatoX + offsetX, candidatoY + offsetY,
                        ancho, alto)){
                    x = candidatoX;
                    y = candidatoY;
                    posicionEncontrada = true;
                    break;
                }
            }
        }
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

void Alien::actualizar(Jugador& jugador, const Mapa& mapa){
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
    float dx = jugador.obtenerX() + 16 - (x + TAM_ALIEN / 2);
    float dy = jugador.obtenerY() + 16 - (y + TAM_ALIEN / 2);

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
        float movimientoX = (dx / longitud) * v;
        float movimientoY = (dy / longitud) * v;

        float nuevaX = std::max(0.0f, std::min(1552.0f, x + movimientoX));
        float nuevaY = std::max(0.0f, std::min(1072.0f, y + movimientoY));

        // colisión del alien
        const float offsetX = 14.0f;
        const float offsetY = 34.0f;
        const float ancho = 20.0f;
        const float alto = 12.0f;

        if (mapa.puedeCaminar(nuevaX + offsetX, y + offsetY,
                              ancho, alto)){
            x = nuevaX;
        }

        if (mapa.puedeCaminar(x + offsetX, nuevaY + offsetY,
                              ancho, alto)){
            y = nuevaY;
        }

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
        // Dibujar alien de 48 x 48 pixeles
        al_draw_scaled_bitmap(
            imagen,
            0,
            0,
            al_get_bitmap_width(imagen),
            al_get_bitmap_height(imagen),
            x,
            y,
            TAM_ALIEN,
            TAM_ALIEN,
            0);
    }
    else
    {
        // Mostrar circulo verde si falta una imagen
        al_draw_filled_circle(
            x + TAM_ALIEN / 2,
            y + TAM_ALIEN / 2,
            18,
            al_map_rgb(120, 220, 100));
    }
}
