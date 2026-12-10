#include "InventarioVisual.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <iostream>

using namespace std;

// Constructor
InventarioVisual::InventarioVisual()
{
    seleccionado = 0;

    for (int i = 0; i < 5; i++)
    {
        imagenes[i] = nullptr;
    }
}

// Destructor
InventarioVisual::~InventarioVisual()
{
    liberar();
}

// Cargar las imagenes de los objetos
bool InventarioVisual::cargar()
{
    liberar();

    const char* rutas[5] =
    {
        "imagenes/Objetos/llave.png",
        "imagenes/Objetos/fusible.png",
        "imagenes/Objetos/tarjeta.png",
        "imagenes/Objetos/botiquin.png",
        "imagenes/Objetos/filtro.png"
    };

    for (int i = 0; i < 5; i++)
    {
        imagenes[i] = al_load_bitmap(rutas[i]);

        if (imagenes[i] == nullptr)
        {
            cout << "Error al cargar: "
                 << rutas[i] << endl;

            liberar();
            return false;
        }
    }

    return true;
}

// Dibujar el inventario
void InventarioVisual::dibujar(
    const Inventario& inventario,
    ALLEGRO_FONT* fuente)
{
    int inicioX = 432;
    int inicioY = 715;
    int tamanio = 55;
    int espacio = 15;

    // Panel flotante del inventario
    al_draw_filled_rounded_rectangle(415, 685, 785, 775, 12, 12,
        al_premul_rgba(25, 24, 47, 180));
    al_draw_rounded_rectangle(415, 685, 785, 775, 12, 12,
        al_premul_rgba(210, 190, 230, 150), 1.5f);

    al_draw_text(
        fuente,
        al_map_rgb(230, 210, 250),
        600, 695,
        ALLEGRO_ALIGN_CENTER,
        "INVENTARIO"
    );

    for (int i = 0; i < 5; i++)
    {
        int x = inicioX + i * (tamanio + espacio);
        int y = inicioY;

        // Fondo de la casilla
        al_draw_filled_rounded_rectangle(
            x, y,
            x + tamanio, y + tamanio,
            8, 8,
            i == seleccionado ? al_premul_rgba(110, 75, 110, 210) : al_premul_rgba(60, 55, 85, 180)
        );

        // Resaltar la casilla seleccionada
        if (i == seleccionado)
        {
            al_draw_rounded_rectangle(
                x, y,
                x + tamanio, y + tamanio,
                8, 8,
                al_map_rgb(245, 180, 220),
                3
            );
        }
        else
        {
            al_draw_rounded_rectangle(
                x, y,
                x + tamanio, y + tamanio,
                8, 8,
                al_map_rgb(120, 110, 150),
                1
            );
        }

        // Obtener el objeto de la lista enlazada
        Objeto* objeto = nullptr;

        if (i < inventario.obtenerCantidad())
        {
            objeto = inventario.obtenerObjeto(i);
        }

        // Dibujar la imagen del objeto
        if (objeto != nullptr)
        {
            int id = objeto->obtenerIdentificador();

            if (id >= 1 && id <= 5 &&
                imagenes[id - 1] != nullptr)
            {
                ALLEGRO_BITMAP* imagen = imagenes[id - 1];

                al_draw_scaled_bitmap(
                    imagen,
                    0, 0,
                    al_get_bitmap_width(imagen),
                    al_get_bitmap_height(imagen),
                    x + 10, y + 10,
                    35, 35,
                    0
                );
            }
        }

        // Numero de la casilla
        al_draw_textf(
            fuente,
            al_map_rgb(255, 255, 255),
            x + 5, y + 3,
            0,
            "%d", i + 1
        );
    }
}

// Seleccionar una casilla
void InventarioVisual::seleccionar(int posicion)
{
    if (posicion >= 0 && posicion < 5)
    {
        seleccionado = posicion;
    }
}

// Obtener la casilla seleccionada
int InventarioVisual::obtenerSeleccionado() const
{
    return seleccionado;
}

// Liberar las imagenes
void InventarioVisual::liberar()
{
    for (int i = 0; i < 5; i++)
    {
        if (imagenes[i] != nullptr)
        {
            al_destroy_bitmap(imagenes[i]);
            imagenes[i] = nullptr;
        }
    }
}