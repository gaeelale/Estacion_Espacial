#include "InventarioVisual.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <iostream>

using namespace std;

// Constructor
InventarioVisual::InventarioVisual()
{
    seleccionado = 0;

    for (int i = 0; i < CANTIDAD; i++)
    {
        imagenes[i] = nullptr;
    }
}

// Destructor
InventarioVisual::~InventarioVisual()
{
    liberar();
}

int InventarioVisual::obtenerTipo(int id) const
{
    if (id >= 1 && id <= 6)
        return id;

    if (id >= 7 && id <= 9)
        return 7;

    if (id >= 10 && id <= 12)
        return 8;

    if (id == 13)
        return 9;

    if (id == 14)
        return 10;

    return 0;
}

bool InventarioVisual::cargar()
{
    liberar();

    const char* rutas[CANTIDAD] =
    {
    "imagenes/objetos/llave.png",
    "imagenes/objetos/fusible.png",
    "imagenes/objetos/tarjeta.png",
    "imagenes/objetos/botiquin.png",
    "imagenes/objetos/filtro.png",
    "imagenes/objetos/antena.png",
    "imagenes/objetos/muestra.png",
    "imagenes/objetos/muestra.png",
    "imagenes/objetos/muestra.png",
    "imagenes/objetos/caja.png",
    "imagenes/objetos/caja.png",
    "imagenes/objetos/caja.png",
    "imagenes/objetos/modulo.png",
    "imagenes/objetos/componente.png"
    };

    for (int i = 0; i < CANTIDAD; i++)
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
    int inicioX = (1200 - (CASILLAS * 55 + (CASILLAS - 1) * 12)) / 2;
    int inicioY = 715;
    int tamanio = 55;
    int espacio = 12;

    // Fondo del HUD, centrado sobre el mapa
    al_draw_filled_rounded_rectangle(inicioX - 14, 685,
        1200 - inicioX + 14, 775, 14, 14,
        al_premul_rgba(25, 24, 47, 190));
    al_draw_rounded_rectangle(inicioX - 14, 685,
        1200 - inicioX + 14, 775, 14, 14,
        al_premul_rgba(210, 190, 230, 170), 1.5f);

    Objeto* grupos[CASILLAS] = {};
    int cantidades[CASILLAS] = {};

    for (int j = 0; j < inventario.obtenerCantidad(); j++)
{
    Objeto* objeto = inventario.obtenerObjeto(j);

    if (objeto != nullptr)
    {
        int tipo = obtenerTipo(objeto->obtenerIdentificador());

        if (tipo >= 1 && tipo <= CASILLAS)
        {
            int posicion = tipo - 1;

            if (grupos[posicion] == nullptr)
            {
                grupos[posicion] = objeto;
            }

            cantidades[posicion]++;
        }
    }
}

    al_draw_text(
        fuente,
        al_map_rgb(230, 210, 250),
        600, 695,
        ALLEGRO_ALIGN_CENTER,
        "INVENTARIO"
    );

    for (int i = 0; i < CASILLAS; i++)
    {
        int x = inicioX + i * (tamanio + espacio);
        int y = inicioY;

        // Fondo de la casilla
        al_draw_filled_rounded_rectangle(
            x, y,
            x + tamanio, y + tamanio,
            8, 8,
            i == seleccionado ? al_premul_rgba(115, 75, 110, 230) : al_premul_rgba(65, 60, 85, 190)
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

        // Obtener el objeto agrupado
        Objeto* objeto = grupos[i];

        // Dibujar la imagen del objeto
        if (objeto != nullptr)
        {
            int id = objeto->obtenerIdentificador();

            if (id >= 1 && id <= CANTIDAD &&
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

        // Mostrar cantidad de unidades
    if (cantidades[i] > 0)
    {
        al_draw_textf(
        fuente,
        al_map_rgb(255, 255, 255),
        x + tamanio - 5,
        y + tamanio - 15,
        ALLEGRO_ALIGN_RIGHT,
        "x%d", cantidades[i]
    );
}
        // Numero de la casilla
        al_draw_textf(
            fuente,
            al_map_rgb(255, 255, 255),
            x + 5, y + 3,
            0,
            "%d", (i + 1) % 10
        );
    }
}

// Seleccionar una casilla
void InventarioVisual::seleccionar(int posicion)
{
    if (posicion >= 0 && posicion < CASILLAS)
    {
        seleccionado = posicion;
    }
}

// Obtener la casilla seleccionada
int InventarioVisual::obtenerSeleccionado() const
{
    return seleccionado;
}

Objeto* InventarioVisual::obtenerObjetoSeleccionado(
    const Inventario& inventario) const
{
    for (int i = 0; i < inventario.obtenerCantidad(); i++)
    {
        Objeto* objeto = inventario.obtenerObjeto(i);

        if (objeto != nullptr)
        {
            int tipo = obtenerTipo(objeto->obtenerIdentificador());

            if (tipo == seleccionado + 1)
            {
                return objeto;
            }
        }
    }

    return nullptr;
}

// Liberar las imagenes
void InventarioVisual::liberar()
{
    for (int i = 0; i < CANTIDAD; i++)
    {
        if (imagenes[i] != nullptr)
        {
            al_destroy_bitmap(imagenes[i]);
            imagenes[i] = nullptr;
        }
    }
}