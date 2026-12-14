# 🚀 GALAXY ESCAPE

Proyecto final integrador de Estructuras de Datos II y Programación II.

Universidad Autónoma de Aguascalientes  
Ingeniería en Sistemas Computacionales  
Semestre agosto-diciembre 2026

## Descripción

Galaxy Escape es un videojuego 2D desarrollado en C++ con Allegro 5. El jugador debe explorar una estación espacial, recolectar objetos, completar misiones, administrar sus recursos y llegar a la zona de evacuación.

## Características

- Menú principal y selección de personajes.
- Ocho habitaciones interconectadas.
- Misiones aleatorias.
- Inventario y objetos utilizables.
- Sistema de salud y oxígeno.
- Enemigos y emergencias.
- Celular de navegación.
- Efectos de sonido y música.
- Condiciones de victoria y derrota.

## Estructuras de datos

| Estructura | Aplicación |
|---|---|
| Grafo | Conexiones entre habitaciones |
| Lista enlazada | Inventario |
| Tabla hash | Búsqueda de objetos |
| Montículo máximo | Prioridad de emergencias |

## Algoritmos

- BFS: búsqueda de rutas con el menor número de conexiones.
- DFS: identificación de habitaciones alcanzables.

## Programación II

- Clases y encapsulamiento.
- Herencia.
- Polimorfismo.
- Métodos y destructores virtuales.
- Sobrecarga de constructores.
- Sobrecarga de operadores.

## Controles

| Control | Acción |
|---|---|
| WASD | Movimiento |
| E | Recoger objeto |
| G | Entregar objeto |
| F | Utilizar objeto |
| Q / R | Cambiar objeto seleccionado |
| M | Panel de misiones |
| Clic en el celular | Abrir navegación |

## Requisitos

- Windows.
- MSYS2 UCRT64.
- Compilador g++.
- Allegro 5.

## Compilación

Desde la carpeta principal del proyecto, ejecutar en PowerShell:

```powershell
$archivos = Get-ChildItem -Path Main.cpp, interfaz, logica, estructuras, mapa -Recurse -Filter *.cpp | Select-Object -ExpandProperty FullName

g++ $archivos -o Estacion_Espacial.exe -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lallegro -lallegro_main -lallegro_primitives -lallegro_image -lallegro_font -lallegro_ttf -lallegro_audio -lallegro_acodec
```

## Ejecución

```powershell
.\Estacion_Espacial.exe
```

## Integrantes

- Gael Eduardo Hernández Alencastro.
- Nathali Alexandra Casarrubias Guerrero.
- Hosanna Limón Magdaleno.

## Repositorio

https://github.com/gaeelale/Estacion_Espacial

---

GALAXY ESCAPE — Proyecto Integrador 2026
