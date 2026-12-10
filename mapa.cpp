#include <fstream>
#include <sstream>
#include "mapa.h"
#include <allegro5/allegro_image.h>

Mapa::Mapa(){
    imagen = nullptr;
    escala = 1.0;
    offsetX = 0.0;
    offsetY = 0.0;

    // matriz de colisiones
    for (int i = 0; i < FILAS; i++){
        for (int j = 0; j < COLUMNAS; j++){
            colisiones[i][j] = 0;
        }
    }
}

bool Mapa::cargar(const char* rutaImagen, const char* rutaTMX,
                 float anchoVentana, float altoVentana){

    imagen = al_load_bitmap(rutaImagen);

    if (!imagen){
        return false;
    }

    float anchoMapa = al_get_bitmap_width(imagen);
    float altoMapa = al_get_bitmap_height(imagen);

    float escalaX = anchoVentana / anchoMapa;
    float escalaY = altoVentana / altoMapa;
    escala = (escalaX < escalaY) ? escalaX : escalaY;

    // centrar el mapa
    offsetX = (anchoVentana - (anchoMapa * escala)) / 2.0;
    offsetY = (altoVentana - (altoMapa * escala)) / 2.0;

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
        return false;
    }

    // buscar datos de colisiones
    size_t inicio = contenido.find("<data", capa);
    if (inicio == std::string::npos){
        return false;
    }

    inicio = contenido.find(">", inicio) + 1;
    if (inicio == std::string::npos){
        return false;
    }

    inicio ++;

    size_t fin = contenido.find("</data>", inicio);
    if (inicio == std::string::npos || fin == std::string::npos){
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

        int gid = std::stoi(valor);

        if (gid != 0){
            colisiones[fila][columna] = 1;
        } else {
            colisiones[fila][columna] = 0;
        }

        columna++;

        if (columna == COLUMNAS){
            columna = 0;
            fila++;
        }
    }

    archivoTMX.close();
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
}