# 🚀 Estación Espacial en Crisis

Videojuego **desarrollado en C++** para la materia **Estructuras de Datos II** y **Programación II**, correspondiente al semestre agosto-diciembre 2026.
Universidad Autónoma de Aguascalientes.

---

## Descripción

El jugador controla a un tripulante que debe escapar de una estación espacial que presenta diferentes fallas en sus sistemas y amenzas en su interior. El objetivo es explorar las instalaciones, recolectar herramientas y materiales, completar las misiones de reparación y llegar a la zona de evacuación antes de perder los recursos necesarios mientras evita a los aliens.

## Objetivo del juego

El jugador deberá completar las siguientes tareas:

- Restablecer el sistema de oxígeno.
- Reparar el reactor de energía.
- Restablecer las comunicaciones.
- Recolectar y utilizar los objetos necesarios para completar las misiones.
- Evitar a los aliens y conservar la salud y el oxígeno.
- Llegar a la zona de evacuación una vez completadas las misiones.

Al completar los objetivos se habilita el acceso a evacuación y comienza una cuenta regresiva. Si el jugador llega a la salida dentro del tiempo establecido, gana la partida.

## Habitaciones

El escenario estará compuesto por ocho habitaciones conectadas mediante pasillos:

1. Sala de control
2. Laboratorio
3. Almacén
4. Enfermería
5. Comunicaciones
6. Oxígeno
7. Reactor
8. Evacuación

## Controles

| Tecla | Función |
|---|---|
| W, A, S, D | Mover al personaje |
| Flechas del teclado | Mover al personaje |
| E | Recoger objetos |
| 1-9 y 0 | Seleccionar una casilla del inventario |
| Q/R | Cambiar la selección del inventario |
| F | Utilizar un objeto consumible seleccionado |
| G | Entregar objetos para completar misiones |
| G cerca de evacuación | Escapar cuando las condiciones se hayan cumplido |
| M | Mostrar u ocultar el panel de misiones |
| Clic del mouse | Interactuar con botones y celular de navegación |
| ESC | Regresar o salir de la pantalla actual |

## Tecnologías utilizadas

| Tecnología | Descripción |
|---|---|
| C++ | Lenguaje de programación |
| Allegro 5 | Biblioteca gráfica |
| Visual Studio Code | Entorno de desarrollo |
| Git | Control de versiones |
| GitHub | Alojamiento del repositorio |

## Estructuras de datos y algoritmos

El proyecto usa la implementación de las siguientes estructuras de datos y algoritmos:

| Estructura | Aplicación |
|---|---|
| Grafo | Representa las habitaciones y las conexiones de la estación espacial. |
| Lista enlazada | Almacena los objetos que el jugador recoge en su inventario. |
| Tabla hash | Permite buscar objetos mediante su identificador. |
| Montículo máximo | Organiza las emergencias de acuerdo con su prioridad. |

También se implementaron dos algoritmos de recorrido sobre el grafo:

- BFS (búsqueda en anchura): permite encontrar una ruta con el menor número de conexiones entre habitaciones.
- DFS (búsqueda en profundidad): permite consultar las habitaciones alcanzables desde una ubicación.

Ambos algoritmos forman parte del sistema de navegación del celular, que permite consultar las habitaciones y las rutas disponibles.

## Programación orientada a objetos

El proyecto utiliza clases para representar los diferentes componentes del videojuego.

Entre las implementaciones principales se encuentran:

- **Herencia:** la clase Objeto funciona como clase base de Consumible y Herramienta.
- **Polimorfismo:** se utilizan métodos virtuales para definir comportamientos específicos de los objetos y enemigos.
- **Jerarquía de enemigos:** Alien hereda de la clase base Enemigo.
- **Sobrecarga:** se implementan constructores y operadores para realizar operaciones y comparaciones relacionadas con los elementos del juego.

## Integrantes

| Integrante | Responsabilidades |
|---|---|
| Alexandra | Mapa, colisiones, habitaciones, grafo, algoritmos BFS y DFS y sistema de navegación. |
| Gael | Menú principal, interfaz gráfica, personajes, misiones, emergencias, montículo máximo, aliens e integración de la lógica de evacuación y victoria. |
| Hosanna | Selección de personajes, jugador, animaciones, inventario, objetos, herencia, polimorfismo y barras de salud y oxígeno. |

## Compilación y ejecución

El proyecto utiliza **Allegro 5** y requiere tener configurado el compilador de C++ y las bibliotecas correspondientes. Además de tener:

- MSYS2 con el entorno UCRT64
- Compilador GCC/G++

Bibliotecas:
- Allegro Font
- Allegro Audio
- Allegro Audio Codec
- Allegro Image
- Allegro Primitives

También se necesita conservar la estructura de carpetas y los recursos gráficos y de audio del repositorio.

1. Clonar el repositorio:

```bash
git clone https://github.com/gaeelale/Estacion_Espacial.git
```

2. Entrar a la carpeta del proyecto:

```bash
cd Estacion_Espacial
```

3. Abrir la terminal de MSYS2 UCRT64 y ejecutar el siguiente comando desde la carpeta raíz:

```bash
g++ -std=c++17 -Wall -Wextra -g Main.cpp interfaz/*.cpp logica/*.cpp estructuras/*.cpp mapa/*.cpp -o Estacion_Espacial.exe -lallegro_font -lallegro_audio -lallegro_acodec -lallegro_image -lallegro_primitives -lallegro
```

### Ejecución

Después de compilar correctamente, ejecutar:

```bash
./Estacion_Espacial.exe
```

## 📂 Repositorio

[Ver repositorio en GitHub] https://github.com/gaeelale/Estacion_Espacial.git

---

<p align = "center">
    🚀 <strong>Estación Espacial en Crisis</strong><br>
    <em>Estructuras de Datos II · Agosto-Diciembre 2026</em>
</p>