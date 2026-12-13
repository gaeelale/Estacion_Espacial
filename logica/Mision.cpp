#include "Mision.h"
#include <algorithm>
#include "../interfaz/Inventario.h"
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
        "Busca la tarjeta en Laboratorio y entregala en Sala de control para abrir Evacuacion.",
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
        "Recolecta tres muestras y entregalas en el laboratorio.",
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
        "Recolecta tres cajas y entregalas en el almacen.",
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

// Seleccionar Sala de control y tres misiones aleatorias
vector<Mision> generarMisionesAleatorias()
{
    vector<Mision> misiones = crearMisiones();

    // Generador de numeros aleatorios
    static random_device rd;
    static mt19937 generador(rd());

    // Mezclar las siete misiones opcionales
    shuffle(misiones.begin() + 1, misiones.end(), generador);

    // Conservar la obligatoria y tres aleatorias
    misiones.resize(4);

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
// Requisitos por identificador de mision.
vector<int> Mision::obtenerRequisitos() const
{
    switch (id)
    {
        case 1: return {3};
        case 2: return {6};
        case 3: return {7, 8, 9};
        case 4: return {5};
        case 5: return {10, 11, 12};
        case 6: return {2};
        case 7: return {13};
        case 8: return {14};
        default: return {};
    }
}

int Mision::contarObjetos(const Inventario& inventario) const
{
    int cantidad = 0;
    for (int objeto : obtenerRequisitos())
        if (inventario.buscar(objeto)) cantidad++;
    return cantidad;
}

bool Mision::requiereObjeto(int identificador) const
{
    for (int objeto : obtenerRequisitos())
        if (objeto == identificador) return true;
    return false;
}

// Destinos en casillas transitables del mapa definitivo.
float Mision::obtenerDestinoX() const
{
    static const float destinos[] = {1392, 688, 688, 400, 1168, 432, 912, 976};
    return id >= 1 && id <= 8 ? destinos[id - 1] : 0.0f;
}

float Mision::obtenerDestinoY() const
{
    static const float destinos[] = {560, 432, 656, 336, 688, 624, 624, 336};
    return id >= 1 && id <= 8 ? destinos[id - 1] : 0.0f;
}

bool Mision::entregar(Inventario& inventario, float x, float y)
{
    if (completada) return false;
    float dx = x - obtenerDestinoX();
    float dy = y - obtenerDestinoY();
    if (dx * dx + dy * dy > 40.0f * 40.0f) return false;
    vector<int> requisitos = obtenerRequisitos();
    if (requisitos.empty()) return false;
    // Validar todos antes de retirar cualquiera.
    for (int objeto : requisitos)
        if (!inventario.buscar(objeto)) return false;
    for (int objeto : requisitos)
        inventario.eliminar(objeto);
    completar();
    return true;
}
