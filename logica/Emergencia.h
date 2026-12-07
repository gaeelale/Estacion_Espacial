#ifndef EMERGENCIA_H
#define EMERGENCIA_H

#include <string>

using namespace std;

class Emergencia
{
private:
    int idMision;
    string nombre;
    int prioridad;
    bool activa;

public:
    // Sobrecarga de constructores
    Emergencia();

    Emergencia(int idMision, string nombre, int prioridad);

    // Consultar atributos
    int obtenerIdMision() const;
    string obtenerNombre() const;
    int obtenerPrioridad() const;
    bool estaActiva() const;

    // Modificar estado
    void resolver();
    void activar();

    // Sobrecarga de operadores
    bool operator<(const Emergencia& otra) const;
    bool operator>(const Emergencia& otra) const;
};

#endif