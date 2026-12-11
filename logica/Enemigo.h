#ifndef ENEMIGO_H
#define ENEMIGO_H

class Jugador;
class Mapa;

class Enemigo {
protected:
    float x = 0, y = 0;
    
public:
    virtual ~Enemigo();
    virtual void actualizar(Jugador& jugador, const Mapa& mapa) = 0;
    virtual void dibujar() const = 0;
};

#endif