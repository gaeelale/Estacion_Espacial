#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>
#include "Personajes.h"
#include "Inventario.h"
#include "../mapa/mapa.h"

using namespace std;

class Jugador
{
private:

    string nombre;       // Nombre del jugador
    int personaje;       // Personaje seleccionado

    float x;             // Posicion horizontal
    float y;             // Posicion vertical
    float velocidad;     // Velocidad de movimiento

    float salud;         // Salud del jugador
    float oxigeno;       // Oxigeno disponible
    Inventario inventario; // Inventario del jugador

    int direccion;       // Direccion del personaje
    int fotograma;       // Imagen de la animacion
    int contador;        // Control de la animacion

public:

    // Constructor
    Jugador();

    // Inicializar al jugador
    void iniciar(string nombre, int personaje);

    // Movimiento del jugador
    void mover(bool arriba, bool abajo,
               bool izquierda, bool derecha,
               const Mapa& mapa);

    // Mostrar al jugador
    void dibujar(Personajes& personajes);

    // Administrar recursos
    void reducirOxigeno(float cantidad);
    void recibirDanio(float cantidad);
    void recuperarSalud(float cantidad);
    void recuperarOxigeno(float cantidad);

    // Metodos de acceso
    string obtenerNombre() const;
    int obtenerPersonaje() const;

    float obtenerX() const;
    float obtenerY() const;

    float obtenerSalud() const;
    float obtenerOxigeno() const;

    bool estaVivo() const;
    // Administracion del inventario
    bool recogerObjeto(Objeto* objeto);
    bool utilizarObjeto(int identificador);
    Inventario& obtenerInventario();
};

#endif