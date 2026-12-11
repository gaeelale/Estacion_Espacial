#ifndef MISION_H
#define MISION_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Inventario;

class Mision
{
private:
    int id;
    string zona;
    string nombre;
    string descripcion;
    int prioridad;
    bool completada;

public:
    // Sobrecarga de constructores
    Mision();

    Mision(int id, string zona, string nombre,
           string descripcion, int prioridad);

    // Metodos para consultar los atributos
    int obtenerId() const;
    string obtenerZona() const;
    string obtenerNombre() const;
    string obtenerDescripcion() const;
    int obtenerPrioridad() const;
    bool estaCompletada() const;

    // Metodos para modificar el estado
    vector<int> obtenerRequisitos() const;
    int contarObjetos(const Inventario& inventario) const;
    bool requiereObjeto(int identificador) const;
    float obtenerDestinoX() const;
    float obtenerDestinoY() const;
    bool entregar(Inventario& inventario, float x, float y);
    void completar();
    void reiniciar();
};

// Funciones para administrar las misiones
vector<Mision> crearMisiones();
vector<Mision> generarMisionesAleatorias();
bool todasCompletadas(const vector<Mision>& misiones);

#endif