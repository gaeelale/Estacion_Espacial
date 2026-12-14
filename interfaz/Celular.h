#ifndef CELULAR_H
#define CELULAR_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "../estructuras/Grafo.h"

class Celular {
private:
    bool abierto;

    int destino;
    int habitacionActual;

    std::vector<int> ruta;
    std::vector<int> alcanzables;
    
    ALLEGRO_BITMAP* imagenCelular;
    ALLEGRO_FONT* fuente;

public:
    Celular();
    ~Celular();

    void alternar();
    void cerrar();
    void reiniciar();

    bool estaAbierto() const;

    void actualizar(int habitacion, const Grafo& grafo);

    void dibujar(const Grafo& grafo) const;

    bool procesarClick(int mouseX, int mouseY, const Grafo& grafo);
};

#endif