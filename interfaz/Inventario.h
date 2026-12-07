#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "Objeto.h"

// Nodo de la lista enlazada
struct NodoInventario
{
    Objeto* objeto;
    NodoInventario* siguiente;
};

// Clase Inventario
class Inventario
{
private:

    NodoInventario* cabeza;
    int cantidad;

public:

    // Constructor
    Inventario();

    // Destructor
    ~Inventario();

    // Evitar copias incorrectas de la lista
    Inventario(const Inventario&) = delete;
    Inventario& operator=(const Inventario&) = delete;

    // Agregar un objeto
    bool agregar(Objeto* objeto);

    // Buscar un objeto por identificador
    Objeto* buscar(int identificador) const;

    // Eliminar un objeto
    bool eliminar(int identificador);

    // Obtener un objeto por posicion
    Objeto* obtenerObjeto(int posicion) const;

    // Mostrar los objetos
    void mostrar() const;

    // Obtener cantidad de objetos
    int obtenerCantidad() const;

    // Comprobar si esta vacio
    bool estaVacio() const;

    // Vaciar el inventario
    void limpiar();
};

#endif