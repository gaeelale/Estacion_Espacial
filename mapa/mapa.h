#ifndef MAPA_H
#define MAPA_H

#include <allegro5/allegro.h>
#include <string>

const int COLUMNAS = 50;
const int FILAS = 35;
const int TAM_TILE = 32;

class Mapa {
private:
    ALLEGRO_BITMAP* imagen;
    ALLEGRO_BITMAP* puertaCerrada;
    ALLEGRO_BITMAP* puertaAbierta;

    int colisiones[FILAS][COLUMNAS];
    int habitaciones[FILAS][COLUMNAS];
    int intersecciones[FILAS][COLUMNAS];

    float escala, offsetX, offsetY;

    bool puertasAbiertas;

    // puertas en el mapa
    const int puertas[6][2] = {
        {9, 25},
        {10, 25},
        {11, 25},
        {12, 30},
        {12, 31},
        {12, 32}
    };

public:
    Mapa();

    bool cargar(const char* rutaImagen, const char* rutaTMX,
                float anchoVentana, float altoVentana);
    
    void dibujar();

    bool puedeCaminar(float x, float y, float ancho, float alto) const;

    float obtenerOffsetX() const;
    float obtenerOffsetY() const;
    float obtenerAnchoDibujado() const;
    float obtenerAltoDibujado() const;

    void establecerPuertasAbiertas(bool estado);
    bool estanPuertasAbiertas() const;

    int obtenerHabitacion(int fila, int columna) const;
    int obtenerHabitacionEn(float x, float y) const;
    int obtenerNodoEn(float x, float y) const;
};

#endif