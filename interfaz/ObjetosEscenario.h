#ifndef OBJETOSESCENARIO_H
#define OBJETOSESCENARIO_H

#include <allegro5/allegro.h>
#include "Jugador.h"
#include "../logica/Mision.h"
#include "Herramienta.h"
#include "Consumible.h"
#include "TablaHash.h"

struct ObjetoEscenario
{
    int identificador;
    float x;
    float y;
    bool recogido;
    ALLEGRO_BITMAP* imagen;
};

class ObjetosEscenario
{
private:

    static const int CANTIDAD = 14;

    ObjetoEscenario objetos[CANTIDAD];


    Herramienta llave;
    Herramienta fusible;
    Herramienta tarjeta;
    Herramienta antena;
    Herramienta muestra1;
    Herramienta muestra2;
    Herramienta muestra3;
    Herramienta caja1;
    Herramienta caja2;
    Herramienta caja3;
    Herramienta modulo;
    Herramienta componente;

    Consumible botiquin;
    Consumible filtro;

    TablaHash tabla;

public:

    ObjetosEscenario();
    ~ObjetosEscenario();

    ObjetosEscenario(const ObjetosEscenario&) = delete;
    ObjetosEscenario& operator=(const ObjetosEscenario&) = delete;

    bool cargar();

    void dibujar() const;
    
    bool recoger(Jugador& jugador);

    void reiniciar();
    void reiniciar(const vector<Mision>& misiones);
    
    ALLEGRO_BITMAP* obtenerImagen(int identificador) const;

    void liberar();
};

#endif