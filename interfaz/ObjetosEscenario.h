#ifndef OBJETOSESCENARIO_H
#define OBJETOSESCENARIO_H

#include <allegro5/allegro.h>
#include "Jugador.h"
#include "Herramienta.h"
#include "Consumible.h"
#include "TablaHash.h"

// Representa un objeto colocado en el escenario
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

    static const int CANTIDAD = 5;

    ObjetoEscenario objetos[CANTIDAD];

    // Objetos disponibles en el videojuego
    Herramienta llave;
    Herramienta fusible;
    Herramienta tarjeta;

    Consumible botiquin;
    Consumible filtro;

    // Tabla hash para localizar los objetos
    TablaHash tabla;

public:

    // Constructor y destructor
    ObjetosEscenario();
    ~ObjetosEscenario();

    // Evitar copias de los recursos
    ObjetosEscenario(const ObjetosEscenario&) = delete;
    ObjetosEscenario& operator=(const ObjetosEscenario&) = delete;

    // Cargar las imagenes
    bool cargar();

    // Dibujar los objetos
    void dibujar() const;

    // Recoger un objeto cercano
    bool recoger(Jugador& jugador);

    // Reiniciar los objetos
    void reiniciar();

    // Obtener imagen mediante identificador
    ALLEGRO_BITMAP* obtenerImagen(int identificador) const;

    // Liberar las imagenes
    void liberar();
};

#endif