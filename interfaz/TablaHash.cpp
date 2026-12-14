#include "TablaHash.h"
#include <iostream>

using namespace std;

// Constructor
TablaHash::TablaHash()
{
    cantidad = 0;

    // Inicializar todas las posiciones
    for (int i = 0; i < TAMANIO; i++)
    {
        tabla[i] = nullptr;
    }
}

// Destructor
TablaHash::~TablaHash()
{
    limpiar();
}

// Funcion hash mediante el metodo modular
int TablaHash::calcularIndice(int identificador) const
{
    return ((identificador % TAMANIO) + TAMANIO) % TAMANIO;
}

// Insertar un objeto
bool TablaHash::insertar(Objeto* objeto)
{
    if (objeto == nullptr)
        return false;

    int id = objeto->obtenerIdentificador();

    // Evitar identificadores repetidos
    if (buscar(id) != nullptr)
        return false;

    // Calcular la posicion
    int indice = calcularIndice(id);

    // Crear un nuevo nodo
    NodoHash* nuevo = new NodoHash;

    nuevo->objeto = objeto;

    // Encadenamiento para resolver colisiones
    nuevo->siguiente = tabla[indice];

    tabla[indice] = nuevo;

    cantidad++;

    return true;
}

// Buscar un objeto mediante su identificador
Objeto* TablaHash::buscar(int identificador) const
{
    int indice = calcularIndice(identificador);

    NodoHash* actual = tabla[indice];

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

// Eliminar un objeto
bool TablaHash::eliminar(int identificador)
{
    int indice = calcularIndice(identificador);

    NodoHash* actual = tabla[indice];
    NodoHash* anterior = nullptr;

    while (actual != nullptr)
    {
        if (actual->objeto->obtenerIdentificador()
            == identificador)
        {
            if (anterior == nullptr)
            {
                tabla[indice] = actual->siguiente;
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

// Mostrar el contenido de la tabla
void TablaHash::mostrar() const
{
    cout << "=== TABLA HASH ===" << endl;

    for (int i = 0; i < TAMANIO; i++)
    {
        cout << "[" << i << "] -> ";

        NodoHash* actual = tabla[i];

        while (actual != nullptr)
        {
            cout << actual->objeto->obtenerNombre();

            cout << " (ID: "
                 << actual->objeto->obtenerIdentificador()
                 << ") -> ";

            actual = actual->siguiente;
        }

        cout << "nullptr" << endl;
    }
}

// Obtener cantidad de objetos
int TablaHash::obtenerCantidad() const
{
    return cantidad;
}

// Liberar memoria
void TablaHash::limpiar()
{
    for (int i = 0; i < TAMANIO; i++)
    {
        while (tabla[i] != nullptr)
        {
            NodoHash* temporal = tabla[i];

            tabla[i] = tabla[i]->siguiente;

            delete temporal;
        }
    }

    cantidad = 0;
}