#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <vector>
#include "../logica/Habitacion.h"

class Grafo {
public:
    struct Nodo {
        int id;
        std::string nombre;
        bool esHabitacion;
    };
private:
    struct Conexion {
        int destino;
        bool abierta;
    };

    std::vector<Nodo> nodos;
    std::vector<std::vector<Conexion>> adyacencias;

    int buscarIndice(int id) const;

public:
    void agregarNodo(int id, const std::string& nombre, bool esHabitacion);
    void conectarNodos(int id1, int id2, bool abierta = true);
    void establecerConexion(int id1, int id2, bool abierta);

    void inicializarEstacion();
    
    std::vector<int> buscarRutaBFS(int origen, int destino) const;
    std::vector<int> obtenerAlcanzablesDFS(int origen) const;
    
    const std::vector<Nodo>& obtenerNodos() const;
};

#endif