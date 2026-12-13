#ifndef PERSONAJES_H
#define PERSONAJES_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <string>

using namespace std;

const int TOTAL_PERSONAJES = 6;
const int DIRECCIONES = 4;
const int FOTOGRAMAS = 3;

// Clase para administrar las imagenes
class Personajes
{
private:
    ALLEGRO_BITMAP* imagenes[TOTAL_PERSONAJES]
                            [DIRECCIONES]
                            [FOTOGRAMAS];

    string nombresVisibles[TOTAL_PERSONAJES] = {"Milo", "Luna", "Biscuit", "Pipo", "Cosmo", "Mochi"};

    string nombres[TOTAL_PERSONAJES] = {
        "conejito",
        "gatito",
        "osito",
        "patito",
        "perrito",
        "ranita"
    };

public:
    Personajes();

    bool cargarImagenes();

    void dibujarSeleccion(ALLEGRO_FONT* fuente,
                          int mx, int my);

    int seleccionar(int mx, int my);

    void dibujarPersonaje(int personaje,
                          int direccion,
                          int fotograma,
                          float x, float y,
                          float ancho, float alto);

    string obtenerNombre(int personaje);

    ~Personajes();
};

#endif