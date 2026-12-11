#include "Jugador.h"
#include <algorithm>
#include <cmath>

using namespace std;

// Constructor
Jugador::Jugador()
{
    nombre = "";
    personaje = 0;

    x = 100;
    y = 100;

    velocidad = 2.5f;

    salud = 100;
    oxigeno = 100;

    direccion = 0;
    fotograma = 0;
    contador = 0;
}

// Inicializar al jugador
void Jugador::iniciar(string nombre, int personaje)
{
    inventario.limpiar();
    this->nombre = nombre;
    this->personaje = personaje;

    x = 1310;
    y = 544;

    salud = 100;
    oxigeno = 100;

    direccion = 0;
    fotograma = 0;
    contador = 0;
}

// Movimiento del jugador
void Jugador::mover(bool arriba, bool abajo,
                    bool izquierda, bool derecha,
                    const Mapa& mapa)
{
    if (!estaVivo())
        return;

    float dx = 0;
    float dy = 0;

    if (arriba)
        dy -= 1;

    if (abajo)
        dy += 1;

    if (izquierda)
        dx -= 1;

    if (derecha)
        dx += 1;

    bool movimiento = dx != 0 || dy != 0;

    if (movimiento)
    {
        // Determinar la direccion
        if (dy < 0)
            direccion = 1;

        else if (dy > 0)
            direccion = 0;

        else if (dx < 0)
            direccion = 2;

        else if (dx > 0)
            direccion = 3;

        // Evitar mayor velocidad en diagonal
        float longitud = sqrt(dx * dx + dy * dy);

        float movimientoX = (dx / longitud) * velocidad;
        float movimientoY = (dy / longitud) * velocidad;

        const float offsetColisionX = 6;
        const float offsetColisionY = 20;
        const float anchoColision = 20;
        const float altoColision = 12;
        
        float nuevaX = max(0.0f, min(x + movimientoX, 1530.0f));

        if (mapa.puedeCaminar(nuevaX + offsetColisionX,
                                   y + offsetColisionY,
                              anchoColision, altoColision)){
            x = nuevaX;
        }

        float nuevaY = max(0.0f, min(y + movimientoY, 1050.0f));

        if (mapa.puedeCaminar(x + offsetColisionX,
                         nuevaY + offsetColisionY,
                         anchoColision, altoColision)){
            y = nuevaY;
        }

        // Controlar la animacion
        contador++;

        if (contador >= 8)
        {
            fotograma++;

            if (fotograma >= 3)
                fotograma = 0;

            contador = 0;
        }
    }
    else
    {
        // Imagen cuando no se mueve
        fotograma = 0;
        contador = 0;
    }
}

// Dibujar al jugador
void Jugador::dibujar(Personajes& personajes)
{
    personajes.dibujarPersonaje(
        personaje,
        direccion,
        fotograma,
        x - 8, y - 16,
        48, 48
    );
}

// Disminuir el oxigeno
void Jugador::reducirOxigeno(float cantidad)
{
    if (cantidad > 0)
        oxigeno = max(0.0f, oxigeno - cantidad);
}

// Disminuir la salud
void Jugador::recibirDanio(float cantidad)
{
    if (cantidad > 0)
        salud = max(0.0f, salud - cantidad);
}

// Recuperar salud
void Jugador::recuperarSalud(float cantidad)
{
    if (cantidad > 0)
        salud = min(100.0f, salud + cantidad);
}

// Recuperar oxigeno
void Jugador::recuperarOxigeno(float cantidad)
{
    if (cantidad > 0)
        oxigeno = min(100.0f, oxigeno + cantidad);
}

// Obtener nombre
string Jugador::obtenerNombre() const
{
    return nombre;
}

// Obtener personaje seleccionado
int Jugador::obtenerPersonaje() const
{
    return personaje;
}

// Obtener posicion horizontal
float Jugador::obtenerX() const
{
    return x;
}

// Obtener posicion vertical
float Jugador::obtenerY() const
{
    return y;
}

// Obtener salud
float Jugador::obtenerSalud() const
{
    return salud;
}

// Obtener oxigeno
float Jugador::obtenerOxigeno() const
{
    return oxigeno;
}

// Comprobar si el jugador sigue vivo
bool Jugador::estaVivo() const
{
    return salud > 0 && oxigeno > 0;
}

// Recoger un objeto y guardarlo en el inventario
bool Jugador::recogerObjeto(Objeto* objeto)
{
    return inventario.agregar(objeto);
}

// Utilizar un objeto del inventario
bool Jugador::utilizarObjeto(int identificador)
{
    // Buscar el objeto
    Objeto* objeto = inventario.buscar(identificador);

    // Comprobar si existe
    if (objeto == nullptr)
        return false;

    // Utilizar el objeto mediante polimorfismo
    if (objeto->usar(*this))
    {
        // Eliminar el objeto utilizado correctamente
        inventario.eliminar(identificador);

        return true;
    }

    return false;
}

// Obtener el inventario del jugador
Inventario& Jugador::obtenerInventario()
{
    return inventario;
}