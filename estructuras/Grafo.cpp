#include "Grafo.h"
#include <queue>
#include <stack>
#include <algorithm>

// buscar indice
int Grafo::buscarIndice(int id) const {
    for (int i = 0; i < (int)nodos.size(); i++){
        if (nodos[i].id == id) {
            return i;
        }
    }
    return -1;
}

// agregar habitacion o interseccion
void Grafo::agregarNodo(int id, const std::string& nombre, bool esHabitacion){
    if (buscarIndice(id) != -1){
        return;
    }

    nodos.push_back({id, nombre, esHabitacion});
    adyacencias.push_back({});
}

// conectar dos nodos
void Grafo::conectarNodos(int id1, int id2, bool abierta){
    int indice1 = buscarIndice(id1);
    int indice2 = buscarIndice(id2);

    if (indice1 == -1 || indice2 == -1 || id1 == id2){
        return;
    }

    // evitar conexiones duplicadas
    for (Conexion& conexion : adyacencias[indice1]) {
        if (conexion.destino == id2) {
            conexion.abierta = abierta;
            return;
        }
    }

    adyacencias[indice1].push_back({id2, abierta});
    adyacencias[indice2].push_back({id1, abierta});
}

// abrir o cerrar una conexion
void Grafo::establecerConexion(int id1, int id2, bool abierta){
    int indice1 = buscarIndice(id1);
    int indice2 = buscarIndice(id2);

    if (indice1 == -1 || indice2 == -1){
        return;
    }

    for (Conexion& conexion : adyacencias[indice1]){
        if (conexion.destino == id2){
            conexion.abierta = abierta;
        }
    }

    for (Conexion& conexion : adyacencias[indice2]){
        if (conexion.destino == id1){
            conexion.abierta = abierta;
        }
    }
}

// grafo del mapa
void Grafo::inicializarEstacion(){
    agregarNodo(0, "Sala de control", true);
    agregarNodo(1, "Comunicaciones", true);
    agregarNodo(2, "Laboratorio", true);
    agregarNodo(3, "Oxigeno", true);
    agregarNodo(4, "Almacen", true);
    agregarNodo(5, "Reactor", true);
    agregarNodo(6, "Enfermeria", true);
    agregarNodo(7, "Evacuacion", true);

    agregarNodo(8, "I1", false);
    agregarNodo(9, "I2", false);
    agregarNodo(10, "I3", false);
    agregarNodo(11, "I4", false);
    agregarNodo(12, "I5", false);
}