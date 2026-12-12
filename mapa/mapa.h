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
    int colisiones[FILAS][COLUMNAS];
    int habitaciones[FILAS][COLUMNAS];

    float escala, offsetX, offsetY;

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

    int obtenerHabitacion(int fila, int columna) const;
    int obtenerHabitacionEn(float x, float y) const;
};

#endif