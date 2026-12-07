#include "Consumible.h"
#include "Jugador.h"
#include <iostream>

using namespace std;

// Constructor de la clase derivada
Consumible::Consumible(int identificador,
                       string nombre,
                       string descripcion,
                       string tipoRecurso,
                       float cantidadRecuperacion)
    : Objeto(identificador, nombre, descripcion)
{
    this->tipoRecurso = tipoRecurso;
    this->cantidadRecuperacion = cantidadRecuperacion;
}

// Obtener el tipo de recurso
string Consumible::obtenerTipoRecurso() const
{
    return tipoRecurso;
}

// Obtener la cantidad de recuperacion
float Consumible::obtenerCantidadRecuperacion() const
{
    return cantidadRecuperacion;
}

// Utilizar el consumible
bool Consumible::usar(Jugador& jugador)
{
    if (!jugador.estaVivo() || cantidadRecuperacion <= 0)
        return false;

    // Recuperar salud
    if (tipoRecurso == "salud")
    {
        if (jugador.obtenerSalud() >= 100)
            return false;

        jugador.recuperarSalud(cantidadRecuperacion);

        cout << "Salud recuperada" << endl;

        return true;
    }

    // Recuperar oxigeno
    else if (tipoRecurso == "oxigeno")
    {
        if (jugador.obtenerOxigeno() >= 100)
            return false;

        jugador.recuperarOxigeno(cantidadRecuperacion);

        cout << "Oxigeno recuperado" << endl;

        return true;
    }

    return false;
}