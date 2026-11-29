#ifndef Zonas_h
#define Zonas_h

#include "raylib.h" 
#include <stddef.h>

// Estructura de zonas y entidades del mapa

typedef struct Edificio {
    Rectangle rect;
    Color color;
    const char *nombre;
} Edificio;

// Numero de cada zona = su posicion en el arreglo mapa[]
// Para agregar una zona se pone antes del TOTAL_ZONAS

typedef enum IdZona {
    ZONA_NINGUNA = -1,   // "sin destino": una zona de interaccion que todavia no lleva a ningun lado
    ZONA_CIUDAD,
    ZONA_GREMIO,
    ZONA_CASA,
    ZONA_POSADA,
    ZONA_TIENDA,
    ZONA_ESTE,
    ZONA_NORTE,
    ZONA_OESTE,
    ZONA_SUR,
    TOTAL_ZONAS          // siempre al final: como cuenta desde 0, su valor es la cantidad de zonas
} IdZona;

// Zona de interaccion: NO bloquea al jugador (no es una pared), solo sirve para saber si la esta tocando.
// Ademas es una ARISTA del grafo: sabe a que zona lleva y donde aparece el jugador alli.

typedef struct ZonaIn {
    Rectangle rect;
    Color color;
    const char *nombre;
    int zonaDestino;    // numero de la zona a la que lleva (ZONA_NINGUNA si no cambia de zona)
    Vector2 spawnPos;   // donde aparece el jugador en la zona destino (esquina superior izquierda del jugador)
} ZonaIn;

// Una zona completa del juego = un NODO del grafo

typedef struct NodoMapa {
    int id;                           // numero de la zona; coincide con su posicion en mapa[]
    const char *nombre;
    int ancho, alto;                  // tamaño de esta zona (cada zona tiene su propio mundo)
    Color suelo;
    const Edificio *obstaculos;       int numObstaculos;          // objetos SOLIDOS
    const Edificio *decoracion;       int numDecoracion;          // objetos sin colision
    const ZonaIn *zonasInteraccion;   int numZonasInteraccion;    // las aristas que salen de esta zona
} NodoMapa;

#define CIUDAD_ANCHO       2400     // tamaño de la ciudad (mas grande que la pantalla)
#define CIUDAD_ALTO        1600

extern NodoMapa mapa[TOTAL_ZONAS];
void InicializarMapa(void);
void DibujarZonaMapa(const NodoMapa *Nodo);

#endif