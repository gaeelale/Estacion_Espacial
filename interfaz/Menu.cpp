#include <iostream>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <array>
#include <algorithm>
#include "Menu.h"
#include "Personajes.h"
#include "Jugador.h"
#include "PanelMisiones.h"
#include "ObjetosEscenario.h"
#include "InventarioVisual.h"
#include "../logica/Alien.h"
#include "../mapa/mapa.h"
#include "../estructuras/Grafo.h"
#include "Celular.h"
#include <random>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

const int ANCHO = 1200;
const int ALTO = 800;
const float ZOOM = 1.5f;

bool sobreBoton(int mx, int my, int x, int y, int w, int h)
{
    return mx >= x && mx <= x + w && my >= y && my <= y + h;
}

// Identidad visual y creditos: edita estos tres nombres.
static const char* CREDITOS_EQUIPO[] = {"Gael", "Hosanna", "Alexandra"};
static void textoGrande(ALLEGRO_FONT* f, const char* s, float x, float y, float escala, ALLEGRO_COLOR color) {
    ALLEGRO_TRANSFORM anterior = *al_get_current_transform(), t;
    al_identity_transform(&t); al_scale_transform(&t,escala,escala);
    al_use_transform(&t); al_draw_text(f,color,x/escala,y/escala,ALLEGRO_ALIGN_CENTER,s);
    al_use_transform(&anterior);
}
static void fondoGalaxia() {
    al_clear_to_color(al_map_rgb(19,21,42));
    for(int i=0;i<110;++i) {
        float x=(i*137+31)%1200, y=(i*83+17)%800;
        float brillo=0.5f+0.5f*std::sin(al_get_time()*1.5+i);
        al_draw_filled_circle(x,y,i%9==0?2:1,al_map_rgb(100+int(90*brillo),110+int(80*brillo),165+int(70*brillo)));
    }
    al_draw_filled_circle(1050,160,86,al_map_rgb(65,65,111));
    al_draw_ellipse(1050,160,125,30,al_map_rgb(158,145,205),3);
    al_draw_filled_circle(130,620,45,al_map_rgb(62,96,115));
}

// Dibujar un boton
void dibujarBoton(ALLEGRO_FONT *fuente, const char *texto, int x, int y, int w, int h, ALLEGRO_COLOR color)
{
    al_draw_filled_rounded_rectangle(x,y+5,x+w,y+h+5,16,16,al_map_rgb(10,12,25));
    al_draw_filled_rounded_rectangle(x,y,x+w,y+h,16,16,color);
    al_draw_rounded_rectangle(x+3,y+3,x+w-3,y+h-3,13,13,al_map_rgb(245,238,255),1);
    textoGrande(fuente,texto,x+w/2,y+h/2-8,2,al_map_rgb(35,30,55));
}

// Dibujar las barras de salud y oxigeno
void dibujarBarra(ALLEGRO_FONT *fuente,
                  const char *nombre,
                  float valor,
                  int x, int y,
                  int ancho, int alto,
                  ALLEGRO_COLOR color)
{

    al_draw_text(
        fuente,
        al_map_rgb(255, 255, 255),
        x, y - 15,
        ALLEGRO_ALIGN_LEFT,
        nombre);


    al_draw_filled_rounded_rectangle(
        x, y,
        x + ancho, y + alto,
        5, 5,
        al_map_rgb(65, 60, 85));

    // Cantidad disponible
    float relleno = ancho * (valor / 100.0f);

    if (relleno > 0)
    {
        al_draw_filled_rounded_rectangle(
            x, y, x + relleno, y + alto, 4, 4, color);
    }

    al_draw_rounded_rectangle(
        x, y,
        x + ancho, y + alto,
        5, 5,
        al_map_rgb(210, 200, 230),
        1);

    al_draw_textf(
        fuente,
        al_map_rgb(255, 255, 255),
        x + ancho, y - 15,
        ALLEGRO_ALIGN_RIGHT,
        "%.0f%%", valor);
}


// Etiqueta flotante centrada en el punto de interaccion.
static void etiquetaZona(ALLEGRO_FONT* fuente, float x, float y,
                         const string& titulo, const string& estado,
                         ALLEGRO_COLOR acento)
{
    float mitad = max(58.0f, 12.0f + 0.5f * max(
        al_get_text_width(fuente, titulo.c_str()),
        al_get_text_width(fuente, estado.c_str())));
    float h = al_get_font_line_height(fuente);
    float base = y - 22.0f + 2.0f * sin(al_get_time()*2.5);
    float arriba = base - 2*h - 16;
    al_draw_filled_rounded_rectangle(x-mitad, arriba+3, x+mitad, base+3,
        7, 7, al_premul_rgba(12,13,26,150));
    al_draw_filled_triangle(x-5,base-1,x+5,base-1,x,base+6,acento);
    al_draw_filled_rounded_rectangle(x-mitad, arriba, x+mitad, base,
        7, 7, al_map_rgb(32,33,55));
    al_draw_rounded_rectangle(x-mitad, arriba, x+mitad, base,
        7, 7, acento, 1);
    al_draw_text(fuente, acento, x, arriba+5, ALLEGRO_ALIGN_CENTER, titulo.c_str());
    al_draw_text(fuente, al_map_rgb(242,235,255), x, arriba+9+h,
        ALLEGRO_ALIGN_CENTER, estado.c_str());
}

int iniciarMenu()
{

    if (!al_init())
    {
        cout << "Error al inicializar Allegro" << endl;
        return -1;
    }

    // Inicializar teclado
    if (!al_install_keyboard())
    {
        cout << "Error al instalar el teclado" << endl;
        return -1;
    }

    // Inicializar mouse
    if (!al_install_mouse())
    {
        cout << "Error al instalar el mouse" << endl;
        return -1;
    }

    // Inicializar primitivas
    if (!al_init_primitives_addon())
    {
        cout << "Error al inicializar primitivas" << endl;
        return -1;
    }

    al_init_font_addon();

    // Inicializar imagenes
    if (!al_init_image_addon())
    {
        cout << "Error al inicializar imagenes" << endl;
        return -1;
    }

    // Crear ventana
    ALLEGRO_DISPLAY *ventana =
        al_create_display(ANCHO, ALTO);

    if (!ventana)
    {
        cout << "Error al crear la ventana" << endl;
        return -1;
    }

    al_set_window_title(
        ventana, "GALAXY ESCAPE");

    // Crear recursos
    ALLEGRO_FONT *fuente =
        al_create_builtin_font();

    ALLEGRO_EVENT_QUEUE *cola =
        al_create_event_queue();

    ALLEGRO_TIMER *timer =
        al_create_timer(1.0 / 60.0);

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

    // SISTEMA DE AUDIO
    ALLEGRO_SAMPLE* sonidoPaso = nullptr;
    ALLEGRO_SAMPLE* efectos[18] = {};
    const char* nombresAudio[] = {"sonidos/Click.wav", "sonidos/Seleccion.wav", "sonidos/Casilla.wav", "sonidos/Panel.wav", "sonidos/Recoger_Objeto.wav", "sonidos/Consumible.wav", "sonidos/Entregar_Objeto.wav", "sonidos/Tarjeta.wav", "sonidos/Puerta.wav", "sonidos/Salud.wav", "sonidos/Alarma.wav", "sonidos/Cuenta.wav", "sonidos/Victoria.wav", "sonidos/Derrota.wav", "sonidos/Error.wav", "sonidos/Musica_Menu.wav", "sonidos/Ambiente.wav", "sonidos/Musica_Escape.wav"};
    auto sonar = [&](int i) { if (efectos[i]) al_play_sample(efectos[i], 0.45f, 0, 1, ALLEGRO_PLAYMODE_ONCE, nullptr); };
    ALLEGRO_SAMPLE_INSTANCE* fondo = nullptr;
    int fondoActual = -1;
    ALLEGRO_SAMPLE* oxigenoBajo = nullptr;
    ALLEGRO_SAMPLE* oxigenoCritico = nullptr;
    int ticksAlerta = 0;
    int nivelAnterior = 0;
    bool aviso50 = false;

    double ultimoPaso = -1.0;

    // Inicializar audio antes de cargar al alien
    if (al_install_audio() &&
        al_init_acodec_addon() &&
        al_reserve_samples(24))
    {
        sonidoPaso =
            al_load_sample("sonidos/Paso_Metal.wav");
        for (int i=0; i<18; ++i) efectos[i] = al_load_sample(nombresAudio[i]);
        oxigenoBajo = al_load_sample("sonidos/Oxigeno_Bajo.wav");
        oxigenoCritico = al_load_sample("sonidos/Oxigeno_Critico.wav");
    }

    if (!sonidoPaso)
    {
        cout << "No se pudo cargar el sonido de pasos"
             << endl;
    }

    int resultado = 0;

    {

        // OBJETOS PRINCIPALES
        Personajes personajes;
        ObjetosEscenario objetosEscenario;

        Mapa mapa;

        Jugador jugador;
        PanelMisiones panelMisiones;

        Grafo grafo;
        Celular celular;

        vector<Mision> misiones;

        Monticulo emergencias;
        InventarioVisual inventarioVisual;

        // ALIEN VERDE
        // Crear tres aliens con diferentes estadisticas
        Alien normal(2.0f, 5, 180);
        Alien rapido(2.8f, 3, 220);
        Alien fuerte(1.4f, 10, 150);

        // Arreglo de enemigos
        std::array<Alien*, 3> aliens =
        {
            &normal,
            &rapido,
            &fuerte
        };

        // Generadores de numeros aleatorios
        std::srand(
            static_cast<unsigned>(std::time(nullptr)));

        std::mt19937 azar(std::random_device{}());

        // Seleccionar una de las ocho zonas
        std::uniform_int_distribution<int>
            zonaAleatoria(0, 7);

        // Cargar las 12 imagenes y sonidos del alien
        // Cargar recursos de los tres aliens
        for (Alien* alien : aliens)
        {
            if (!alien->cargar("Verde"))
            {
                cout << "Error al cargar alien" << endl;
            }
        }

        // Cargar personajes
        if (!personajes.cargarImagenes())
        {
            cout << "Error al cargar personajes" << endl;

            resultado = -1;
        }
        else
        {
            // Registrar eventos
            al_register_event_source(
                cola,
                al_get_display_event_source(ventana));

            al_register_event_source(
                cola,
                al_get_mouse_event_source());

            al_register_event_source(
                cola,
                al_get_keyboard_event_source());

            al_register_event_source(
                cola,
                al_get_timer_event_source(timer));

            bool ejecutando = true;

            // 0 = Menu principal
            // 1 = Seleccion de personajes
            // 2 = Creditos
            // 3 = Escenario del videojuego

            int pantalla = 0;
            double ultimoSalud = -100;
            int ultimoSegundo = -1;
            // 4 = Victoria, 5 = Derrota
            double limiteEscape = 0;
            const float puertaX = 976, puertaY = 336;
            const double tiempoEscape = 30.0;

            int personajeSeleccionado = -1;

            int mx = 0;
            int my = 0;

            // Cargar mapa
            if (!mapa.cargar("mapa/nave-espacial.png",
                             "mapa/nave-espacial.tmx",
                             ANCHO, ALTO))
            {
                cout << "Error al cargar el mapa!" << endl;
            }

            // Cargar objetos del escenario
            if (!objetosEscenario.cargar())
            {
                cout << "Error al cargar los objetos"
                     << endl;
            }

            // Cargar inventario visual
            if (!inventarioVisual.cargar())
            {
                cout << "Error al cargar inventario visual"
                     << endl;
            }

            al_start_timer(timer);

            // CICLO PRINCIPAL DEL VIDEOJUEGO
            while (ejecutando)
            {
                ALLEGRO_EVENT evento;

                al_wait_for_event(cola, &evento);
                int pantallaAnterior = pantalla;
                const bool escapeYaActivo = limiteEscape > 0;

                // Cerrar ventana
                if (evento.type ==
                    ALLEGRO_EVENT_DISPLAY_CLOSE)
                {
                    ejecutando = false;
                }

                // Obtener posicion del mouse
                if (evento.type ==
                    ALLEGRO_EVENT_MOUSE_AXES)
                {
                    mx = evento.mouse.x;
                    my = evento.mouse.y;
                }

                // EVENTOS DEL MOUSE
                if (evento.type ==
                        ALLEGRO_EVENT_MOUSE_BUTTON_DOWN &&
                    evento.mouse.button == 1)
                {
                    mx = evento.mouse.x;
                    my = evento.mouse.y;

                    // Abrir o cerrar el celular de navegacion
                    if (pantalla == 3){
                        celular.procesarClick(mx, my, grafo);
                    }

                    // Menu principal
                    if (pantalla == 0)
                    {
                        // Boton jugar
                        if (sobreBoton(
                            mx, my, 400, 300, 400, 80))
                        {
                            pantalla = 1;
                        }

                        // Boton creditos
                        else if (sobreBoton(
                            mx, my, 400, 420, 400, 80))
                        {
                            pantalla = 2;
                        }

                        // Boton salir
                        else if (sobreBoton(
                            mx, my, 400, 540, 400, 80))
                        {
                            ejecutando = false;
                        }
                    }

                    // Seleccion de personajes
                    else if (pantalla == 1)
                    {
                        int seleccionado =
                            personajes.seleccionar(mx, my);

                        if (seleccionado != -1)
                        {
                            personajeSeleccionado =
                                seleccionado;

                            // Inicializar jugador
                            jugador.iniciar(
                                personajes.obtenerNombre(
                                    seleccionado),
                                seleccionado);

                            // Generar una mision obligatoria y tres misiones
                            // aleatorias sin repetir
                            misiones =
                                generarMisionesAleatorias();

                            // Reiniciar monticulo
                            emergencias.limpiar();

                            for (const Mision &mision :
                                 misiones)
                            {
                                emergencias.insertar(
                                    Emergencia(
                                        mision.obtenerId(),
                                        mision.obtenerNombre(),
                                        mision.obtenerPrioridad()));
                            }

                            // Ocultar panel de misiones
                            if (panelMisiones.estaVisible())
                            {
                                panelMisiones.alternar();
                            }

                            // Reiniciar objetos
                            mapa.establecerPuertasAbiertas(false);
                            grafo.inicializarEstacion();
                            celular.reiniciar();
                            objetosEscenario.reiniciar(misiones);       
                            limiteEscape = 0;

                            // INICIAR AL ALIEN VERDE
                            // Ocho zonas disponibles
                            std::array<int, 8> zonas =
                            {
                                0, 1, 2, 3, 4, 5, 6, 7
                            };

                            // Mezclar las zonas aleatoriamente
                            std::shuffle(
                                zonas.begin(),
                                zonas.end(),
                                azar);

                            // Cada alien aparece en una zona diferente
                            for (int i = 0; i < 3; i++){
                                aliens[i]->iniciar(jugador, zonas[i], mapa);
                            }

                            // Reiniciar inventario
                            inventarioVisual.seleccionar(0);

                            // Reiniciar sonidos y alertas
                            ultimoPaso = -1.0;
                            ultimoSalud = -100;
                            ultimoSegundo = -1;
                            ticksAlerta = 0;
                            nivelAnterior = 0;
                            aviso50 = false;

                            // Entrar al videojuego
                            pantalla = 3;
                        }

                        // Regresar al menu
                        else if (sobreBoton(
                            mx, my, 400, 600, 400, 80))
                        {
                            pantalla = 0;
                        }
                    }

                    // Otra partida: volver a seleccionar personaje.
                    else if (pantalla == 4 || pantalla == 5)
                    {
                        if (sobreBoton(mx, my, 400, 460, 400, 80)) pantalla = 1;
                        else if (sobreBoton(mx, my, 400, 560, 400, 80)) pantalla = 0;
                    }
                    // Pantalla de creditos
                    else if (pantalla == 2)
                    {
                        if (sobreBoton(
                            mx, my, 400, 600, 400, 80))
                        {
                            pantalla = 0;
                        }
                    }
                }

                // =====================================
                // RECOGER OBJETOS CON E
                // =====================================

                if (evento.type ==
                        ALLEGRO_EVENT_KEY_DOWN &&
                    pantalla == 3 &&
                    jugador.estaVivo() &&
                    !todasCompletadas(misiones) &&
                    !panelMisiones.estaVisible() &&
                    evento.keyboard.keycode ==
                        ALLEGRO_KEY_E)
                {
                    cout << "Tecla E presionada" << endl;

                    if (objetosEscenario.recoger(jugador))
                    {
                        sonar(4);
                        cout << "Objeto guardado en inventario"
                             << endl;
                    }
                    else
                    {
                        sonar(14);
                        cout << "No se pudo recoger el objeto"
                             << endl;
                    }
                }

                // =====================================
                // INVENTARIO
                // =====================================

                if (evento.type ==
                        ALLEGRO_EVENT_KEY_DOWN &&
                    pantalla == 3 &&
                    jugador.estaVivo() &&
                    !panelMisiones.estaVisible())
                {
                    int tecla =
                        evento.keyboard.keycode;

                    int casillaAnterior = inventarioVisual.obtenerSeleccionado();
                    // Seleccionar casillas del 1 al 5
                    if (tecla >= ALLEGRO_KEY_1 &&
                        tecla <= ALLEGRO_KEY_5)
                    {
                        inventarioVisual.seleccionar(
                            tecla - ALLEGRO_KEY_1);
                    }

                    // Seleccionar entre las diez casillas
                    if (tecla == ALLEGRO_KEY_0)
                        inventarioVisual.seleccionar(9);
                    if (tecla >= ALLEGRO_KEY_6 && tecla <= ALLEGRO_KEY_9)
                        inventarioVisual.seleccionar(5 + tecla - ALLEGRO_KEY_6);
                    if (tecla == ALLEGRO_KEY_Q)
                        inventarioVisual.seleccionar(inventarioVisual.obtenerSeleccionado() - 1);
                    if (tecla == ALLEGRO_KEY_R)
                        inventarioVisual.seleccionar(inventarioVisual.obtenerSeleccionado() + 1);

                    if (casillaAnterior != inventarioVisual.obtenerSeleccionado()) sonar(2);
                    // Entregar todos los requisitos de una mision cercana.
                    if (tecla == ALLEGRO_KEY_G)
                    {
                        for (Mision& m : misiones)
                        {
                            if (m.entregar(jugador.obtenerInventario(),
                                jugador.obtenerX() + 16, jugador.obtenerY() + 26))
                            {
                                sonar(6);
                                emergencias.eliminar(m.obtenerId());
                                if (m.obtenerId() == 1) {
                                    mapa.establecerPuertasAbiertas(true);
                                    sonar(7); sonar(8);
                                    grafo.establecerConexion(7, 8, true);
                                    grafo.establecerConexion(7, 10, true);
                                }
                                if (todasCompletadas(misiones))
                                {
                                    limiteEscape = al_get_time() + tiempoEscape;
                                    sonar(10);
                                }
                                break;
                            }
                        }
                    }

                    // Usar el primer objeto del grupo seleccionado
                    if (tecla == ALLEGRO_KEY_F)
                    {
                        Inventario &inventario = jugador.obtenerInventario();
                        Objeto *objeto = inventarioVisual.obtenerObjetoSeleccionado(inventario);
                        if (objeto != nullptr)
                        {
                            int id = objeto->obtenerIdentificador();
                            bool reservado = false;
                            for (const Mision& m : misiones)
                                if (!m.estaCompletada() && m.requiereObjeto(id)) reservado = true;
                            if (!reservado && (id == 4 || id == 5))
                                if (jugador.utilizarObjeto(id)) sonar(5);
                        }
                    }
                }

                // Escapar solo despues de completar todas las misiones.
                if (evento.type == ALLEGRO_EVENT_KEY_DOWN &&
                    evento.keyboard.keycode == ALLEGRO_KEY_G && pantalla == 3 &&
                    jugador.estaVivo() && escapeYaActivo && mapa.estanPuertasAbiertas() && limiteEscape > al_get_time())
                {
                    float dx = jugador.obtenerX() + 16 - puertaX;
                    float dy = jugador.obtenerY() + 26 - puertaY;
                    if (dx*dx + dy*dy <= 40*40)
                    {
                        pantalla = 4;
                        if (al_is_audio_installed()) al_stop_samples();
                    }
                }

                // =====================================
                // PANEL DE MISIONES Y ESC
                // =====================================

                if (evento.type ==
                    ALLEGRO_EVENT_KEY_DOWN)
                {
                    // Mostrar u ocultar misiones con M
                    if (evento.keyboard.keycode ==
                            ALLEGRO_KEY_M &&
                        pantalla == 3 &&
                        jugador.estaVivo() && limiteEscape == 0)
                    {
                        panelMisiones.alternar();

                        if (panelMisiones.estaVisible() &&
                            al_is_audio_installed())
                        {
                            al_stop_samples();
                        }
                        sonar(3);
                    }

                    // Regresar con ESC
                    else if (evento.keyboard.keycode ==
                             ALLEGRO_KEY_ESCAPE)
                    {
                        if (al_is_audio_installed())
                        {
                            al_stop_samples();
                        }

                        if (pantalla == 0)
                        {
                            ejecutando = false;
                        }
                        else if (pantalla == 3)
                        {
                            if (panelMisiones.estaVisible())
                            {
                                panelMisiones.alternar();
                            }
                            else
                            {
                                pantalla = 1;
                            }
                        }
                        else
                        {
                            pantalla = 0;
                        }
                    }
                }

                // =====================================
                // ACTUALIZACION DEL VIDEOJUEGO
                // =====================================

                if (evento.type == ALLEGRO_EVENT_TIMER){
                    // actualizar informacion de navegacion
                    if (pantalla == 3){
                        int habitacionActual = mapa.obtenerNodoEn(jugador.obtenerX() + 16, jugador.obtenerY() + 16);

                        celular.actualizar(habitacionActual, grafo);
                    }
                    if (pantalla == 3 && (!jugador.estaVivo() ||
                        (limiteEscape > 0 && al_get_time() >= limiteEscape)))
                    {
                        pantalla = 5;
                        if (al_is_audio_installed()) al_stop_samples();
                    }
                    // Actualizar solamente durante
                    // una partida activa
                    if (pantalla == 3 &&
                        !panelMisiones.estaVisible() &&
                        jugador.estaVivo())
                    {
                        ALLEGRO_KEYBOARD_STATE teclado;

                        al_get_keyboard_state(&teclado);

                        // Movimiento hacia arriba
                        bool arriba =
                            al_key_down(
                                &teclado, ALLEGRO_KEY_W) ||
                            al_key_down(
                                &teclado, ALLEGRO_KEY_UP);

                        // Movimiento hacia abajo
                        bool abajo =
                            al_key_down(
                                &teclado, ALLEGRO_KEY_S) ||
                            al_key_down(
                                &teclado, ALLEGRO_KEY_DOWN);

                        // Movimiento hacia izquierda
                        bool izquierda =
                            al_key_down(
                                &teclado, ALLEGRO_KEY_A) ||
                            al_key_down(
                                &teclado, ALLEGRO_KEY_LEFT);

                        // Movimiento hacia derecha
                        bool derecha =
                            al_key_down(
                                &teclado, ALLEGRO_KEY_D) ||
                            al_key_down(
                                &teclado, ALLEGRO_KEY_RIGHT);

                        // Guardar posicion anterior
                        float xAnterior =
                            jugador.obtenerX();

                        float yAnterior =
                            jugador.obtenerY();

                        // Mover jugador
                        jugador.mover(
                            arriba,
                            abajo,
                            izquierda,
                            derecha,
                            mapa);

                        // =================================
                        // SONIDO DE PASOS DEL JUGADOR
                        // =================================

                        bool caminando =
                            jugador.obtenerX() != xAnterior ||
                            jugador.obtenerY() != yAnterior;

                        if (caminando &&
                            jugador.estaVivo() &&
                            sonidoPaso)
                        {
                            double tiempo = al_get_time();

                            if (tiempo - ultimoPaso >= 0.25)
                            {
                                al_play_sample(
                                    sonidoPaso,
                                    0.45f,
                                    0.0f,
                                    1.0f,
                                    ALLEGRO_PLAYMODE_ONCE,
                                    nullptr);

                                ultimoPaso = tiempo;
                            }
                        }
                        else
                        {
                            ultimoPaso = -1.0;
                        }

                        // =================================
                        // OXIGENO Y ALIEN VERDE
                        // =================================

                        if (jugador.estaVivo())
                        {
                            // Disminuir oxigeno
                            jugador.reducirOxigeno(100.0f / (600.0f * 60.0f));
                            if (jugador.obtenerSalud() <= 25 && al_get_time()-ultimoSalud >= 8) { sonar(9); ultimoSalud = al_get_time(); }
                            float oxigeno = jugador.obtenerOxigeno();
                            if (oxigeno <= 0.0f)
                                jugador.recibirDanio(5.0f / 60.0f);

                            // Alertas de oxigeno durante el juego activo.
                            int nivel = oxigeno <= 10 ? 2 : (oxigeno <= 25 ? 1 : 0);
                            if (oxigeno > 50) aviso50 = false;
                            if (oxigeno <= 50 && !aviso50)
                            {
                                aviso50 = true;
                                if (nivel == 0 && oxigenoBajo)
                                    al_play_sample(oxigenoBajo, 0.6f, 0, 1, ALLEGRO_PLAYMODE_ONCE, nullptr);
                            }
                            if (nivel != nivelAnterior) ticksAlerta = 0;
                            if (nivel > 0)
                            {
                                if (ticksAlerta == 0)
                                {
                                    ALLEGRO_SAMPLE* alerta = nivel == 2 ? oxigenoCritico : oxigenoBajo;
                                    if (alerta) al_play_sample(alerta, 0.6f, 0, 1, ALLEGRO_PLAYMODE_ONCE, nullptr);
                                }
                                ticksAlerta = (ticksAlerta + 1) % (nivel == 2 ? 180 : 600);
                            }
                            nivelAnterior = nivel;

                            // Actualizar movimiento,
                            // animaciones y sonidos del alien
                            // Actualizar todos los enemigos mediante polimorfismo
                            for (Enemigo* enemigo : aliens)
                            {
                                enemigo->actualizar(jugador, mapa);
                            }
                        }
                    }

                    // Reiniciar temporizador de pasos
                    // cuando no se esta jugando
                    if (pantalla != 3 ||
                        panelMisiones.estaVisible() ||
                        !jugador.estaVivo())
                    {
                        ultimoPaso = -1.0;
                    }

                    if (pantalla == 3 && limiteEscape > 0) {
                        int restante = (int)ceil(limiteEscape-al_get_time());
                        if (restante > 0 && restante <= 10 && restante != ultimoSegundo) { sonar(11); ultimoSegundo = restante; }
                    }
                    // Limpiar pantalla
                    al_clear_to_color(
                        al_map_rgb(25, 24, 47));

                    // =================================
                    // MENU PRINCIPAL
                    // =================================

                    if (pantalla == 0)
                    {
                        fondoGalaxia();
                        textoGrande(fuente,"GALAXY",600,65,6,al_map_rgb(224,214,255));
                        textoGrande(fuente,"ESCAPE",600,130,6,al_map_rgb(177,232,196));
                        al_draw_text(fuente,al_map_rgb(218,213,239),600,210,ALLEGRO_ALIGN_CENTER,"REPARA LA NAVE. REUNE A TU TRIPULACION. ESCAPA.");
                        for(int i=0;i<6;++i) {
                            float px= i<3 ? 105+i*85 : 855+(i-3)*85;
                            personajes.dibujarPersonaje(i,0,0,px,365+float(std::sin(al_get_time()*2+i)*12),80,80);
                        }
                        // Boton jugar
                        dibujarBoton(
                            fuente,
                            "JUGAR",
                            400, 300, 400, 80,
                            sobreBoton(
                                mx, my, 400, 300, 400, 80)
                                ? al_map_rgb(190, 245, 190)
                                : al_map_rgb(160, 210, 175));

                        // Boton creditos
                        dibujarBoton(
                            fuente,
                            "CREDITOS",
                            400, 420, 400, 80,
                            sobreBoton(
                                mx, my, 400, 420, 400, 80)
                                ? al_map_rgb(230, 210, 255)
                                : al_map_rgb(195, 175, 230));

                        // Boton salir
                        dibujarBoton(
                            fuente,
                            "SALIR",
                            400, 540, 400, 80,
                            sobreBoton(
                                mx, my, 400, 540, 400, 80)
                                ? al_map_rgb(255, 210, 225)
                                : al_map_rgb(230, 170, 195));
                    }

                    // SELECCION DE PERSONAJES
                    else if (pantalla == 1)
                    {
                        fondoGalaxia();
                        personajes.dibujarSeleccion(fuente, mx, my);
                    }

                    // =================================
                    // CREDITOS
                    // =================================

                    else if (pantalla == 2)
                    {
                        fondoGalaxia();
                        textoGrande(fuente,"CREDITOS",600,95,4,al_map_rgb(224,214,255));
                        al_draw_filled_rounded_rectangle(280,180,920,550,22,22,al_map_rgb(39,43,68));
                        al_draw_text(fuente,al_map_rgb(177,232,196),600,210,ALLEGRO_ALIGN_CENTER,"DESARROLLADO POR");
                        for(int i=0;i<3;++i)
                            textoGrande(fuente,CREDITOS_EQUIPO[i],600,255+i*55,2,al_map_rgb(245,235,255));
                        al_draw_text(fuente,al_map_rgb(215,205,240),600,450,ALLEGRO_ALIGN_CENTER,"Programacion II / Estructuras de Datos II");
                        al_draw_text(fuente,al_map_rgb(215,205,240),600,480,ALLEGRO_ALIGN_CENTER,"Ingenieria en Sistemas Computacionales - UAA");
                    }
 
                    // ESCENARIO DEL VIDEOJUEGO
                    else if (pantalla == 3){
                        // mapa de pantalla completa
                        al_clear_to_color(al_map_rgb(45, 43, 65));

                        // posicion de la camara
                        float camaraX = jugador.obtenerX() + 16.0f - (ANCHO / (2.0f*ZOOM));
                        float camaraY = jugador.obtenerY() + 26.0f - (ALTO / (2.0f*ZOOM));

                        // limitar la camara
                        camaraX = max(0.0f, min(camaraX, mapa.obtenerAnchoDibujado() - ANCHO/ZOOM));
                        camaraY = max(0.0f, min(camaraY, mapa.obtenerAltoDibujado() - ALTO/ZOOM));

                        ALLEGRO_TRANSFORM transformacion;
                        
                        al_identity_transform(&transformacion);
                        al_scale_transform(&transformacion, ZOOM, ZOOM);
                        al_translate_transform(&transformacion, -camaraX * ZOOM, -camaraY * ZOOM);
                        al_use_transform(&transformacion);

                        mapa.dibujar();

                        // Dibujar objetos
                        objetosEscenario.dibujar();

                        // Dibujar todos los enemigos
                        for (const Enemigo* enemigo : aliens)
                        {
                            enemigo->dibujar();
                        }

                        // Dibujar jugador
                        jugador.dibujar(personajes);

                        // Una sola etiqueta cercana evita textos superpuestos.
                        float px = jugador.obtenerX()+16, py = jugador.obtenerY()+26;
                        float distanciaSalida = std::hypot(px-puertaX, py-puertaY);
                        const Mision* cercana = nullptr;
                        float distancia = 145.0f;
                        for (const Mision& m : misiones)
                        {
                            if (m.estaCompletada()) continue;
                            if (m.obtenerId()==8 && !mapa.estanPuertasAbiertas()) continue;
                            float d = std::hypot(px-m.obtenerDestinoX(), py-m.obtenerDestinoY());
                            if (d < distancia) { distancia=d; cercana=&m; }
                        }
                        bool salidaActiva = limiteEscape > al_get_time() && mapa.estanPuertasAbiertas();
                        if (distanciaSalida <= 145.0f &&
                            (!cercana || distanciaSalida < distancia ||
                             (salidaActiva && distanciaSalida <= distancia)))
                        {
                            etiquetaZona(fuente, puertaX, puertaY, "EVACUACION",
                                salidaActiva ? (distanciaSalida <= 40 ? "[ G ] Escapar" : "Acercate a la salida")
                                : (!mapa.estanPuertasAbiertas() ? "CERRADA - Falta tarjeta" : "Completa las misiones"),
                                salidaActiva ? al_map_rgb(177,232,196) : al_map_rgb(237,169,186));
                        }
                        else if (cercana)
                        {
                            int total = (int)cercana->obtenerRequisitos().size();
                            int objetos = cercana->contarObjetos(jugador.obtenerInventario());
                            bool lista = total > 0 && objetos == total;
                            string estado = lista ? (distancia <= 40 ? "[ G ] Entregar" : "Acercate para entregar")
                                : "Objetos: " + to_string(objetos) + "/" + to_string(total);
                            etiquetaZona(fuente, cercana->obtenerDestinoX(), cercana->obtenerDestinoY(),
                                cercana->obtenerNombre(), estado,
                                lista ? al_map_rgb(177,232,196) : al_map_rgb(224,205,160));
                        }


                        ALLEGRO_TRANSFORM transformacionHUD;
                        al_identity_transform(&transformacionHUD);
                        al_use_transform(&transformacionHUD);

                        // HUD sobre el escenario (alfa premultiplicada)
                        al_draw_filled_rounded_rectangle(830, 8, 1170, 100, 12, 12,
                            al_premul_rgba(25, 24, 47, 190));
                        al_draw_filled_rounded_rectangle(15, 45, 200, 82, 8, 8,
                            al_premul_rgba(25, 24, 47, 190));
                        al_draw_filled_rounded_rectangle(475, 12, 725, 48, 8, 8,
                            al_premul_rgba(25, 24, 47, 190));
                        // Titulo del escenario
                        al_draw_text(
                            fuente,
                            al_map_rgb(220, 200, 250),
                            600, 25,
                            ALLEGRO_ALIGN_CENTER,
                            "GALAXY ESCAPE");

                        al_draw_text(
                            fuente,
                            al_map_rgb(255, 255, 255),
                            30, 60,
                            ALLEGRO_ALIGN_LEFT,
                            jugador.obtenerNombre().c_str());

                        // Barra de salud
                        dibujarBarra(
                            fuente,
                            "SALUD",
                            jugador.obtenerSalud(),
                            850, 35,
                            300, 15,
                            al_map_rgb(235, 160, 185));

                        dibujarBarra(
                            fuente,
                            "OXIGENO",
                            jugador.obtenerOxigeno(),
                            850, 75,
                            300, 15,
                            al_map_rgb(150, 205, 235));

                        // Cuenta regresiva de evacuacion.
                        if (limiteEscape > 0)
                        {
                            int segundos = (int)std::max(0.0, limiteEscape - al_get_time() + 0.999);
                            al_draw_textf(fuente, al_map_rgb(255, 180, 190), 600, 55,
                                ALLEGRO_ALIGN_CENTER, "ESCAPA: %02d s | G en la compuerta", segundos);
                        }

                        // Dibujar inventario visual
                        inventarioVisual.dibujar(
                            jugador.obtenerInventario(),
                            fuente);

                        // Mostrar controles
                        al_draw_filled_rounded_rectangle(190, 777, 1010, 798, 5, 5,
                            al_premul_rgba(25, 24, 47, 190));
                        al_draw_text(
                            fuente,
                            al_map_rgb(200, 200, 230),
                            600, 780,
                            ALLEGRO_ALIGN_CENTER,
                            "WASD: Mover | E: Recoger | 1-0/Q/R: Seleccionar | F: Usar | G: Entregar | M: Misiones | ESC: Salir");
                    }

                    if (pantalla == 4 || pantalla == 5)
                    {
                        fondoGalaxia();
                        ALLEGRO_TRANSFORM t;
                        al_identity_transform(&t);
                        al_scale_transform(&t, 4, 4);
                        al_use_transform(&t);
                        al_draw_text(fuente, pantalla == 4 ? al_map_rgb(181,217,199) : al_map_rgb(237,169,186),
                            150, 65, ALLEGRO_ALIGN_CENTER, pantalla == 4 ? "MISION CUMPLIDA!" : "MISION FALLIDA");
                        al_identity_transform(&t);
                        al_use_transform(&t);
                        al_draw_text(fuente, al_map_rgb(245,235,255), 600, 350, ALLEGRO_ALIGN_CENTER,
                            pantalla == 4 ? "Escapaste de la nave" : "No lograste escapar");
                        dibujarBoton(fuente, "OTRA PARTIDA", 400,460,400,80, al_map_rgb(181,217,199));
                        dibujarBoton(fuente, "MENU PRINCIPAL", 400,560,400,80, al_map_rgb(195,175,230));
                    }
                    // BOTON REGRESAR
                    if (pantalla == 1 ||
                        pantalla == 2)
                    {
                        dibujarBoton(
                            fuente,
                            "REGRESAR",
                            400, 600, 400, 80,
                            al_map_rgb(195, 175, 230));
                    }

                    // Mostrar version del videojuego
                    if (pantalla != 3)
                    {
                        al_draw_text(
                            fuente,
                            al_map_rgb(170, 165, 195),
                            600, 760,
                            ALLEGRO_ALIGN_CENTER,
                            "GALAXY ESCAPE / Version 0.3");
                    }

                    // PANEL DE MISIONES
                    if (pantalla == 3 &&
                        jugador.estaVivo())
                    {
                        panelMisiones.dibujar(
                            fuente,
                            misiones,
                            emergencias,
                            jugador.obtenerInventario(),
                            ANCHO,
                            ALTO);
                    }

                    // celular de navegacion **
                    if (pantalla == 3){
                        celular.dibujar(grafo);
                    }

                    // Actualizar pantalla
                    al_flip_display();
                }
                if (pantalla != pantallaAnterior) {
                    if (pantalla == 4) sonar(12);
                    else if (pantalla == 5) sonar(13);
                    else if (pantalla == 3) sonar(1);
                    else sonar(0);
                }
                int deseado = pantalla == 3 ? (limiteEscape > 0 ? 17 : 16) : (pantalla < 3 ? 15 : -1);
                if (deseado != fondoActual) {
                    if (fondo) { al_destroy_sample_instance(fondo); fondo = nullptr; }
                    fondoActual = deseado;
                    if (deseado >= 0 && efectos[deseado]) {
                        fondo = al_create_sample_instance(efectos[deseado]);
                        if (fondo) {
                            al_set_sample_instance_playmode(fondo, ALLEGRO_PLAYMODE_LOOP);
                            al_set_sample_instance_gain(fondo, 0.18f);
                            if (al_attach_sample_instance_to_mixer(fondo, al_get_default_mixer())) al_play_sample_instance(fondo);
                        }
                    }
                }
            }

            // Detener temporizador
            al_stop_timer(timer);
        }

        // Los destructores liberan las imagenes
        // y los sonidos del alien.
    }


    if (fondo) al_destroy_sample_instance(fondo);
    // LIBERAR RECURSOS DE AUDIO
    if (al_is_audio_installed())
    {
        al_stop_samples();
    }

    if (sonidoPaso)
    {
        al_destroy_sample(sonidoPaso);
    }
    for (auto efecto : efectos) if (efecto) al_destroy_sample(efecto);
    if (oxigenoBajo) al_destroy_sample(oxigenoBajo);
    if (oxigenoCritico) al_destroy_sample(oxigenoCritico);

    if (al_is_audio_installed())
    {
        al_uninstall_audio();
    }

    // LIBERAR RECURSOS DE ALLEGRO
    al_destroy_font(fuente);
    al_destroy_timer(timer);
    al_destroy_event_queue(cola);
    al_destroy_display(ventana);

    return resultado;
}