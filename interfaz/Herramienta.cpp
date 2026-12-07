#include "Herramienta.h"
#include "Jugador.h"
#include <iostream>

using namespace std;

// Constructor de la clase derivada
Herramienta::Herramienta(int identificador,
                         string nombre,
                         string descripcion,
                         string tipoReparacion)
    : Objeto(identificador, nombre, descripcion)
{
    this->tipoReparacion = tipoReparacion;
}

// Obtener el tipo de reparacion
string Herramienta::obtenerTipoReparacion() const
{
    return tipoReparacion;
}

// Utilizar la herramienta
bool Herramienta::usar(Jugador& jugador)
{
    if (!jugador.estaVivo())
        return false;

    cout << "Herramienta seleccionada: "
         << obtenerNombre() << endl;

    cout << "Funcion: "
         << tipoReparacion << endl;

    // Pendiente de conectar con los sistemas del juego
    return false;
}