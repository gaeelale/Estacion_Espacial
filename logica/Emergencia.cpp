#include "Emergencia.h"

// Constructor por defecto
Emergencia::Emergencia()
{
    idMision = 0;
    nombre = "";
    prioridad = 0;
    activa = false;
}

// Constructor con parametros
Emergencia::Emergencia(int idMision, string nombre,
                       int prioridad)
{
    this->idMision = idMision;
    this->nombre = nombre;
    this->prioridad = prioridad;
    this->activa = true;
}

// Obtener el identificador de la mision
int Emergencia::obtenerIdMision() const
{
    return idMision;
}

// Obtener el nombre
string Emergencia::obtenerNombre() const
{
    return nombre;
}

// Obtener la prioridad
int Emergencia::obtenerPrioridad() const
{
    return prioridad;
}

// Verificar si la emergencia sigue activa
bool Emergencia::estaActiva() const
{
    return activa;
}

// Resolver la emergencia
void Emergencia::resolver()
{
    activa = false;
}

// Activar nuevamente la emergencia
void Emergencia::activar()
{
    activa = true;
}

// Comparar si una emergencia tiene menor prioridad
bool Emergencia::operator<(const Emergencia& otra) const
{
    return prioridad < otra.prioridad;
}

// Comparar si una emergencia tiene mayor prioridad
bool Emergencia::operator>(const Emergencia& otra) const
{
    return prioridad > otra.prioridad;
}