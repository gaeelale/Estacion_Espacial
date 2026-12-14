#include "Objeto.h"

// Constructor
Objeto::Objeto(int identificador,
               string nombre,
               string descripcion)
{
    this->identificador = identificador;
    this->nombre = nombre;
    this->descripcion = descripcion;
}

// Destructor virtual
Objeto::~Objeto()
{
}

// Obtener identificador
int Objeto::obtenerIdentificador() const
{
    return identificador;
}

// Obtener nombre
string Objeto::obtenerNombre() const
{
    return nombre;
}

// Obtener descripcion
string Objeto::obtenerDescripcion() const
{
    return descripcion;
}

// Comparar dos objetos por su identificador
bool Objeto::operator==(const Objeto& otro) const
{
    return identificador == otro.identificador;
}