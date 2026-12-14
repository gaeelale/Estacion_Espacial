#ifndef INVENTARIO_VISUAL_H
#define INVENTARIO_VISUAL_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "Inventario.h"

class InventarioVisual
{
private:

    static const int CANTIDAD = 14;
    static const int CASILLAS = 10;

    ALLEGRO_BITMAP* imagenes[CANTIDAD];
    int seleccionado;

    int obtenerTipo(int id) const;

public:

    InventarioVisual();
    ~InventarioVisual();

    bool cargar();

    void dibujar(const Inventario& inventario,
                 ALLEGRO_FONT* fuente);

    void seleccionar(int posicion);

    int obtenerSeleccionado() const;

    Objeto* obtenerObjetoSeleccionado(const Inventario& inventario) const;

    void liberar();
};

#endif