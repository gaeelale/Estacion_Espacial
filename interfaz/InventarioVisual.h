#ifndef INVENTARIO_VISUAL_H
#define INVENTARIO_VISUAL_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "Inventario.h"

class InventarioVisual
{
private:

    ALLEGRO_BITMAP* imagenes[5];
    int seleccionado;

public:

    InventarioVisual();
    ~InventarioVisual();

    bool cargar();

    void dibujar(const Inventario& inventario,
                 ALLEGRO_FONT* fuente);

    void seleccionar(int posicion);

    int obtenerSeleccionado() const;

    void liberar();
};

#endif