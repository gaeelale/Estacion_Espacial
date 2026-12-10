#ifndef ENEMIGO_H
#define ENEMIGO_H
class Jugador;
class Enemigo {
protected:
    float x = 0, y = 0;
public:
    virtual ~Enemigo();
    virtual void actualizar(Jugador& jugador) = 0;
    virtual void dibujar() const = 0;
};
#endif
