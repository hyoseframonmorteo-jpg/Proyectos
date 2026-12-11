#ifndef MUNDO_EVENTOS_H
#define MUNDO_EVENTOS_H

#include "raylib.h"
#include "TiposJuego.h"
#include "Zonas.h"
#include <stdbool.h>

typedef struct EstadoMundoEventos {
    int banderas[MAX_BANDERAS];
    Inventario inventario;
    Coleccion coleccion;
    const NpcMundo *npcActual;
    int lineaDialogo;
    char textoCuracion[128];
    bool avisoBienvenidaMostrado;
    char aviso[128];
    float avisoTiempo;
} EstadoMundoEventos;

bool EsZonaExterior(int zona);
bool EnZonaSegura(const NodoMapa *nodo, Rectangle cajaPies);

void AvisoMundo(EstadoMundoEventos *ev, const char *texto);
void ActualizarAvisoMundo(EstadoMundoEventos *ev, float dt);

const NpcMundo *BuscarNpcCercano(const NodoMapa *nodo, Rectangle cajaPies);
const char *ObtenerLineaDialogoNpc(const EstadoMundoEventos *ev, int idx);
int ObtenerTotalLineasNpc(const EstadoMundoEventos *ev);
void ProcesarEncargadoGremio(EstadoMundoEventos *ev);

void CurarEquipoCompletoMundo(EstadoMundoEventos *ev, const char *avisoTexto);
void UsarPocionEnEquipo(EstadoMundoEventos *ev, int idxObjetivo);

void DibujarCuadroDialogo(const EstadoMundoEventos *ev, int screenWidth, int screenHeight);
void DibujarConfirmacionCuracion(const EstadoMundoEventos *ev, int screenWidth, int screenHeight);

#endif