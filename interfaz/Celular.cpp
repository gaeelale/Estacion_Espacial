#include "Celular.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_color.h>
#include <string>
#include <iostream>

using namespace std;

Celular::Celular(){
    abierto = false;
    destino = -1;
    habitacionActual = -1;

    imagenCelular = al_load_bitmap("imagenes/interfaz/celular.png");
    
    fuente = al_create_builtin_font();
}

Celular::~Celular() {
    if (fuente){
        al_destroy_font(fuente);
    }

    if (imagenCelular){
        al_destroy_bitmap(imagenCelular);
    }
}

void Celular::alternar(){
    abierto = !abierto;
}

void Celular::cerrar(){
    abierto = false;
}

void Celular::reiniciar() {
    habitacionActual = -1;
    destino = -1;

    ruta.clear();
    alcanzables.clear();
}

bool Celular::estaAbierto() const {
    return abierto;
}

void Celular::actualizar(int habitacion, const Grafo& grafo){
    habitacionActual = habitacion;

    ruta.clear();
    alcanzables.clear();

    if (habitacionActual == -1){
        return;
    }

    alcanzables = grafo.obtenerAlcanzablesDFS(habitacionActual);

    if (destino != -1){
        ruta = grafo.buscarRutaBFS(habitacionActual, destino);
    }
}

void Celular::dibujar(const Grafo& grafo) const {
    if (!fuente){
        return;
    }

    if (imagenCelular) {
        al_draw_scaled_bitmap(
            imagenCelular,
            0, 0, 256, 256,
            1090, 690, 100, 100,
            0
        );
    }

    if (!abierto){
        return;
    }

    // fondo
    al_draw_filled_rounded_rectangle(
        780, 70, 1170, 700,
        15, 15, al_map_rgb(25, 35, 48));

    al_draw_rounded_rectangle(
        780, 70, 1170, 700,
        15, 15, al_map_rgb(120, 190, 220), 3);

    al_draw_text(
        fuente, al_map_rgb(120, 220, 255),
        800, 90, 0, "SISTEMA DE NAVEGACION");

    al_draw_text(
        fuente, al_map_rgb(255, 100, 100),
        1145, 90, ALLEGRO_ALIGN_CENTER, "X");

    // ubicacion actual
    al_draw_text(
        fuente, al_map_rgb(180, 200, 215),
        800, 130, 0, "UBICACION ACTUAL:"
    );

    string nombreActual = "Pasillos";

    for (const Grafo::Nodo& nodo : grafo.obtenerNodos()){
        if (nodo.id == habitacionActual && nodo.esHabitacion) {
            nombreActual = nodo.nombre;
            break;
        }
    }

    if (habitacionActual == -1){
        nombreActual = "Pasillos";
    }
    al_draw_text(
        fuente, al_map_rgb(255, 255, 255),
        800, 150, 0, nombreActual.c_str()
    );

    al_draw_text(
        fuente, al_map_rgb(120, 220, 255),
        800, 185, 0, "SELECCIONA UN DESTINO:"
    );

    int posicionY = 210;

    for (const Grafo::Nodo& nodo : grafo.obtenerNodos()){
        if (!nodo.esHabitacion){
            continue;
        }

        ALLEGRO_COLOR fondo = al_map_rgb(45, 60, 78);

        if (destino == nodo.id){
            fondo = al_map_rgb(35, 110, 105);
        }

        al_draw_filled_rectangle(
            800, posicionY, 1145, posicionY + 25, fondo);

        al_draw_text(
            fuente, al_map_rgb(255, 255, 255),
            810, posicionY + 6, 0, nodo.nombre.c_str());

        if (destino == nodo.id){
            al_draw_text(
                fuente, al_map_rgb(150, 255, 180),
                1130, posicionY + 6,
                ALLEGRO_ALIGN_RIGHT, "ELEGIDO");
        }

        posicionY += 29;
    }

    // ruta BFS
    al_draw_text(
        fuente, al_map_rgb(120, 220, 255),
        800, 455, 0, "RUTA MAS CORTA (BFS):");

    if (destino == -1){
        al_draw_text(fuente, al_map_rgb(200, 200, 200),
                     800, 475, 0, "Selecciona una habitacion");
    }
    else if (ruta.empty()){
        al_draw_text(
            fuente, al_map_rgb(255, 130, 130),
            800, 475, 0, "No existe una ruta! Desbloquea la habitacion");
    }
    else {
        int y = 475;
        for (int id : ruta){
            for (const Grafo::Nodo& nodo : grafo.obtenerNodos()){
                if (nodo.id == id){
                    al_draw_text(
                        fuente, al_map_rgb(255, 255, 255),
                        800, y, 0, nodo.nombre.c_str());

                    y += 15;
                    break;
                }
            }

            if (y > 570){
                break;
            }
        }
    }

    // habitaciones DFS
    al_draw_text(
        fuente, al_map_rgb(120, 220, 255),
        800, 590, 0, "ALCANZABLES (DFS):");

    int columna = 0, fila = 0;
    bool hayHabitaciones = false;

    for (int id : alcanzables){
        for (const Grafo::Nodo& nodo : grafo.obtenerNodos()){
            if (nodo.id == id && nodo.esHabitacion){
                hayHabitaciones = true;

                int x = (columna == 0) ? 800 : 985;
                int y = 615 + fila * 20;

                al_draw_text(
                    fuente,
                    al_map_rgb(230, 230, 230),
                    x, y,
                    0,
                    nodo.nombre.c_str()
                );

                fila++;

                // mostrar cuatro habitaciones
                if (fila >= 4){
                    fila = 0;
                    columna++;
                }

                break;
            }
        }

        if (columna >= 2){
            break;
        }
    }

    if (!hayHabitaciones){
        al_draw_text(
            fuente,
            al_map_rgb(230, 230, 230),
            800, 615, 0,
            "No hay habitaciones detectadas..."
        );
    }
}

bool Celular::procesarClick(int mouseX, int mouseY, const Grafo& grafo){
    // boton abrir
    if (!abierto){
        if (mouseX >= 1120 && mouseX <= 1184 && mouseY >= 720 && mouseY <= 784){
            abierto = true;
            return true;
        }
        return false;
    }

    // boton cerrar
    if (mouseX >= 1120 && mouseX <= 1170 && mouseY >= 70 && mouseY <= 115){
        cerrar();
        return true;
    }

    // seleccionar destino
    if (mouseX >= 800 && mouseX <= 1145 && mouseY >= 210 && mouseY < 442){
        int indice = (mouseY - 210) / 29;
        int contador = 0;

        for (const Grafo::Nodo& nodo : grafo.obtenerNodos()){
            if (!nodo.esHabitacion){
                continue;
            }

            if (contador == indice){
                destino = nodo.id;
                return true;
            }

            contador++;
        }
    }

    return true;
}