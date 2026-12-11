#include "ObjetosEscenario.h"
#include <allegro5/allegro_image.h>
#include <iostream>
#include <cmath>

using namespace std;

ObjetosEscenario::ObjetosEscenario()
    : llave(1, "Llave inglesa",
            "Repara sistemas", "Reparacion mecanica"),

      fusible(2, "Fusible",
              "Repara circuitos", "Reparacion electrica"),

      tarjeta(3, "Tarjeta de acceso",
              "Permite abrir puertas", "Acceso"),

      antena(6, "Antena de repuesto", "Restablece comunicaciones", "Comunicaciones"),  
      
      muestra1(7, "Muestra espacial", "Muestra de investigacion", "Laboratorio"),
      muestra2(8, "Muestra espacial", "Material de investigacion", "Laboratorio"),
      muestra3(9, "Muestra espacial", "Material de investigacion", "Laboratorio"),

      caja1(10, "Caja de suministros", "Contiene suministros", "Almacen"),
      caja2(11, "Caja de suministros", "Contiene suministros", "Almacen"),
      caja3(12, "Caja de suministros", "Contiene suministros", "Almacen"),

      modulo(13, "Modulo medico", "Equipo de asistencia medica", "Enfermeria"),
      componente(14, "Componente de repuesto", "Repara sistema de evacuacion", "Evacuacion"),
    
      botiquin(4, "Botiquin",
               "Recupera salud", "salud", 30),

      filtro(5, "Filtro de oxigeno",
             "Recupera oxigeno", "oxigeno", 40)
{
    objetos[0] = {1, 200, 220, false, nullptr};
    objetos[1] = {2, 900, 220, false, nullptr};
    objetos[2] = {3, 600, 350, false, nullptr};
    objetos[3] = {4, 300, 550, false, nullptr};
    objetos[4] = {5, 950, 550, false, nullptr};
    objetos[5] = {6, 150, 350, false, nullptr};
    objetos[6] = {7, 350, 200, false, nullptr};
    objetos[7] = {8, 500, 450, false, nullptr};
    objetos[8] = {9, 800, 550, false, nullptr};
    objetos[9] = {10, 150, 550, false, nullptr};
    objetos[10] = {11, 450, 300, false, nullptr};
    objetos[11] = {12, 750, 200, false, nullptr};
    objetos[12] = {13, 1050, 350, false, nullptr};
    objetos[13] = {14, 1050, 600, false, nullptr};

    tabla.insertar(&llave);
    tabla.insertar(&fusible);
    tabla.insertar(&tarjeta);
    tabla.insertar(&botiquin);
    tabla.insertar(&filtro);
    tabla.insertar(&antena);
    tabla.insertar(&muestra1);
    tabla.insertar(&muestra2);
    tabla.insertar(&muestra3);
    tabla.insertar(&caja1);
    tabla.insertar(&caja2);
    tabla.insertar(&caja3);
    tabla.insertar(&modulo);
    tabla.insertar(&componente);
}

ObjetosEscenario::~ObjetosEscenario()
{
    liberar();
}

bool ObjetosEscenario::cargar()
{
    liberar();

    const char* rutas[CANTIDAD] =
    {
    "imagenes/objetos/llave.png",
    "imagenes/objetos/fusible.png",
    "imagenes/objetos/tarjeta.png",
    "imagenes/objetos/botiquin.png",
    "imagenes/objetos/filtro.png",
    "imagenes/objetos/antena.png",
    "imagenes/objetos/muestra.png",
    "imagenes/objetos/muestra.png",
    "imagenes/objetos/muestra.png",
    "imagenes/objetos/caja.png",
    "imagenes/objetos/caja.png",
    "imagenes/objetos/caja.png",
    "imagenes/objetos/modulo.png",
    "imagenes/objetos/componente.png"
    };

    for (int i = 0; i < CANTIDAD; i++)
    {
        objetos[i].imagen = al_load_bitmap(rutas[i]);

        if (objetos[i].imagen == nullptr)
        {
            cout << "Error al cargar: "
                 << rutas[i] << endl;

            liberar();
            return false;
        }
    }

    return true;
}

void ObjetosEscenario::dibujar() const
{
    for (int i = 0; i < CANTIDAD; i++)
    {
        if (!objetos[i].recogido &&
            objetos[i].imagen != nullptr)
        {
            ALLEGRO_BITMAP* imagen = objetos[i].imagen;

            al_draw_scaled_bitmap(
                imagen,
                0, 0,
                al_get_bitmap_width(imagen),
                al_get_bitmap_height(imagen),
                objetos[i].x - 32,
                objetos[i].y - 32,
                64, 64,
                0
            );
        }
    }
}

bool ObjetosEscenario::recoger(Jugador& jugador)
{
    int cercano = -1;
    float distanciaMinima = 110.0f;

    for (int i = 0; i < CANTIDAD; i++)
    {
        if (!objetos[i].recogido)
        {
            float dx = jugador.obtenerX() - objetos[i].x;
            float dy = jugador.obtenerY() - objetos[i].y;

            float distancia = sqrt(dx * dx + dy * dy);

            if (distancia < distanciaMinima)
            {
                distanciaMinima = distancia;
                cercano = i;
            }
        }
    }

    if (cercano == -1)
        return false;

    Objeto* objeto = tabla.buscar(
        objetos[cercano].identificador
    );

    if (objeto != nullptr &&
        jugador.recogerObjeto(objeto))
    {
        objetos[cercano].recogido = true;

        cout << "Objeto recogido: "
             << objeto->obtenerNombre() << endl;

        return true;
    }

    return false;
}

void ObjetosEscenario::reiniciar()
{
    for (int i = 0; i < CANTIDAD; i++)
    {
        objetos[i].recogido = false;
    }
}

ALLEGRO_BITMAP* ObjetosEscenario::obtenerImagen(
    int identificador) const
{
    for (int i = 0; i < CANTIDAD; i++)
    {
        if (objetos[i].identificador == identificador)
        {
            return objetos[i].imagen;
        }
    }

    return nullptr;
}

void ObjetosEscenario::liberar()
{
    for (int i = 0; i < CANTIDAD; i++)
    {
        if (objetos[i].imagen != nullptr)
        {
            al_destroy_bitmap(objetos[i].imagen);
            objetos[i].imagen = nullptr;
        }
    }
}
// Mostrar exclusivamente los requisitos de las misiones activas.
void ObjetosEscenario::reiniciar(const vector<Mision>& misiones)
{
    for (int i = 0; i < CANTIDAD; i++)
    {
        bool necesario = false;
        for (const Mision& m : misiones)
            if (m.requiereObjeto(objetos[i].identificador)) necesario = true;
        objetos[i].recogido = !necesario;
    }
}
