#ifndef HERRAMIENTA_H
#define HERRAMIENTA_H

#include "Objeto.h"

// Clase derivada de Objeto
class Herramienta : public Objeto
{
private:

    string tipoReparacion;

public:

    // Constructor
    Herramienta(int identificador,
                string nombre,
                string descripcion,
                string tipoReparacion);

    // Obtener el tipo de reparacion
    string obtenerTipoReparacion() const;

    // Sobrescribir el metodo virtual
    bool usar(Jugador& jugador) override;
};

#endif