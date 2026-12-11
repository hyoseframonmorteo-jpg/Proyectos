#ifndef Zonas_h
#define Zonas_h

#include "raylib.h"
#include "TiposJuego.h"
#include <stddef.h>
#include <stdbool.h>

typedef struct Edificio {
    Rectangle rect;
    Color color;
    const char *nombre;
} Edificio;

typedef enum RolNpc {
    NPC_NORMAL = 0,
    NPC_TIENDA,
    NPC_POSADA_CURAR,
    NPC_GREMIO_EVENTO,
    NPC_PRUEBA_ENCUENTRO,
    NPC_PRUEBA_COMBATE,
    NPC_JEFE
} RolNpc;

typedef struct NpcMundo {
    Rectangle rect;
    const char *nombre;
    const char *lineas[3];
    int numLineas;
    RolNpc rol;
} NpcMundo;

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
    ZONA_INTERMEDIA_INVESTIGADOR,
    ZONA_INVESTIGADOR,
    ZONA_INTERMEDIA_JEFE,
    ZONA_JEFE,
    TOTAL_ZONAS
} IdZona;

typedef struct ZonaIn {
    Rectangle rect;
    Color color;
    const char *nombre;
    int zonaDestino;
    Vector2 spawnPos;
} ZonaIn;

typedef struct NodoMapa {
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

extern NodoMapa mapa[TOTAL_ZONAS];

bool DibujarSueloZonaTextura(const NodoMapa *nodo);
bool DibujarElementoEntorno(const Edificio *el, bool esDecoracion);
bool DibujarZonaInteraccionTextura(const ZonaIn *zi);

void InicializarMapa(void);
void DibujarZonaMapa(const NodoMapa *nodo, bool verHitbox);

#endif