#include "Personajes.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <iostream>

using namespace std;

// Constructor
Personajes::Personajes()
{
    for (int i = 0; i < TOTAL_PERSONAJES; i++)
    {
        for (int j = 0; j < DIRECCIONES; j++)
        {
            for (int k = 0; k < FOTOGRAMAS; k++)
            {
                imagenes[i][j][k] = nullptr;
            }
        }
    }
}

// Cargar las 72 imagenes
bool Personajes::cargarImagenes()
{
    string direcciones[DIRECCIONES] = {
        "frente",
        "espalda",
        "izquierda",
        "derecha"
    };

    for (int i = 0; i < TOTAL_PERSONAJES; i++)
    {
        for (int j = 0; j < DIRECCIONES; j++)
        {
            for (int k = 0; k < FOTOGRAMAS; k++)
            {
                string ruta = "imagenes/" +
                    nombres[i] + "/" +
                    direcciones[j] + "_" +
                    to_string(k + 1) + ".png";

                imagenes[i][j][k] =
                    al_load_bitmap(ruta.c_str());

                if (imagenes[i][j][k] == nullptr)
                {
                    cout << "Error al cargar: "
                         << ruta << endl;

                    return false;
                }
            }
        }
    }

    return true;
}

// Dibujar un personaje
void Personajes::dibujarPersonaje(
    int personaje, int direccion,
    int fotograma, float x, float y,
    float ancho, float alto)
{
    if (personaje < 0 ||
        personaje >= TOTAL_PERSONAJES ||
        direccion < 0 ||
        direccion >= DIRECCIONES ||
        fotograma < 0 ||
        fotograma >= FOTOGRAMAS)
    {
        return;
    }

    ALLEGRO_BITMAP* imagen =
        imagenes[personaje][direccion][fotograma];

    if (imagen != nullptr)
    {
        al_draw_scaled_bitmap(
            imagen,
            0, 0,
            al_get_bitmap_width(imagen),
            al_get_bitmap_height(imagen),
            x, y,
            ancho, alto,
            0
        );
    }
}

// Dibujar la pantalla de seleccion
void Personajes::dibujarSeleccion(
    ALLEGRO_FONT* fuente, int mx, int my)
{
    al_draw_text(
        fuente,
        al_map_rgb(255, 255, 255),
        600, 70,
        ALLEGRO_ALIGN_CENTER,
        "SELECCIONA TU PERSONAJE"
    );

    for (int i = 0; i < TOTAL_PERSONAJES; i++)
    {
        int columna = i % 3;
        int fila = i / 3;

        int x = 240 + columna * 260;
        int y = 120 + fila * 220;

        bool encima =
            mx >= x && mx <= x + 200 &&
            my >= y && my <= y + 190;

        ALLEGRO_COLOR color;

        if (encima)
            color = al_map_rgb(195, 175, 230);
        else
            color = al_map_rgb(65, 60, 95);

        al_draw_filled_rounded_rectangle(
            x, y,
            x + 200, y + 190,
            12, 12, color
        );

        dibujarPersonaje(
            i, 0, 0,
            x + 40, y + 10,
            120, 140
        );

        al_draw_text(
            fuente,
            al_map_rgb(255, 255, 255),
            x + 100, y + 165,
            ALLEGRO_ALIGN_CENTER,
            nombres[i].c_str()
        );
    }
}

// Detectar el personaje seleccionado
int Personajes::seleccionar(int mx, int my)
{
    for (int i = 0; i < TOTAL_PERSONAJES; i++)
    {
        int x = 240 + (i % 3) * 260;
        int y = 120 + (i / 3) * 220;

        if (mx >= x && mx <= x + 200 &&
            my >= y && my <= y + 190)
        {
            return i;
        }
    }

    return -1;
}

// Obtener el nombre del personaje
string Personajes::obtenerNombre(int personaje)
{
    if (personaje >= 0 &&
        personaje < TOTAL_PERSONAJES)
    {
        return nombres[personaje];
    }

    return "";
}

// Destructor: liberar las imagenes
Personajes::~Personajes()
{
    for (int i = 0; i < TOTAL_PERSONAJES; i++)
    {
        for (int j = 0; j < DIRECCIONES; j++)
        {
            for (int k = 0; k < FOTOGRAMAS; k++)
            {
                if (imagenes[i][j][k] != nullptr)
                {
                    al_destroy_bitmap(
                        imagenes[i][j][k]
                    );
                }
            }
        }
    }
}