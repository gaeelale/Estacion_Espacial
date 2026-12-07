#include "Inventario.h"
#include <iostream>

using namespace std;

// Constructor
Inventario::Inventario()
{
    cabeza = nullptr;
    cantidad = 0;
}

// Destructor
Inventario::~Inventario()
{
    limpiar();
}

// Agregar un objeto al inventario
bool Inventario::agregar(Objeto* objeto)
{
    if (objeto == nullptr)
        return false;

    // Evitar objetos repetidos
    if (buscar(objeto->obtenerIdentificador()) != nullptr)
        return false;

    // Crear un nuevo nodo
    NodoInventario* nuevo = new NodoInventario;

    nuevo->objeto = objeto;
    nuevo->siguiente = nullptr;

    // Si la lista esta vacia
    if (cabeza == nullptr)
    {
        cabeza = nuevo;
    }
    else
    {
        // Recorrer hasta el ultimo nodo
        NodoInventario* actual = cabeza;

        while (actual->siguiente != nullptr)
        {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }

    cantidad++;

    return true;
}

// Buscar un objeto por su identificador
Objeto* Inventario::buscar(int identificador) const
{
    NodoInventario* actual = cabeza;

    while (actual != nullptr)
    {
        if (actual->objeto->obtenerIdentificador()
            == identificador)
        {
            return actual->objeto;
        }

        actual = actual->siguiente;
    }

    return nullptr;
}

// Eliminar un objeto del inventario
bool Inventario::eliminar(int identificador)
{
    NodoInventario* actual = cabeza;
    NodoInventario* anterior = nullptr;

    while (actual != nullptr)
    {
        if (actual->objeto->obtenerIdentificador()
            == identificador)
        {
            // Eliminar el primer nodo
            if (anterior == nullptr)
            {
                cabeza = actual->siguiente;
            }
            else
            {
                anterior->siguiente = actual->siguiente;
            }

            delete actual;

            cantidad--;

            return true;
        }

        anterior = actual;
        actual = actual->siguiente;
    }

    return false;
}

// Obtener un objeto por su posicion
Objeto* Inventario::obtenerObjeto(int posicion) const
{
    if (posicion < 0 || posicion >= cantidad)
        return nullptr;

    NodoInventario* actual = cabeza;

    for (int i = 0; i < posicion; i++)
    {
        actual = actual->siguiente;
    }

    return actual->objeto;
}

// Mostrar los objetos del inventario
void Inventario::mostrar() const
{
    NodoInventario* actual = cabeza;

    if (estaVacio())
    {
        cout << "Inventario vacio" << endl;
        return;
    }

    cout << "=== INVENTARIO ===" << endl;

    while (actual != nullptr)
    {
        cout << "ID: "
             << actual->objeto->obtenerIdentificador()
             << endl;

        cout << "Nombre: "
             << actual->objeto->obtenerNombre()
             << endl;

        cout << "----------------------" << endl;

        actual = actual->siguiente;
    }
}

// Obtener cantidad de objetos
int Inventario::obtenerCantidad() const
{
    return cantidad;
}

// Comprobar si el inventario esta vacio
bool Inventario::estaVacio() const
{
    return cabeza == nullptr;
}

// Liberar todos los nodos
void Inventario::limpiar()
{
    while (cabeza != nullptr)
    {
        NodoInventario* temporal = cabeza;

        cabeza = cabeza->siguiente;

        delete temporal;
    }

    cantidad = 0;
}