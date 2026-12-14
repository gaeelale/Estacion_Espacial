#ifndef HABITACION_H
#define HABITACION_H

#include <string>

class Habitacion {
private:
    int id;
    std::string nombre;

    float x, y;
    float ancho, alto;

    bool accesible;
    bool visitada;

public:
    Habitacion(int id, const std::string& nombre,
               float x, float y, float ancho, float alto);

    int obtenerId() const;
    std::string obtenerNombre() const;

    float obtenerX() const;
    float obtenerY() const;
    float obtenerAncho() const;
    float obtenerAlto() const;

    bool esAccesible() const;
    bool fueVisitada() const;

    void establecerAcceso(bool estado);
    void marcarVisitada();
    void reiniciar();
};

#endif