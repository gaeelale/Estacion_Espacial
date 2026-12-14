#include "Monticulo.h"
#include <iostream>
#include <utility>

using namespace std;

// Constructor
Monticulo::Monticulo()
{
}

// Subir un elemento hasta encontrar su posicion
void Monticulo::subir(int indice)
{
    while (indice > 0)
    {
        int padre = (indice - 1) / 2;

        if (datos[indice] > datos[padre])
        {
            swap(datos[indice], datos[padre]);

            indice = padre;
        }
        else
        {
            break;
        }
    }
}

// Bajar un elemento para mantener el orden
void Monticulo::bajar(int indice)
{
    int cantidad = datos.size();

    while (true)
    {
        int mayor = indice;
        int izquierdo = 2 * indice + 1;
        int derecho = 2 * indice + 2;

        // Comparar con el hijo izquierdo
        if (izquierdo < cantidad &&
            datos[izquierdo] > datos[mayor])
        {
            mayor = izquierdo;
        }

        // Comparar con el hijo derecho
        if (derecho < cantidad &&
            datos[derecho] > datos[mayor])
        {
            mayor = derecho;
        }

        // Si ya esta ordenado, terminar
        if (mayor == indice)
        {
            break;
        }

        swap(datos[indice], datos[mayor]);

        indice = mayor;
    }
}

// Insertar una nueva emergencia
void Monticulo::insertar(const Emergencia& emergencia)
{
    datos.push_back(emergencia);

    subir(datos.size() - 1);
}

// Eliminar la emergencia de mayor prioridad
void Monticulo::eliminarMaximo()
{
    if (estaVacio())
    {
        return;
    }

    datos[0] = datos.back();
    datos.pop_back();

    if (!estaVacio())
    {
        bajar(0);
    }
}

// Eliminar una emergencia por su ID
void Monticulo::eliminar(int idMision)
{
    for (int i = 0; i < (int)datos.size(); i++)
    {
        if (datos[i].obtenerIdMision() == idMision)
        {
            datos[i] = datos.back();
            datos.pop_back();

            if (i < (int)datos.size())
            {
                int padre = (i - 1) / 2;

                if (i > 0 && datos[i] > datos[padre])
                {
                    subir(i);
                }
                else
                {
                    bajar(i);
                }
            }

            return;
        }
    }
}

// Obtener la emergencia mas importante
Emergencia Monticulo::obtenerMaximo() const
{
    if (estaVacio())
    {
        return Emergencia();
    }

    return datos[0];
}

// Verificar si esta vacio
bool Monticulo::estaVacio() const
{
    return datos.empty();
}

// Obtener la cantidad de emergencias
int Monticulo::obtenerCantidad() const
{
    return datos.size();
}

// Mostrar el contenido en consola
void Monticulo::mostrar() const
{
    cout << "\nMONTICULO DE EMERGENCIAS\n";

    for (const Emergencia& emergencia : datos)
    {
        cout << emergencia.obtenerNombre()
             << " | Prioridad: "
             << emergencia.obtenerPrioridad()
             << endl;
    }
}

// Eliminar todas las emergencias
void Monticulo::limpiar()
{
    datos.clear();
}