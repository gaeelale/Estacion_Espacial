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
    nodos.clear();
    adyacencias.clear();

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

    //conexiones de I1
    conectarNodos(3, 8);             // Oxigeno - I1
    conectarNodos(1, 8);             // Comunicaciones - I1
    conectarNodos(7, 8, false);      // Evacuacion - I1 (cerrada)

    // conexiones de I2
    conectarNodos(5, 9);             // Reactor - I2
    conectarNodos(2, 9);             // Laboratorio - I2
    conectarNodos(9, 12);            // I2 - I5

    // conexiones de I3
    conectarNodos(7, 10, false);     // Evacuacion - I3 (cerrada)
    conectarNodos(0, 10);            // Sala de control - I3
    conectarNodos(10, 11);           // I3 - I4

    // conexiones de I4
    conectarNodos(6, 11);            // Enfermeria - I4
    conectarNodos(11, 12);           // I4 - I5

    // conexiones de I5
    conectarNodos(4, 12);            // Almacen - I5

    // conexiones directas
    conectarNodos(4, 0);             // Almacen - Sala de control
    conectarNodos(3, 5);             // Oxigeno - Reactor
}

// BFS: buscar la ruta con menos conexiones
std::vector<int> Grafo::buscarRutaBFS(int origen, int destino) const {
    int inicio = buscarIndice(origen);
    int fin = buscarIndice(destino);

    if (inicio == -1 || fin == -1){
        return {};
    }

    std::queue<int> pendientes;
    std::vector<bool> visitados(nodos.size(), false);
    std::vector<int> anterior(nodos.size(), -1);

    pendientes.push(inicio);
    visitados[inicio] = true;

    while (!pendientes.empty()){
        int actual = pendientes.front();
        pendientes.pop();

        if (actual == fin){
            break;
        }

        for (const Conexion& conexion : adyacencias[actual]){
            if (!conexion.abierta){
                continue;
            }

            int siguiente = buscarIndice(conexion.destino);

            if (siguiente == -1 || visitados[siguiente]){
                continue;
            }

            visitados[siguiente] = true;
            anterior[siguiente] = actual;
            pendientes.push(siguiente);
        }
    }

    if (!visitados[fin]){
        return {};
    }

    std::vector<int> ruta;

    for (int actual = fin; actual != -1; actual = anterior[actual]){
        ruta.push_back(nodos[actual].id);
    }

    std::reverse(ruta.begin(), ruta.end());

    return ruta;
}

// DFS: obtener todos los nodos alcanzables
std::vector<int> Grafo::obtenerAlcanzablesDFS(int origen) const {
    int inicio = buscarIndice(origen);

    if (inicio == -1){
        return {};
    }

    std::stack<int> pendientes;
    std::vector<bool> visitados(nodos.size(), false);
    std::vector<int> resultado;

    pendientes.push(inicio);
    visitados[inicio] = true;

    while (!pendientes.empty()){
        int actual = pendientes.top();
        pendientes.pop();

        resultado.push_back(nodos[actual].id);

        for (const Conexion& conexion : adyacencias[actual]){
            if (!conexion.abierta) {
                continue;
            }

            int siguiente = buscarIndice(conexion.destino);

            if (siguiente == -1 || visitados[siguiente]){
                continue;
            }

            visitados[siguiente] = true;
            pendientes.push(siguiente);
        }
    }

    return resultado;
}

const std::vector<Grafo::Nodo>& Grafo::obtenerNodos() const {
    return nodos;
}