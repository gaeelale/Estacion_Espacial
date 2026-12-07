#include <iostream>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include "Menu.h"
#include "Personajes.h"
#include "Jugador.h"
#include "PanelMisiones.h"
#include "ObjetosEscenario.h"
#include "InventarioVisual.h"

using namespace std;

// Dimensiones de la ventana
const int ANCHO = 1200;
const int ALTO = 800;

// Detectar si el mouse esta sobre un boton
bool sobreBoton(int mx, int my, int x, int y, int w, int h)
{
    return mx >= x && mx <= x + w &&
           my >= y && my <= y + h;
}

// Dibujar un boton
void dibujarBoton(ALLEGRO_FONT *fuente, const char *texto,
                  int x, int y, int w, int h,
                  ALLEGRO_COLOR color)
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

// Funcion para dibujar las barras de recursos
void dibujarBarra(ALLEGRO_FONT *fuente,
                  const char *nombre,
                  float valor,
                  int x, int y,
                  int ancho, int alto,
                  ALLEGRO_COLOR color)
{
    // Nombre del recurso
    al_draw_text(
        fuente,
        al_map_rgb(255, 255, 255),
        x, y - 15,
        ALLEGRO_ALIGN_LEFT,
        nombre);

    // Fondo de la barra
    al_draw_filled_rounded_rectangle(
        x, y,
        x + ancho, y + alto,
        5, 5,
        al_map_rgb(65, 60, 85));

    // Cantidad disponible del recurso
    float relleno = ancho * (valor / 100.0f);

    if (relleno > 0)
    {
        al_draw_filled_rectangle(
            x, y,
            x + relleno, y + alto,
            color);
    }

    // Contorno de la barra
    al_draw_rounded_rectangle(
        x, y,
        x + ancho, y + alto,
        5, 5,
        al_map_rgb(210, 200, 230),
        1);

    // Mostrar porcentaje
    al_draw_textf(
        fuente,
        al_map_rgb(255, 255, 255),
        x + ancho, y - 15,
        ALLEGRO_ALIGN_RIGHT,
        "%.0f%%", valor);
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

    // Inicializar complemento de imagenes
    if (!al_init_image_addon())
    {
        cout << "Error al inicializar imagenes" << endl;
        return -1;
    }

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

    // Comprobar los recursos
    if (!fuente || !cola || !timer)
    {
        cout << "Error al crear los recursos" << endl;

        if (fuente)
            al_destroy_font(fuente);

        if (cola)
            al_destroy_event_queue(cola);

        if (timer)
            al_destroy_timer(timer);

        al_destroy_display(ventana);

        return -1;
    }

    int resultado = 0;

    {
        // Crear los objetos principales del videojuego
        Personajes personajes;
        ObjetosEscenario objetosEscenario;
        Jugador jugador;
        PanelMisiones panelMisiones;
        vector<Mision> misiones;
        Monticulo emergencias;
        InventarioVisual inventarioVisual;

        if (!personajes.cargarImagenes())
        {
            cout << "Error al cargar personajes" << endl;
            resultado = -1;
        }
        else
        {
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
            // 3 = Escenario del videojuego
            int pantalla = 0;

            int personajeSeleccionado = -1;

            int mx = 0;
            int my = 0;

            // Cargar las imagenes de los objetos
            if (!objetosEscenario.cargar())
            {
                cout << "Error al cargar los objetos" << endl;
            }

            // Cargar las imagenes del inventario
            if (!inventarioVisual.cargar())
            {
                cout << "Error al cargar inventario visual" << endl;
            }

            al_start_timer(timer);

            while (ejecutando)
            {
                ALLEGRO_EVENT evento;
                al_wait_for_event(cola, &evento);

                // Cerrar ventana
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
                        {
                            pantalla = 1;
                        }

                        // Boton Creditos
                        else if (sobreBoton(mx, my, 400, 420, 400, 80))
                        {
                            pantalla = 2;
                        }

                        // Boton Salir
                        else if (sobreBoton(mx, my, 400, 540, 400, 80))
                        {
                            ejecutando = false;
                        }
                    }

                    else if (pantalla == 1)
                    {
                        // Seleccionar personaje
                        int seleccionado =
                            personajes.seleccionar(mx, my);

                        if (seleccionado != -1)
                        {
                            personajeSeleccionado = seleccionado;

                            jugador.iniciar(
                                personajes.obtenerNombre(seleccionado),
                                seleccionado);

                            // Nueva partida: seleccionar tres misiones sin repetir.
                            misiones = generarMisionesAleatorias();
                            emergencias.limpiar();
                            for (const Mision &mision : misiones)
                            {
                                emergencias.insertar(Emergencia(
                                    mision.obtenerId(), mision.obtenerNombre(),
                                    mision.obtenerPrioridad()));
                            }
                            if (panelMisiones.estaVisible())
                                panelMisiones.alternar();

                            objetosEscenario.reiniciar();

                            inventarioVisual.seleccionar(0);

                            pantalla = 3;
                        }

                        else if (sobreBoton(mx, my, 400, 600, 400, 80))
                        {
                            pantalla = 0;
                        }
                    }

                    else if (pantalla == 2)
                    {
                        if (sobreBoton(mx, my, 400, 600, 400, 80))
                        {
                            pantalla = 0;
                        }
                    }
                }

                // Recoger objetos con la tecla E
                if (evento.type == ALLEGRO_EVENT_KEY_DOWN &&
                    pantalla == 3 && jugador.estaVivo() &&
                    !panelMisiones.estaVisible() &&
                    evento.keyboard.keycode == ALLEGRO_KEY_E)
                {
                    cout << "Tecla E presionada" << endl;

                    if (objetosEscenario.recoger(jugador))
                    {
                        cout << "Objeto guardado en inventario" << endl;
                    }
                    else
                    {
                        cout << "No se pudo recoger el objeto" << endl;
                    }
                }

                // Seleccionar y utilizar objetos del inventario
                if (evento.type == ALLEGRO_EVENT_KEY_DOWN &&
                    pantalla == 3 && jugador.estaVivo() &&
                    !panelMisiones.estaVisible())
                {
                    int tecla = evento.keyboard.keycode;

                    // Seleccionar una casilla del 1 al 5
                    if (tecla >= ALLEGRO_KEY_1 &&
                        tecla <= ALLEGRO_KEY_5)
                    {
                        inventarioVisual.seleccionar(
                            tecla - ALLEGRO_KEY_1);
                    }

                    // Utilizar objeto con la tecla F
                    if (tecla == ALLEGRO_KEY_F)
                    {
                        int posicion =
                            inventarioVisual.obtenerSeleccionado();

                        Inventario &inventario =
                            jugador.obtenerInventario();

                        if (posicion < inventario.obtenerCantidad())
                        {
                            Objeto *objeto =
                                inventario.obtenerObjeto(posicion);

                            if (objeto != nullptr)
                            {
                                jugador.utilizarObjeto(
                                    objeto->obtenerIdentificador());
                            }
                        }
                    }
                }

                // Regresar con ESC
                if (evento.type == ALLEGRO_EVENT_KEY_DOWN)
                {
                    if (evento.keyboard.keycode == ALLEGRO_KEY_M &&
                        pantalla == 3 && jugador.estaVivo())
                    {
                        panelMisiones.alternar();
                    }
                    else if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                    {
                        if (pantalla == 0)
                        {
                            ejecutando = false;
                        }
                        else if (pantalla == 3)
                        {
                            if (panelMisiones.estaVisible())
                                panelMisiones.alternar();
                            else
                                pantalla = 1;
                        }

                        else
                        {
                            pantalla = 0;
                        }
                    }
                }

                // Dibujar la interfaz
                if (evento.type == ALLEGRO_EVENT_TIMER)
                {
                    // Movimiento del jugador durante la partida
                    if (pantalla == 3 && !panelMisiones.estaVisible())
                    {
                        ALLEGRO_KEYBOARD_STATE teclado;

                        al_get_keyboard_state(&teclado);

                        bool arriba =
                            al_key_down(&teclado, ALLEGRO_KEY_W) ||
                            al_key_down(&teclado, ALLEGRO_KEY_UP);

                        bool abajo =
                            al_key_down(&teclado, ALLEGRO_KEY_S) ||
                            al_key_down(&teclado, ALLEGRO_KEY_DOWN);

                        bool izquierda =
                            al_key_down(&teclado, ALLEGRO_KEY_A) ||
                            al_key_down(&teclado, ALLEGRO_KEY_LEFT);

                        bool derecha =
                            al_key_down(&teclado, ALLEGRO_KEY_D) ||
                            al_key_down(&teclado, ALLEGRO_KEY_RIGHT);

                        jugador.mover(
                            arriba,
                            abajo,
                            izquierda,
                            derecha);

                        // Disminuir el oxigeno durante la partida
                        if (jugador.estaVivo())
                        {
                            jugador.reducirOxigeno(0.00005556f);
                        }
                    }

                    al_clear_to_color(al_map_rgb(25, 24, 47));

                    // Menu principal
                    if (pantalla == 0)
                    {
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

                    // Seleccion de personajes
                    else if (pantalla == 1)
                    {
                        personajes.dibujarSeleccion(
                            fuente, mx, my);
                    }

                    // Creditos
                    else if (pantalla == 2)
                    {
                        al_draw_text(
                            fuente,
                            al_map_rgb(255, 255, 255),
                            600, 200,
                            ALLEGRO_ALIGN_CENTER,
                            "CREDITOS");

                        al_draw_text(
                            fuente,
                            al_map_rgb(200, 200, 230),
                            600, 300,
                            ALLEGRO_ALIGN_CENTER,
                            "Proyecto Final - Estructuras de Datos II");

                        al_draw_text(
                            fuente,
                            al_map_rgb(200, 200, 230),
                            600, 350,
                            ALLEGRO_ALIGN_CENTER,
                            "Ingenieria en Sistemas Computacionales");
                    }

                    // Escenario del videojuego
                    else if (pantalla == 3)
                    {
                        // Fondo del escenario
                        al_draw_filled_rounded_rectangle(
                            0, 100, 1200, 680,
                            15, 15,
                            al_map_rgb(45, 43, 65));

                        // Cuadricula vertical del piso
                        for (int x = 0; x < ANCHO; x += 80)
                        {
                            al_draw_line(
                                x, 100, x, 680,
                                al_map_rgb(65, 62, 85), 1);
                        }

                        // Cuadricula horizontal del piso
                        for (int y = 100; y <= 680; y += 80)
                        {
                            al_draw_line(
                                0, y, 1200, y,
                                al_map_rgb(65, 62, 85), 1);
                        }

                        // Titulo del escenario
                        al_draw_text(
                            fuente,
                            al_map_rgb(220, 200, 250),
                            600, 25,
                            ALLEGRO_ALIGN_CENTER,
                            "ESTACION ESPACIAL");

                        // Nombre del personaje
                        al_draw_text(
                            fuente,
                            al_map_rgb(255, 255, 255),
                            30, 60,
                            ALLEGRO_ALIGN_LEFT,
                            jugador.obtenerNombre().c_str());

                        // Dibujar los objetos del escenario
                        objetosEscenario.dibujar();

                        // Dibujar al jugador
                        jugador.dibujar(personajes);

                        // Barra de salud
                        dibujarBarra(
                            fuente,
                            "SALUD",
                            jugador.obtenerSalud(),
                            850, 35,
                            300, 15,
                            al_map_rgb(235, 160, 185));

                        // Barra de oxigeno
                        dibujarBarra(
                            fuente,
                            "OXIGENO",
                            jugador.obtenerOxigeno(),
                            850, 75,
                            300, 15,
                            al_map_rgb(150, 205, 235));

                        // Comprobar si termino la partida
                        if (!jugador.estaVivo())
                        {
                            al_draw_filled_rectangle(
                                0, 100, 1200, 680,
                                al_map_rgba(0, 0, 0, 190));

                            al_draw_text(
                                fuente,
                                al_map_rgb(255, 170, 190),
                                600, 350,
                                ALLEGRO_ALIGN_CENTER,
                                "FIN DE LA PARTIDA");

                            al_draw_text(
                                fuente,
                                al_map_rgb(255, 255, 255),
                                600, 390,
                                ALLEGRO_ALIGN_CENTER,
                                "Presiona ESC para regresar");
                        }

                        // Dibujar el inventario visual
                        inventarioVisual.dibujar(
                            jugador.obtenerInventario(),
                            fuente);

                        // Instrucciones del videojuego
                        al_draw_text(
                            fuente,
                            al_map_rgb(200, 200, 230),
                            600, 780,
                            ALLEGRO_ALIGN_CENTER,
                            "WASD/Flechas: Mover | E: Recoger | 1-5: Seleccionar | F: Usar | M: Misiones | ESC: Regresar");
                    }

                    // Boton regresar
                    if (pantalla == 1 || pantalla == 2)
                    {
                        dibujarBoton(
                            fuente, "REGRESAR",
                            400, 600, 400, 80,
                            al_map_rgb(195, 175, 230));
                    }

                    // Mostrar version fuera de la partida
                    if (pantalla != 3)
                    {
                        al_draw_text(
                            fuente,
                            al_map_rgb(170, 165, 195),
                            600, 760,
                            ALLEGRO_ALIGN_CENTER,
                            "Version 0.2");
                    }

                    // Dibujar el panel encima del escenario.
                    if (pantalla == 3 && jugador.estaVivo())
                        panelMisiones.dibujar(fuente, misiones, emergencias,
                                              ANCHO, ALTO);

                    al_flip_display();
                }
            }

            al_stop_timer(timer);
        }

        // Los destructores liberan sus recursos
    }

    // Liberar recursos de Allegro
    al_destroy_font(fuente);
    al_destroy_timer(timer);
    al_destroy_event_queue(cola);
    al_destroy_display(ventana);

    return resultado;
}
