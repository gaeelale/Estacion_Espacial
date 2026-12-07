#include "Mision.h"
#include <algorithm>
#include <random>

// Constructor por defecto
Mision::Mision()
{
    id = 0;
    zona = "";
    nombre = "";
    descripcion = "";
    prioridad = 0;
    completada = false;
}

// Constructor con parametros
Mision::Mision(int id, string zona, string nombre,
               string descripcion, int prioridad)
{
    this->id = id;
    this->zona = zona;
    this->nombre = nombre;
    this->descripcion = descripcion;
    this->prioridad = prioridad;
    this->completada = false;
}

// Obtener atributos de la mision
int Mision::obtenerId() const
{
    return id;
}

string Mision::obtenerZona() const
{
    return zona;
}

string Mision::obtenerNombre() const
{
    return nombre;
}

string Mision::obtenerDescripcion() const
{
    return descripcion;
}

int Mision::obtenerPrioridad() const
{
    return prioridad;
}

bool Mision::estaCompletada() const
{
    return completada;
}

// Marcar una mision como completada
void Mision::completar()
{
    completada = true;
}

// Restablecer el estado de la mision
void Mision::reiniciar()
{
    completada = false;
}

// Crear el catalogo de las ocho misiones
vector<Mision> crearMisiones()
{
    vector<Mision> misiones;

    misiones.push_back(Mision(
        1,
        "Sala de control",
        "Reiniciar computadora",
        "Encuentra la tarjeta de acceso y reinicia la computadora.",
        70
    ));

    misiones.push_back(Mision(
        2,
        "Comunicaciones",
        "Reparar antena",
        "Encuentra una antena y recupera la comunicacion.",
        80
    ));

    misiones.push_back(Mision(
        3,
        "Laboratorio",
        "Analizar muestras",
        "Recolecta tres muestras espaciales.",
        40
    ));

    misiones.push_back(Mision(
        4,
        "Oxigeno",
        "Reemplazar filtro",
        "Encuentra un filtro y restablece el oxigeno.",
        100
    ));

    misiones.push_back(Mision(
        5,
        "Almacen",
        "Recuperar suministros",
        "Encuentra tres cajas de suministros.",
        30
    ));

    misiones.push_back(Mision(
        6,
        "Reactor",
        "Reemplazar fusible",
        "Encuentra un fusible y restablece la energia.",
        90
    ));

    misiones.push_back(Mision(
        7,
        "Enfermeria",
        "Reparar equipo medico",
        "Encuentra un modulo medico y repara el equipo.",
        60
    ));

    misiones.push_back(Mision(
        8,
        "Evacuacion",
        "Reparar capsula",
        "Encuentra el componente necesario para reparar la capsula.",
        50
    ));

    return misiones;
}

// Seleccionar tres misiones aleatorias
vector<Mision> generarMisionesAleatorias()
{
    vector<Mision> misiones = crearMisiones();

    // Generador de numeros aleatorios
    static random_device rd;
    static mt19937 generador(rd());

    // Mezclar las ocho misiones
    shuffle(misiones.begin(), misiones.end(), generador);

    // Conservar solamente las primeras tres
    misiones.resize(3);

    return misiones;
}

// Verificar si todas las misiones fueron completadas
bool todasCompletadas(const vector<Mision>& misiones)
{
    if (misiones.empty())
    {
        return false;
    }

    for (const Mision& mision : misiones)
    {
        if (!mision.estaCompletada())
        {
            return false;
        }
    }

    return true;
}