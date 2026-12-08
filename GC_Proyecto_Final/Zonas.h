#ifndef Zonas_h
#define Zonas_h

#include "raylib.h"
#include "sistemas.h"
#include <stddef.h>

// Representa un obstáculo sólido o elemento decorativo rectangular en el mapa
typedef struct Edificio {
    Rectangle rect;
    Color color;
    const char *nombre;
} Edificio;

// Define el comportamiento o función asignada a un NPC al terminar su diálogo
typedef enum RolNpc {
    NPC_NORMAL = 0,
    NPC_TIENDA,
    NPC_POSADA_CURAR,
    NPC_PRUEBA_ENCUENTRO,
    NPC_PRUEBA_COMBATE
} RolNpc;

// Contiene la posición, apariencia, diálogo y rol de un NPC en una zona
typedef struct NpcMundo {
    Rectangle rect;
    Color color;
    const char *nombre;
    const char *lineas[3];
    int numLineas;
    RolNpc rol;
} NpcMundo;

// Identificadores de zonas del mundo; cada valor corresponde a su índice en mapa[]
typedef enum IdZona {
    ZONA_NINGUNA = -1,
    ZONA_CIUDAD,
    ZONA_GREMIO,
    ZONA_CASA,
    ZONA_POSADA,
    ZONA_TIENDA,
    ZONA_ESTE,
    ZONA_NORTE,
    ZONA_OESTE,
    ZONA_SUR,
    TOTAL_ZONAS
} IdZona;

// Representa un área interactiva o transición entre zonas del grafo del mapa
typedef struct ZonaIn {
    Rectangle rect;
    Color color;
    const char *nombre;
    int zonaDestino;
    Vector2 spawnPos;
} ZonaIn;

// Representa un nodo del grafo del mapa con sus dimensiones, geometría, NPCs y encuentros
typedef struct NodoMapa {
    int id;
    const char *nombre;
    int ancho, alto;
    Color suelo;
    const Edificio *obstaculos;       int numObstaculos;
    const Edificio *decoracion;       int numDecoracion;
    const ZonaIn *zonasInteraccion;   int numZonasInteraccion;
    const NpcMundo *npcs;             int numNpcs;
    bool permiteEncuentros;
    TablaAparicion tablaEncuentros;
    const Rectangle *zonasSeguras;    int numZonasSeguras;
} NodoMapa;

// Dimensiones base de la zona principal de la ciudad en píxeles
#define CIUDAD_ANCHO       2400
#define CIUDAD_ALTO        1600

extern NodoMapa mapa[TOTAL_ZONAS];

// Inicializa todos los nodos del arreglo global mapa[]
void InicializarMapa(void);

// Dibuja el fondo, cuadrícula, decoración, obstáculos, NPCs y zonas interactivas de un nodo
void DibujarZonaMapa(const NodoMapa *nodo);

#endif