#ifndef MONTICULO_H
#define MONTICULO_H

#include <vector>
#include "../logica/Emergencia.h"

using namespace std;

class Monticulo
{
private:
    vector<Emergencia> datos;

    // Metodos para mantener el orden del monticulo
    void subir(int indice);
    void bajar(int indice);

public:
    Monticulo();

    // Operaciones principales
    void insertar(const Emergencia& emergencia);
    void eliminarMaximo();
    void eliminar(int idMision);

    Emergencia obtenerMaximo() const;

    // Consultar el estado del monticulo
    bool estaVacio() const;
    int obtenerCantidad() const;

    void mostrar() const;
    void limpiar();
};

#endif