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
            // para q no corresponda a 0 = Sala de control
            // casillas vacias
            habitaciones[i][j] = -1;
        }
    }

    for (int i = 0; i < FILAS; i++){
        for (int j = 0; j < COLUMNAS; j++){
            intersecciones[i][j] = -1;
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

    std::string datosHabitaciones = contenido.substr(inicioHabitaciones, finHabitaciones - inicioHabitaciones);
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

        // GID de Tiled al ID del grafo
        int idHabitacion = -1;

        switch (gid){
            case 1755:
                idHabitacion = 0;     // Sala de control
                break;
            case 1752:
                idHabitacion = 1;     // Comunicaciones
                break;
            case 1756:
                idHabitacion = 2;     // Laboratorio
                break;
            case 1753:
                idHabitacion = 3;     // Oxigeno
                break;
            case 1757:
                idHabitacion = 4;     // Almacen
                break;
            case 1759:
                idHabitacion = 5;     // Reactor
                break;
            case 1763:
                idHabitacion = 6;     // Enfermeria
                break;
            case 1760:
                idHabitacion = 7;     // Evacuacion
                break;
        }

        habitaciones[fila][columna] = idHabitacion;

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

    // Cargar capa de intersecciones
    size_t capaIntersecciones = contenido.find("name=\"Intersecciones\"");
    size_t inicioIntersecciones = contenido.find("<data", capaIntersecciones);
    
    inicioIntersecciones = contenido.find(">", inicioIntersecciones) + 1;

    size_t finIntersecciones = contenido.find("</data>", inicioIntersecciones);

    std::string datosIntersecciones = contenido.substr(inicioIntersecciones, finIntersecciones - inicioIntersecciones);
    std::stringstream lecturaIntersecciones(datosIntersecciones);

    fila = 0, columna = 0;

    while (std::getline(lecturaIntersecciones, valor, ',')){
        if (valor.find_first_not_of(" \t\r\n") == std::string::npos){
            continue;
        }

        std::stringstream convertir(valor);
        
        int gid = 0;
        if (!(convertir >> gid)){
            continue;
        }

        if (fila >= FILAS){
            break;
        }

        int idInterseccion = -1;

        switch (gid){
            case 1754:
                idInterseccion = 8;
                break;
            case 1758:
                idInterseccion = 9;
                break;
            case 1762:
                idInterseccion = 10;
                break;
            case 1766:
                idInterseccion = 11;
                break;
            case 1765:
                idInterseccion = 12;
                break;
        }

        intersecciones[fila][columna] = idInterseccion;
        columna++;
        if (columna == COLUMNAS){
            columna = 0;
            fila++;
        }
    }

    std::cout << "Intersecciones cargadas correctamente!" << std::endl;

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

int Mapa::obtenerNodoEn(float x, float y) const {

    int columna = static_cast<int>(x / TAM_TILE);
    int fila = static_cast<int>(y / TAM_TILE);

    if (fila < 0 || fila >= FILAS ||
        columna < 0 || columna >= COLUMNAS){
        return -1;
    }

    // esta dentro de una habitacion
    int habitacion = habitaciones[fila][columna];

    if (habitacion != -1){
        return habitacion;
    }

    // esta en una interseccion
    return intersecciones[fila][columna];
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