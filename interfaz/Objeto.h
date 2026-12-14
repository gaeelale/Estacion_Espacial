#ifndef OBJETO_H
#define OBJETO_H

#include <string>

using namespace std;

// Declaracion anticipada de la clase Jugador
class Jugador;

// Clase base abstracta
class Objeto
{
private:

    int identificador;
    string nombre;
    string descripcion;

public:

    // Constructor
    Objeto(int identificador,
           string nombre,
           string descripcion);

    // Destructor virtual
    virtual ~Objeto();

    // Metodos de acceso
    int obtenerIdentificador() const;

    string obtenerNombre() const;

    string obtenerDescripcion() const;

    // Metodo virtual puro
    virtual bool usar(Jugador& jugador) = 0;

    // Sobrecarga del operador ==
    bool operator==(const Objeto& otro) const;
};

#endif