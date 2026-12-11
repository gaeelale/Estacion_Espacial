#ifndef PANELMISIONES_H
#define PANELMISIONES_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "../logica/Mision.h"
#include "../estructuras/Monticulo.h"

class PanelMisiones
{
private:
    bool visible;

public:
    PanelMisiones();

    // Abrir o cerrar el panel
    void alternar();

    // Consultar su visibilidad
    bool estaVisible() const;

    // Dibujar las misiones activas
    void dibujar(
        ALLEGRO_FONT* fuente,
        const vector<Mision>& misiones,
        const Monticulo& emergencias,
        const Inventario& inventario,
        int ancho,
        int alto
    ) const;
};

#endif