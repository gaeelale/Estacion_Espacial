#ifndef CONSUMIBLE_H
#define CONSUMIBLE_H

#include "Objeto.h"

// Clase derivada de Objeto
class Consumible : public Objeto
{
private:

    string tipoRecurso;
    float cantidadRecuperacion;

public:

    // Constructor
    Consumible(int identificador,
               string nombre,
               string descripcion,
               string tipoRecurso,
               float cantidadRecuperacion);

    // Metodos de acceso
    string obtenerTipoRecurso() const;

    float obtenerCantidadRecuperacion() const;

    // Sobrescribir el metodo virtual
    bool usar(Jugador& jugador) override;
};

#endif