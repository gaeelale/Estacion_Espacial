#include <iostream>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "Menu.h"

using namespace std;

// Dimensiones de la ventana
const int ANCHO = 1200;
const int ALTO = 800;

// Detectar si el mouse esta sobre un boton
bool sobreBoton(int mx, int my, int x, int y, int w, int h)
{
    return mx >= x && mx <= x + w && my >= y && my <= y + h;
}

// Dibujar un boton
void dibujarBoton(ALLEGRO_FONT *fuente, const char *texto, int x, int y, int w, int h, ALLEGRO_COLOR color)
{
    al_draw_filled_rounded_rectangle(
        x, y + 5, x + w, y + h + 5,
        12, 12, al_map_rgb(10, 10, 20));

    al_draw_filled_rounded_rectangle(
        x, y, x + w, y + h,
        12, 12, color);

    al_draw_text(
        fuente,
        al_map_rgb(35, 30, 55),
        x + w / 2,
        y + h / 2 - al_get_font_line_height(fuente) / 2,
        ALLEGRO_ALIGN_CENTER,
        texto);
}

int iniciarMenu()
{
    // Inicializar Allegro
    if (!al_init())
    {
        cout << "Error al inicializar Allegro" << endl;
        return -1;
    }

    if (!al_install_keyboard())
    {
        cout << "Error al instalar el teclado" << endl;
        return -1;
    }

    if (!al_install_mouse())
    {
        cout << "Error al instalar el mouse" << endl;
        return -1;
    }

    if (!al_init_primitives_addon())
    {
        cout << "Error al inicializar primitivas" << endl;
        return -1;
    }
    al_init_font_addon();

    ALLEGRO_DISPLAY *ventana =
        al_create_display(ANCHO, ALTO);

    if (!ventana)
    {
        cout << "Error al crear la ventana" << endl;
        return -1;
    }

    al_set_window_title(
        ventana, "Estacion Espacial en Crisis");

    ALLEGRO_FONT *fuente = al_create_builtin_font();

    ALLEGRO_EVENT_QUEUE *cola =
        al_create_event_queue();

    ALLEGRO_TIMER *timer =
        al_create_timer(1.0 / 60.0);

    // Comprobar los recursos antes de registrar eventos
    if (!fuente || !cola || !timer)
    {
        cout << "Error al crear los recursos del menu" << endl;

        if (fuente)
            al_destroy_font(fuente);

        if (cola)
            al_destroy_event_queue(cola);

        if (timer)
            al_destroy_timer(timer);

        al_destroy_display(ventana);
        return -1;
    }

    al_register_event_source(
        cola, al_get_display_event_source(ventana));

    al_register_event_source(
        cola, al_get_mouse_event_source());

    al_register_event_source(
        cola, al_get_keyboard_event_source());

    al_register_event_source(
        cola, al_get_timer_event_source(timer));

    bool ejecutando = true;

    // 0 = Menu principal
    // 1 = Seleccion de personajes
    // 2 = Creditos
    int pantalla = 0;

    int mx = 0;
    int my = 0;

    al_start_timer(timer);

    while (ejecutando)
    {
        ALLEGRO_EVENT evento;
        al_wait_for_event(cola, &evento);

        // Cerrar la ventana
        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
        {
            ejecutando = false;
        }

        // Obtener posicion del mouse
        if (evento.type == ALLEGRO_EVENT_MOUSE_AXES)
        {
            mx = evento.mouse.x;
            my = evento.mouse.y;
        }

        // Detectar clic izquierdo
        if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1)
        {
            mx = evento.mouse.x;
            my = evento.mouse.y;

            if (pantalla == 0)
            {
                // Boton Jugar
                if (sobreBoton(mx, my, 400, 300, 400, 80))
                    pantalla = 1;

                // Boton Creditos
                else if (sobreBoton(mx, my, 400, 420, 400, 80))
                    pantalla = 2;

                // Boton Salir
                else if (sobreBoton(mx, my, 400, 540, 400, 80))
                    ejecutando = false;
            }
            else
            {
                // Boton Regresar
                if (sobreBoton(mx, my, 400, 600, 400, 80))
                    pantalla = 0;
            }
        }

        // Regresar con ESC
        if (evento.type == ALLEGRO_EVENT_KEY_DOWN)
        {
            if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
            {
                if (pantalla == 0)
                    ejecutando = false;
                else
                    pantalla = 0;
            }
        }

        // Dibujar la interfaz
        if (evento.type == ALLEGRO_EVENT_TIMER)
        {
            al_clear_to_color(al_map_rgb(25, 24, 47));

            // Estrellas del fondo
            for (int i = 0; i < 150; i++)
            {
                int x = (i * 137 + 19) % ANCHO;
                int y = (i * 73 + 13) % ALTO;

                al_draw_filled_circle(
                    x, y, i % 3 + 1,
                    al_map_rgb(180, 175, 210));
            }

            if (pantalla == 0)
            {
                // Titulo ampliado
                ALLEGRO_TRANSFORM transformacion;

                al_identity_transform(&transformacion);
                al_scale_transform(&transformacion, 4, 4);
                al_use_transform(&transformacion);

                al_draw_text(
                    fuente,
                    al_map_rgb(220, 200, 250),
                    150, 30,
                    ALLEGRO_ALIGN_CENTER,
                    "ESTACION ESPACIAL");

                al_draw_text(
                    fuente,
                    al_map_rgb(245, 180, 210),
                    150, 45,
                    ALLEGRO_ALIGN_CENTER,
                    "EN CRISIS");

                al_identity_transform(&transformacion);
                al_use_transform(&transformacion);

                // Botones del menu
                dibujarBoton(
                    fuente, "JUGAR",
                    400, 300, 400, 80,
                    sobreBoton(mx, my, 400, 300, 400, 80)
                        ? al_map_rgb(190, 245, 190)
                        : al_map_rgb(160, 210, 175));

                dibujarBoton(
                    fuente, "CREDITOS",
                    400, 420, 400, 80,
                    sobreBoton(mx, my, 400, 420, 400, 80)
                        ? al_map_rgb(230, 210, 255)
                        : al_map_rgb(195, 175, 230));

                dibujarBoton(
                    fuente, "SALIR",
                    400, 540, 400, 80,
                    sobreBoton(mx, my, 400, 540, 400, 80)
                        ? al_map_rgb(255, 210, 225)
                        : al_map_rgb(230, 170, 195));
            }

            else if (pantalla == 1)
            {
                al_draw_text(
                    fuente, al_map_rgb(255, 255, 255),
                    600, 200, ALLEGRO_ALIGN_CENTER,
                    "SELECCION DE PERSONAJES");

                al_draw_text(
                    fuente, al_map_rgb(200, 200, 230),
                    600, 350, ALLEGRO_ALIGN_CENTER,
                    "Aqui colocaremos los seis animalitos.");
            }

            else if (pantalla == 2)
            {
                al_draw_text(
                    fuente, al_map_rgb(255, 255, 255),
                    600, 200, ALLEGRO_ALIGN_CENTER,
                    "CREDITOS");

                al_draw_text(
                    fuente, al_map_rgb(200, 200, 230),
                    600, 300, ALLEGRO_ALIGN_CENTER,
                    "Proyecto Final - Estructuras de Datos II");

                al_draw_text(
                    fuente, al_map_rgb(200, 200, 230),
                    600, 350, ALLEGRO_ALIGN_CENTER,
                    "Ingenieria en Sistemas Computacionales");
            }

            if (pantalla != 0)
            {
                dibujarBoton(
                    fuente, "REGRESAR",
                    400, 600, 400, 80,
                    al_map_rgb(195, 175, 230));
            }

            al_draw_text(
                fuente, al_map_rgb(170, 165, 195),
                600, 760, ALLEGRO_ALIGN_CENTER,
                "Version 0.1");

            al_flip_display();
        }
    }

    // Liberar memoria
    al_destroy_font(fuente);
    al_destroy_timer(timer);
    al_destroy_event_queue(cola);
    al_destroy_display(ventana);

    return 0;
}