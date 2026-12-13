#include <fstream>
#include <sstream>
#include <iostream>
#include "mapa.h"
#include <allegro5/allegro_image.h>

Mapa::Mapa(){
    imagen = nullptr;
    puertaCerrada = nullptr;
    puertaAbierta = nullptr;

    puertasAbiertas = false;

    escala = 1.0;
    offsetX = 0.0;
    offsetY = 0.0;

    // matriz de colisiones
    for (int i = 0; i < FILAS; i++){
        for (int j = 0; j < COLUMNAS; j++){
            colisiones[i][j] = 0;
        }
    }

    for (int i = 0; i < FILAS; i++){
        for (int j = 0; j < COLUMNAS; j++){
            habitaciones[i][j] = 0;
        }
    }
}

bool Mapa::cargar(const char* rutaImagen, const char* rutaTMX,
                 float anchoVentana, float altoVentana){

    imagen = al_load_bitmap(rutaImagen);

    if (!imagen){
        std::cout << "No se pudo cargar la imagen del mapa!" << std::endl;
        return false;
    }

    puertaCerrada = al_load_bitmap("mapa/puertaCerrada.png");
    puertaAbierta = al_load_bitmap("mapa/puertaAbierta.png");

    float anchoMapa = al_get_bitmap_width(imagen);
    float altoMapa = al_get_bitmap_height(imagen);
    
    escala = 1.0f;
    offsetX = 0.0f;
    offsetY = 0.0f;

    // archivo TMX
    std::ifstream archivoTMX(rutaTMX);
    if (!archivoTMX.is_open()){
        return false;
    }

    std::stringstream buffer;
    buffer << archivoTMX.rdbuf();
    std ::string contenido = buffer.str();

    // capa de colisiones
    size_t capa = contenido.find("name=\"Colisiones-Verde\"");
    if (capa == std::string::npos){
        std::cout << "No se encontro la capa de colisiones!" << std::endl;
        return false;
    }

    // buscar datos de colisiones
    size_t inicio = contenido.find("<data", capa);
    if (inicio == std::string::npos){
        return false;
    }

    inicio = contenido.find(">", inicio);
    if (inicio == std::string::npos){
        return false;
    }

    inicio ++;

    size_t fin = contenido.find("</data>", inicio);
    if (fin == std::string::npos){
        return false;
    }

    // valores CSV
    std::string datos = contenido.substr(inicio, fin - inicio);
    std::stringstream lectura(datos);

    std::string valor;
    int fila = 0, columna = 0;

    while (std::getline(lectura, valor, ',')){
        if (fila >= FILAS){
            break;
        }

        std::stringstream convertir(valor);
        int gid = 0;

        if (!(convertir >> gid)){
            continue;
        }

        colisiones[fila][columna] = (gid != 0) ? 1 : 0;
        
        columna++;

        if (columna == COLUMNAS){
            columna = 0;
            fila++;
        }
    }

    // habitaciones
    size_t capaHabitaciones = contenido.find("name=\"Habitaciones\"");

    if (capaHabitaciones == std::string::npos){
        std::cout << "No se encontro la capa de habitaciones!" << std::endl;
        return false;
    }

    size_t inicioHabitaciones = contenido.find("<data", capaHabitaciones);
    if (inicioHabitaciones == std::string::npos){
        return false;
    }

    inicioHabitaciones = contenido.find(">", inicioHabitaciones);
    if (inicioHabitaciones == std::string::npos){
        return false;
    }

    inicioHabitaciones++;

    size_t finHabitaciones = contenido.find("</data>", inicioHabitaciones);
    if (finHabitaciones == std::string::npos){
        return false;
    }

    std::string datosHabitaciones =
        contenido.substr(inicioHabitaciones,
                         finHabitaciones - inicioHabitaciones);

    std::stringstream lecturaHabitaciones(datosHabitaciones);

    fila = 0; columna = 0;

    while (std::getline(lecturaHabitaciones, valor, ',')){
        if (valor.find_first_not_of(" \t\r\n") == std::string::npos){
            continue;
        }

        std::stringstream convertir(valor);
        int gid = 0;

        if (!(convertir >> gid)){
            std::cout << "Error al leer una habitacion!" << std::endl;
            return false;
        }

        if (fila >= FILAS){
            std::cout << "La capa de habitaciones tiene datos extra!" << std::endl;
            return false;
        }

        habitaciones[fila][columna] = gid;

        columna++;

        if (columna == COLUMNAS){
            columna = 0;
            fila++;
        }
    }

    if (fila != FILAS || columna != 0){
        std::cout << "La capa de habitaciones esta incompleta!" << std::endl;
        return false;
    }

    std::cout << "Habitaciones cargadas correctamente!" << std::endl;

    archivoTMX.close();

    if (fila != FILAS){
        std::cout << "La capa de colisiones esta incompleta!" << std::endl;
        return false;
    }

    std::cout << "Mapa cargado correctamente!" << std::endl;
    return true;
}

void Mapa::dibujar(){
    if(!imagen){
        return;
    }

    al_draw_scaled_bitmap(imagen, 0, 0,
                          al_get_bitmap_width(imagen),
                          al_get_bitmap_height(imagen),
                          offsetX, offsetY,
                          al_get_bitmap_width(imagen) * escala,
                          al_get_bitmap_height(imagen) * escala,
                          0);

    ALLEGRO_BITMAP* puertas = puertasAbiertas
        ? puertaAbierta
        : puertaCerrada;
    
    if (puertas){
        al_draw_scaled_bitmap(puertas, 0, 0,
        al_get_bitmap_width(puertas),
        al_get_bitmap_height(puertas),
        offsetX, offsetY,
        al_get_bitmap_width(puertas) * escala,
        al_get_bitmap_height(puertas) * escala, 0);
    }
}

bool Mapa::puedeCaminar(float x, float y, float ancho, float alto) const {
    int columnaInicial = static_cast<int>(x / TAM_TILE);
    int filaInicial = static_cast<int>(y / TAM_TILE);
    
    int columnaFinal = static_cast<int>((x + ancho - 1) / TAM_TILE);
    int filaFinal = static_cast<int>((y + alto - 1) / TAM_TILE);

    for (int fila = filaInicial; fila <= filaFinal; fila++){
        for (int columna = columnaInicial; columna <= columnaFinal; columna++){
            if (fila < 0 || fila >= FILAS || columna < 0 || columna >= COLUMNAS){
                return false;
            }

            if (colisiones[fila][columna] == 0){
                return false;
            }

            if (!puertasAbiertas){
                for (int i = 0; i < 6; i++){
                    if (fila == puertas[i][0] && columna == puertas[i][1]){
                        return false;
                    }
                }
            }
        }
    }
    
    return true;
}

int Mapa::obtenerHabitacion(int fila, int columna) const {
    if (fila < 0 || fila >= FILAS ||
        columna < 0 || columna >= COLUMNAS){
        return -1;
    }

    return habitaciones[fila][columna];
}

int Mapa::obtenerHabitacionEn(float x, float y) const {
    int columna = static_cast<int>(x / TAM_TILE);
    int fila = static_cast<int>(y / TAM_TILE);

    return obtenerHabitacion(fila, columna);
}

float Mapa::obtenerOffsetX() const {
    return offsetX;
}

float Mapa::obtenerOffsetY() const {
    return offsetY;
}

float Mapa::obtenerAnchoDibujado() const {
    if (!imagen){
        return 0.0;
    }

    return al_get_bitmap_width(imagen) * escala;
}

float Mapa::obtenerAltoDibujado() const {
    if (!imagen){
        return 0.0;
    }

    return al_get_bitmap_height(imagen) * escala;
}

void Mapa::establecerPuertasAbiertas(bool estado){
    puertasAbiertas = estado;
}

bool Mapa::estanPuertasAbiertas() const {
    return puertasAbiertas;
}