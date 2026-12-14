#include "PanelMisiones.h"

// Constructor
PanelMisiones::PanelMisiones()
{
    visible = false;
}

// Cambiar la visibilidad del panel
void PanelMisiones::alternar()
{
    visible = !visible;
}

// Consultar si el panel esta abierto
bool PanelMisiones::estaVisible() const
{
    return visible;
}

// Dibujar el panel grafico
void PanelMisiones::dibujar(
    ALLEGRO_FONT* fuente,
    const vector<Mision>& misiones,
    const Monticulo& emergencias,
    const Inventario& inventario,
    int ancho,
    int alto) const
{
    if (!visible || !fuente)
    {
        return;
    }

    // Colores del panel
    ALLEGRO_COLOR fondo = al_map_rgb(25, 29, 48);
    ALLEGRO_COLOR tarjeta = al_map_rgb(42, 46, 68);
    ALLEGRO_COLOR morado = al_map_rgb(216, 198, 239);
    ALLEGRO_COLOR blanco = al_map_rgb(245, 235, 255);
    ALLEGRO_COLOR verde = al_map_rgb(181, 217, 199);
    ALLEGRO_COLOR rosa = al_map_rgb(237, 169, 186);
    ALLEGRO_COLOR amarillo = al_map_rgb(232, 208, 169);

    // Dimensiones y posicion del panel
    float panelAncho = 680;
    float panelAlto = 80 + 105 * misiones.size() + 80;

    float x = (ancho - panelAncho) / 2;
    float y = (alto - panelAlto) / 2;

    // Oscurecer el escenario
    al_draw_filled_rectangle(
        0, 0, ancho, alto,
        al_premul_rgba(0, 0, 0, 150)
    );

    // Fondo del panel
    al_draw_filled_rounded_rectangle(
        x, y,
        x + panelAncho,
        y + panelAlto,
        15, 15, fondo
    );

    // Borde
    al_draw_rounded_rectangle(
        x, y,
        x + panelAncho,
        y + panelAlto,
        15, 15, morado, 2
    );

    // Titulo
    al_draw_text(
        fuente, morado,
        x + 20, y + 20,
        0, "GALAXY ESCAPE / REGISTRO DE MISIONES"
    );

    // Contar las misiones completadas
    int completadas = 0;

    for (const Mision& mision : misiones)
    {
        if (mision.estaCompletada())
        {
            completadas++;
        }
    }

    // Mostrar progreso numerico
    al_draw_textf(
        fuente, blanco,
        x + panelAncho - 20, y + 20,
        ALLEGRO_ALIGN_RIGHT,
        "%d/%d",
        completadas, (int)misiones.size()
    );

    // Barra de progreso
    float progreso = 0;

    if (!misiones.empty())
    {
        progreso = (float)completadas / misiones.size();
    }

    al_draw_filled_rounded_rectangle(
        x + 20, y + 50,
        x + panelAncho - 20, y + 62,
        5, 5, tarjeta
    );

    if (progreso > 0)
    {
        al_draw_filled_rounded_rectangle(
            x + 20, y + 50,
            x + 20 + (panelAncho - 40) * progreso,
            y + 62,
            5, 5, verde
        );
    }

    // Obtener la emergencia de mayor prioridad
    int idPrioritaria = -1;

    if (!emergencias.estaVacio())
    {
        idPrioritaria =
            emergencias.obtenerMaximo().obtenerIdMision();
    }

    // Dibujar cada mision
    float posicionY = y + 80;

    for (const Mision& mision : misiones)
    {
        bool prioritaria =
            mision.obtenerId() == idPrioritaria &&
            !mision.estaCompletada();

        // Fondo de la tarjeta
        al_draw_filled_rounded_rectangle(
            x + 20, posicionY,
            x + panelAncho - 20, posicionY + 95,
            10, 10, tarjeta
        );

        al_draw_filled_rounded_rectangle(x+24,posicionY+12,x+29,posicionY+83,2,2, mision.estaCompletada()?verde:(prioritaria?rosa:morado));
        // Resaltar la emergencia prioritaria
        if (prioritaria)
        {
            al_draw_rounded_rectangle(
                x + 20, posicionY,
                x + panelAncho - 20, posicionY + 95,
                10, 10, rosa, 2
            );
        }

        // Nombre de la mision
        al_draw_text(
            fuente, blanco,
            x + 35, posicionY + 12,
            0, mision.obtenerNombre().c_str()
        );

        // Zona de la nave
        al_draw_textf(
            fuente, morado,
            x + 35, posicionY + 32,
            0, "Zona: %s",
            mision.obtenerZona().c_str()
        );

        // Estado de la mision
        if (mision.estaCompletada())
        {
            al_draw_text(
                fuente, verde,
                x + 35, posicionY + 57,
                0, "COMPLETADA"
            );
        }
        else if (prioritaria)
        {
            al_draw_text(
                fuente, rosa,
                x + 35, posicionY + 57,
                0, "EMERGENCIA PRIORITARIA"
            );
        }
        else
        {
            al_draw_text(
                fuente, amarillo,
                x + 35, posicionY + 57,
                0, "PENDIENTE"
            );
        }

        if (!mision.estaCompletada())
            al_draw_textf(fuente, blanco, x + 35, posicionY + 76, 0,
                "Objetos: %d/%d | G: Entregar en zona",
                mision.contarObjetos(inventario),
                (int)mision.obtenerRequisitos().size());
        posicionY += 105;
    }

    // Estado de la evacuacion
    if (todasCompletadas(misiones))
    {
        al_draw_text(
            fuente, verde,
            x + panelAncho / 2, y + panelAlto - 58,
            ALLEGRO_ALIGN_CENTER,
            "EVACUACION DESBLOQUEADA"
        );
    }
    else
    {
        al_draw_text(
            fuente, rosa,
            x + panelAncho / 2, y + panelAlto - 58,
            ALLEGRO_ALIGN_CENTER,
            "EVACUACION BLOQUEADA"
        );
    }

    // Instrucciones
    al_draw_text(
        fuente, morado,
        x + panelAncho / 2, y + panelAlto - 27,
        ALLEGRO_ALIGN_CENTER,
        "[ M ] Cerrar panel"
    );
}