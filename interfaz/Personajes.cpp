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
    const char* roles[] = {"Comunicaciones", "Navegacion", "Ingenieria", "Mantenimiento", "Pilotaje", "Exploracion"};
    const int colores[6][3] = {{216,190,245},{185,205,250},{236,205,176},{250,224,153},{174,218,244},{177,232,196}};
    al_draw_text(fuente, al_map_rgb(220,210,255), 600, 48, ALLEGRO_ALIGN_CENTER, "TRIPULACION / ELIGE TU ASTRONAUTA");
    for (int i=0; i<TOTAL_PERSONAJES; ++i) {
        int x=240+(i%3)*260, y=120+(i/3)*220;
        bool hover=mx>=x && mx<=x+200 && my>=y && my<=y+190;
        ALLEGRO_COLOR acento=al_map_rgb(colores[i][0],colores[i][1],colores[i][2]);
        al_draw_filled_rounded_rectangle(x,y+5,x+200,y+195,16,16,al_map_rgb(12,13,29));
        al_draw_filled_rounded_rectangle(x,y,x+200,y+190,16,16,al_map_rgb(39,43,68));
        al_draw_rounded_rectangle(x,y,x+200,y+190,16,16,acento,hover?3:1);
        al_draw_filled_circle(x+100,y+72,55,al_map_rgb(53,58,85));
        dibujarPersonaje(i,0,hover?(int)(al_get_time()*5)%3:0,x+40,y+12,120,120);
        al_draw_text(fuente,acento,x+100,y+135,ALLEGRO_ALIGN_CENTER,nombresVisibles[i].c_str());
        al_draw_text(fuente,al_map_rgb(220,224,240),x+100,y+155,ALLEGRO_ALIGN_CENTER,roles[i]);
        if(hover) al_draw_text(fuente,acento,x+100,y+173,ALLEGRO_ALIGN_CENTER,"CLICK PARA JUGAR");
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
        return nombresVisibles[personaje];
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