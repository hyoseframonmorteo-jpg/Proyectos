#include "MundoEventos.h"
#include "Sistemas.h"
#include <stdio.h>

/* Indica si la zona pertenece a las cuatro rutas exteriores de exploracion. */
bool EsZonaExterior(int zona)
{
    return (zona == ZONA_NORTE || zona == ZONA_SUR || zona == ZONA_ESTE || zona == ZONA_OESTE);
}

/* Verifica si el jugador pisa un camino seguro libre de encuentros. */
bool EnZonaSegura(const NodoMapa *nodo, Rectangle cajaPies)
{
    if (nodo == NULL || nodo->zonasSeguras == NULL || nodo->numZonasSeguras <= 0)
    {
        return false;
    }

    for (int i = 0; i < nodo->numZonasSeguras; i++)
    {
        if (CheckCollisionRecs(cajaPies, nodo->zonasSeguras[i]))
        {
            return true;
        }
    }

    return false;
}

/* Muestra un mensaje temporal en la parte superior de la pantalla. */
void AvisoMundo(EstadoMundoEventos *ev, const char *texto)
{
    if (ev == NULL || texto == NULL)
    {
        return;
    }
    snprintf(ev->aviso, sizeof(ev->aviso), "%s", texto);
    ev->avisoTiempo = 3.0f;
}

/* Descuenta el temporizador del aviso en pantalla. */
void ActualizarAvisoMundo(EstadoMundoEventos *ev, float dt)
{
    if (ev != NULL && ev->avisoTiempo > 0.0f)
    {
        ev->avisoTiempo -= dt;
        if (ev->avisoTiempo < 0.0f)
        {
            ev->avisoTiempo = 0.0f;
        }
    }
}

/* Busca si hay un NPC dentro del radio de interaccion del jugador. */
const NpcMundo *BuscarNpcCercano(const NodoMapa *nodo, Rectangle cajaJugador)
{
    if (nodo == NULL || nodo->npcs == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < nodo->numNpcs; i++)
    {
        Rectangle alcance = {
            nodo->npcs[i].rect.x - 115.0f,
            nodo->npcs[i].rect.y - 115.0f,
            nodo->npcs[i].rect.width + 230.0f,
            nodo->npcs[i].rect.height + 230.0f
        };
        if (CheckCollisionRecs(cajaJugador, alcance))
        {
            return &nodo->npcs[i];
        }
    }

    return NULL;
}

/* Determina el avance del tramite de permiso en el gremio (0, 1 o 2). */
int ObtenerEstadoGremio(const EstadoMundoEventos *ev)
{
    if (ev->banderas[BANDERA_PERMISO_GREMIO] != 0)
    {
        return 2;
    }
    if (ev->banderas[BANDERA_PRIMER_PERGAMINO] != 0 || ev->inventario.pergaminos > 0)
    {
        return 1;
    }
    return 0;
}

/* Devuelve la linea de dialogo actual del NPC considerando el estado del gremio. */
const char *ObtenerLineaDialogoNpc(const EstadoMundoEventos *ev, int idx)
{
    if (ev == NULL || ev->npcActual == NULL)
    {
        return "";
    }
    if (idx < 0)
    {
        idx = 0;
    }

    if (ev->npcActual->rol == NPC_GREMIO_EVENTO)
    {
        int estado = ObtenerEstadoGremio(ev);
        const char *lineasGremio[3][3] = {
            {
                "Saludos, aspirante. El gremio tramita el permiso de aventurero.",
                "Antes de registrarte, ve a la tienda y compra un pergamino de captura.",
                "Cuando lo tengas en tu poder, regresa aqui para recibir tu permiso."
            },
            {
                "Veo que ya conseguiste tu pergamino de captura en la tienda.",
                "Excelente, ahora completare tu registro y te entregare el permiso.",
                ""
            },
            {
                "Ya estas registrado como aventurero y tu permiso esta activo.",
                "Puedes cruzar las murallas hacia las zonas exteriores cuando gustes.",
                ""
            }
        };
        int maxLineas = (estado == 0) ? 3 : 2;
        return lineasGremio[estado][(idx < maxLineas) ? idx : maxLineas - 1];
    }

    if (idx >= ev->npcActual->numLineas)
    {
        return "";
    }
    return ev->npcActual->lineas[idx];
}

/* Devuelve cuantas lineas de dialogo tiene disponibles el NPC actual. */
int ObtenerTotalLineasNpc(const EstadoMundoEventos *ev)
{
    if (ev == NULL || ev->npcActual == NULL)
    {
        return 0;
    }

    if (ev->npcActual->rol == NPC_GREMIO_EVENTO)
    {
        return (ObtenerEstadoGremio(ev) == 0) ? 3 : 2;
    }

    return ev->npcActual->numLineas;
}

/* Avanza el registro del gremio y entrega el permiso si ya se compro un pergamino. */
void ProcesarEncargadoGremio(EstadoMundoEventos *ev)
{
    int estado = ObtenerEstadoGremio(ev);

    if (estado == 2)
    {
        AvisoMundo(ev, "Ya estas registrado y cuentas con tu Permiso de Aventurero.");
        return;
    }

    if (estado == 0)
    {
        AvisoMundo(ev, "Paso 1/3: Ve a la Tienda y compra tu primer Pergamino de Captura.");
        return;
    }

    ev->banderas[BANDERA_PRIMER_PERGAMINO] = 1;
    ev->banderas[BANDERA_PERMISO_GREMIO] = 1;
    AvisoMundo(ev, "Ya estas registrado! Recibiste el Permiso de Aventurero para salir de la ciudad.");
}

/* Restaura la salud completa del equipo y muestra un aviso en pantalla. */
void CurarEquipoCompletoMundo(EstadoMundoEventos *ev, const char *avisoTexto)
{
    if (ev == NULL)
    {
        return;
    }
    ColeccionCurarTodo(&ev->coleccion);
    AvisoMundo(ev, avisoTexto);
}

/* Aplica una pocion basica del inventario a una criatura especifica. */
void UsarPocionEnEquipo(EstadoMundoEventos *ev, int idxObjetivo)
{
    if (ev == NULL)
    {
        return;
    }

    if (ev->inventario.pociones <= 0)
    {
        AvisoMundo(ev, "No tienes Pociones Basicas.");
        return;
    }

    if (idxObjetivo < 0 || idxObjetivo >= ev->coleccion.total)
    {
        AvisoMundo(ev, "Selecciona un slot o criatura valida para curar.");
        return;
    }

    if (!CriaturaCurar(&ev->coleccion.lista[idxObjetivo], CURACION_POCION))
    {
        AvisoMundo(ev, "Esa criatura ya tiene su HP al maximo.");
        return;
    }

    ev->inventario.pociones--;
    AvisoMundo(
        ev,
        TextFormat("Usaste una Pocion Basica (+%d HP) en %s.", CURACION_POCION, ESPECIES[ev->coleccion.lista[idxObjetivo].especie].nombre)
    );
}

/* Dibuja la ventana de dialogo con el nombre del NPC y la linea actual. */
void DibujarCuadroDialogo(const EstadoMundoEventos *ev, int screenWidth, int screenHeight)
{
    if (ev == NULL || ev->npcActual == NULL)
    {
        return;
    }

    const NpcMundo *npc = ev->npcActual;
    int total = ObtenerTotalLineasNpc(ev);
    int idx = ev->lineaDialogo;
    if (idx < 0 || total <= 0 || idx >= total)
    {
        idx = 0;
    }

    const char *linea = ObtenerLineaDialogoNpc(ev, idx);
    int cajaX = 60;
    int cajaAncho = screenWidth - 120;
    int cajaAlto = 165;
    int cajaY = screenHeight - cajaAlto - 30;

    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)cajaX, (float)cajaY, (float)cajaAncho, (float)cajaAlto }, 20.0f, WHITE);

    if (npc->nombre != NULL)
    {
        int anchoNombre = MeasureText(npc->nombre, 22) + 46;
        DibujarCintaUI(0, (Rectangle){ (float)(cajaX + 16), (float)(cajaY - 22), (float)anchoNombre, 38.0f }, WHITE);
        DrawText(npc->nombre, cajaX + 38, cajaY - 13, 22, WHITE);
    }

    DrawText(linea, cajaX + 28, cajaY + 34, 22, WHITE);
    DrawText(
        TextFormat("[Linea %d/%d]  C / ENTER: Continuar   ESC: Salir", idx + 1, total),
        cajaX + 28,
        cajaY + cajaAlto - 34,
        18,
        LIGHTGRAY
    );
}

/* Dibuja el cuadro modal para confirmar la curacion en casa o posada. */
void DibujarConfirmacionCuracion(const EstadoMundoEventos *ev, int screenWidth, int screenHeight)
{
    if (ev == NULL)
    {
        return;
    }

    int wx = 260;
    int wy = screenHeight / 2 - 90;
    int ww = screenWidth - 520;
    int wh = 170;

    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ (float)wx, (float)wy, (float)ww, (float)wh }, 22.0f, WHITE);
    DrawText(ev->textoCuracion, wx + 36, wy + 34, 24, WHITE);
    DrawText("C / ENTER: Si, curar equipo   |   ESC: No, cancelar", wx + 36, wy + 108, 22, GOLD);
}