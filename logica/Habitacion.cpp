#include "Habitacion.h"

Habitacion::Habitacion(int id, const std::string& nombre,
                       float x, float y, float ancho, float alto){
    this->id = id;
    this->nombre = nombre;
    this->x = x;
    this->y = y;
    this->ancho = ancho;
    this->alto = alto;

    accesible = true;
    visitada = false;
}

// obtener datos
int Habitacion::obtenerId() const {
    return id;
}

std::string Habitacion::obtenerNombre() const {
    return nombre;
}

float Habitacion::obtenerX() const {
    return x;
}

float Habitacion::obtenerY() const {
    return y;
}

float Habitacion::obtenerAncho() const {
    return ancho;
}

float Habitacion::obtenerAlto() const {
    return alto;
}

// consultar estados
bool Habitacion::esAccesible() const {
    return accesible;
}

bool Habitacion::fueVisitada() const {
    return visitada;
}

// modificar estados
void Habitacion::establecerAcceso(bool estado) {
    accesible = estado;
}

void Habitacion::marcarVisitada() {
    visitada = true;
}

// reiniciar
void Habitacion::reiniciar() {
    accesible = true;
    visitada = false;
}
