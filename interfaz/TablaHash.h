#ifndef TABLAHASH_H
#define TABLAHASH_H

#include "Objeto.h"

// Nodo para resolver colisiones
struct NodoHash
{
    Objeto* objeto;
    NodoHash* siguiente;
};

class TablaHash
{
private:

    // Capacidad de la tabla
    static const int TAMANIO = 7;

    // Arreglo de punteros
    NodoHash* tabla[TAMANIO];

    int cantidad;

    // Funcion hash
    int calcularIndice(int identificador) const;

public:

    // Constructor
    TablaHash();

    // Destructor
    ~TablaHash();

    // Evitar copias incorrectas
    TablaHash(const TablaHash&) = delete;
    TablaHash& operator=(const TablaHash&) = delete;

    // Insertar objetos
    bool insertar(Objeto* objeto);

    // Buscar objetos
    Objeto* buscar(int identificador) const;

    // Eliminar objetos
    bool eliminar(int identificador);

    // Mostrar la tabla
    void mostrar() const;

    // Obtener cantidad de objetos
    int obtenerCantidad() const;

    // Liberar memoria
    void limpiar();
};

#endif
