#include "raylib.h"
#include "Zonas.h"
#include "MovimientoCamara.h"
#include "sistemas.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Ruta del archivo binario de guardado local
#define ARCHIVO_GUARDADO "scrollbound_save.dat"

// Cantidad de opciones disponibles en el menú de combate por turnos
#define NUM_ACCIONES_COMBATE 4

// Curación otorgada por una Pocion Basica
#define CURACION_POCION 20

// Margen extra en píxeles para hablar con NPCs incluso desde el otro lado de un mostrador
#define RANGO_INTERACCION_NPC 95.0f

// Estados principales del bucle de juego
typedef enum Estado {
    ESTADO_EXPLORANDO,
    ESTADO_DIALOGO,
    ESTADO_CONFIRMAR_CURACION,
    ESTADO_ENCUENTRO,
    ESTADO_COMBATE,
    ESTADO_TIENDA,
    ESTADO_MENU
} Estado;

// Pestañas disponibles dentro del menú del jugador
typedef enum PestanaMenu {
    PESTANA_EQUIPO = 0,
    PESTANA_COLECCION,
    PESTANA_INVENTARIO,
    TOTAL_PESTANAS
} PestanaMenu;

// Datos de la criatura salvaje y mensaje mostrado durante un encuentro
typedef struct DatosEncuentro {
    Criatura salvaje;
    char mensaje[112];
} DatosEncuentro;

// Estado del combate por turnos entre la criatura activa del equipo y la salvaje
typedef struct DatosCombate {
    Criatura salvaje;
    int idxCriaturaJugador;
    int cursorAccion;
    bool combateTerminado;
    char mensaje[128];
} DatosCombate;

// Estado global de la sesión, entidades, menús, combate, tienda, persistencia y avisos
typedef struct Juego {
    Estado estado;
    int zonaActual;
    Rectangle jugador;
    Camera2D camara;
    char actionSet;
    bool releaseAction;
    bool verHitbox;
    int banderas[MAX_BANDERAS];
    Inventario inventario;
    Coleccion coleccion;
    Encuentros encuentros;
    Rng rng;
    const NpcMundo *npcActual;
    int lineaDialogo;
    char textoCuracion[128];
    DatosEncuentro encuentro;
    DatosCombate combate;
    int cursorTienda;
    PestanaMenu pestanaMenu;
    int cursorMenu;
    char aviso[128];
    float avisoTiempo;
} Juego;

// Coordenada inicial del jugador dentro de la ciudad
static const Vector2 INICIO_JUGADOR = { 1180.0f, 1000.0f };

// Etiquetas de las acciones de combate por turnos
static const char *ACCIONES_COMBATE[NUM_ACCIONES_COMBATE] = {
    "Atacar",
    "Usar Pocion (+20 HP)",
    "Lanzar Pergamino",
    "Huir"
};

// Indica si una zona corresponde a una salida exterior de la ciudad
static bool EsZonaExterior(int zona)
{
    return (zona == ZONA_NORTE || zona == ZONA_SUR || zona == ZONA_ESTE || zona == ZONA_OESTE);
}

// Indica si el rectángulo de pies del jugador está sobre algún camino o área segura
static bool EnZonaSegura(const NodoMapa *nodo, Rectangle cajaPies)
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

// Establece un mensaje temporal en pantalla durante tres segundos
static void Aviso(Juego *j, const char *texto)
{
    snprintf(j->aviso, sizeof(j->aviso), "%s", texto);
    j->avisoTiempo = 3.0f;
}

// Cambia el estado del juego y reinicia datos asociados al estado destino
static void CambiarEstado(Juego *j, Estado nuevo)
{
    if (nuevo == ESTADO_DIALOGO)
    {
        j->lineaDialogo = 0;
    }
    else if (nuevo == ESTADO_TIENDA)
    {
        j->cursorTienda = 0;
    }
    else if (nuevo == ESTADO_MENU)
    {
        j->cursorMenu = 0;
    }
    j->estado = nuevo;
}

// Aplica la transición de zona y reposiciona al jugador y a la cámara
static void CambiarZona(Juego *j, const NodoMapa **nodo, int zonaDestino, Vector2 spawnPos)
{
    j->zonaActual = zonaDestino;
    *nodo = &mapa[j->zonaActual];
    ReposicionarJugadorYCamara(&j->jugador, &j->camara, *nodo, spawnPos);
}

// Abre la confirmación para curar al equipo desde la posada o desde la cama de la casa
static void AbrirConfirmacionCuracion(Juego *j, const char *mensaje)
{
    snprintf(j->textoCuracion, sizeof(j->textoCuracion), "%s", mensaje);
    CambiarEstado(j, ESTADO_CONFIRMAR_CURACION);
}

// Cura al equipo completo y muestra un aviso confirmando la recuperación
static void CurarEquipoCompleto(Juego *j, const char *avisoTexto)
{
    ColeccionCurarTodo(&j->coleccion);
    Aviso(j, avisoTexto);
    CambiarEstado(j, ESTADO_EXPLORANDO);
}

// Reinicia una partida nueva con inventario base, criatura inicial y RNG
static void NuevaPartida(Juego *j, int screenWidth, int screenHeight)
{
    memset(j, 0, sizeof(*j));
    InicializarControles(&j->actionSet);

    j->zonaActual = ZONA_CIUDAD;
    j->jugador = (Rectangle){ INICIO_JUGADOR.x, INICIO_JUGADOR.y, 40.0f, 40.0f };
    j->camara.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    j->camara.target = (Vector2){
        j->jugador.x + j->jugador.width / 2.0f,
        j->jugador.y + j->jugador.height / 2.0f
    };
    j->camara.zoom = 1.0f;
    LimitarCamara(&j->camara, &mapa[j->zonaActual]);

    InventarioIniciar(&j->inventario, 60, 0, 1);
    ColeccionIniciar(&j->coleccion);
    ColeccionAgregar(&j->coleccion, CrearCriatura(ESPECIE_SLIME, 0));

    EncuentrosIniciar(&j->encuentros, 40.0f, 0.08f, 200.0f);
    RngIniciar(&j->rng, (uint32_t)time(NULL));
    j->pestanaMenu = PESTANA_EQUIPO;
    j->estado = ESTADO_EXPLORANDO;
}

// Serializa el estado actual de j en un archivo binario en disco
static bool GuardarEstadoJuego(Juego *j)
{
    ArchivoGuardado datos;
    memset(&datos, 0, sizeof(datos));

    datos.zonaActual = j->zonaActual;
    datos.jugadorX = j->jugador.x;
    datos.jugadorY = j->jugador.y;
    memcpy(datos.banderas, j->banderas, sizeof(j->banderas));
    datos.inventario = j->inventario;
    datos.coleccion = j->coleccion;
    datos.rngEstado = j->rng.estado;

    return GuardarPartida(ARCHIVO_GUARDADO, &datos);
}

// Restaura la sesión de j desde el archivo binario si existe y es válido
static bool CargarEstadoJuego(Juego *j, int screenWidth, int screenHeight)
{
    ArchivoGuardado datos;
    if (!CargarPartida(ARCHIVO_GUARDADO, &datos, TOTAL_ZONAS))
    {
        return false;
    }

    j->zonaActual = datos.zonaActual;
    j->inventario = datos.inventario;
    j->coleccion = datos.coleccion;
    memcpy(j->banderas, datos.banderas, sizeof(j->banderas));
    RngIniciar(&j->rng, datos.rngEstado);

    j->camara.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    j->camara.zoom = 1.0f;
    ReposicionarJugadorYCamara(
        &j->jugador,
        &j->camara,
        &mapa[j->zonaActual],
        (Vector2){ datos.jugadorX, datos.jugadorY }
    );
    j->estado = ESTADO_EXPLORANDO;
    return true;
}

// Usa una Pocion Basica sobre la criatura activa o seleccionada del menú
static void UsarPocionEnMenu(Juego *j)
{
    if (j->inventario.pociones <= 0)
    {
        Aviso(j, "No tienes Pociones Basicas.");
        return;
    }

    int idxObjetivo = -1;
    if (j->pestanaMenu == PESTANA_COLECCION && j->cursorMenu >= 0 && j->cursorMenu < j->coleccion.total)
    {
        idxObjetivo = j->cursorMenu;
    }
    else
    {
        for (int i = 0; i < MAX_EQUIPO; i++)
        {
            int idx = j->coleccion.equipo[i];
            if (idx >= 0 && idx < j->coleccion.total)
            {
                idxObjetivo = idx;
                break;
            }
        }
    }

    if (idxObjetivo < 0)
    {
        Aviso(j, "No hay una criatura disponible para curar.");
        return;
    }

    if (!CriaturaCurar(&j->coleccion.lista[idxObjetivo], CURACION_POCION))
    {
        Aviso(j, "Esa criatura ya tiene su HP al maximo.");
        return;
    }

    j->inventario.pociones--;
    Aviso(
        j,
        TextFormat("Usaste una Pocion Basica (+%d HP) en %s.", CURACION_POCION, ESPECIES[j->coleccion.lista[idxObjetivo].especie].nombre)
    );
}

// Compra el artículo en el índice idx si hay monedas y actualiza banderas
static void ComprarArticuloTienda(Juego *j, int idx)
{
    if (idx < 0 || idx >= NUM_TIENDA_ITEMS)
    {
        return;
    }

    const ItemTienda *item = &TIENDA_ITEMS[idx];
    if (j->inventario.monedas < item->precio)
    {
        Aviso(j, "No tienes suficientes monedas.");
        return;
    }

    j->inventario.monedas -= item->precio;
    if (item->esPergamino)
    {
        j->inventario.pergaminos += item->cantidad;
        j->banderas[BANDERA_PRIMER_PERGAMINO] = 1;
        Aviso(j, "Compraste un Pergamino. Ya puedes salir de la ciudad.");
    }
    else
    {
        j->inventario.pociones += item->cantidad;
        Aviso(j, "Compraste una Pocion Basica.");
    }
}

// Inicia un encuentro salvaje con una especie y variante válidas
static void IniciarEncuentro(Juego *j, const NodoMapa *nodo, int especie, int variante)
{
    if (nodo == NULL || especie < 0 || especie >= TOTAL_ESPECIES)
    {
        return;
    }

    DatosEncuentro *e = &j->encuentro;
    e->salvaje = CrearCriatura(especie, variante);
    snprintf(
        e->mensaje,
        sizeof(e->mensaje),
        "Aparece un %s salvaje en %s!",
        ESPECIES[especie].nombre,
        nodo->nombre
    );
    CambiarEstado(j, ESTADO_ENCUENTRO);
}

// Busca el primer índice del equipo activo con HP mayor que cero
static int BuscarCriaturaActivaConHp(const Coleccion *col)
{
    if (col == NULL)
    {
        return -1;
    }

    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        int idx = col->equipo[i];
        if (idx >= 0 && idx < col->total && col->lista[idx].hp > 0)
        {
            return idx;
        }
    }

    return -1;
}

// Inicia directamente el combate por turnos contra una criatura rival dada
static void IniciarCombateDirecto(Juego *j, Criatura rival)
{
    int idxActiva = BuscarCriaturaActivaConHp(&j->coleccion);
    if (idxActiva < 0)
    {
        Aviso(j, "Tu equipo no tiene HP! Descansa en la Posada o en la cama de tu Casa.");
        CambiarEstado(j, ESTADO_EXPLORANDO);
        return;
    }

    memset(&j->combate, 0, sizeof(j->combate));
    j->combate.salvaje = rival;
    j->combate.idxCriaturaJugador = idxActiva;
    j->combate.cursorAccion = 0;
    j->combate.combateTerminado = false;

    const Criatura *aliada = &j->coleccion.lista[idxActiva];
    const char *quienInicia = (aliada->velocidad >= j->combate.salvaje.velocidad)
        ? ESPECIES[aliada->especie].nombre
        : ESPECIES[j->combate.salvaje.especie].nombre;

    snprintf(
        j->combate.mensaje,
        sizeof(j->combate.mensaje),
        "Combate iniciado! %s toma la iniciativa.",
        quienInicia
    );
    CambiarEstado(j, ESTADO_COMBATE);
}

// Inicia el combate por turnos contra la criatura del encuentro actual
static void IniciarCombateDesdeEncuentro(Juego *j)
{
    int idxActiva = BuscarCriaturaActivaConHp(&j->coleccion);
    if (idxActiva < 0)
    {
        snprintf(j->encuentro.mensaje, sizeof(j->encuentro.mensaje), "Tu equipo no tiene HP! Visita la Posada o Casa.");
        return;
    }

    IniciarCombateDirecto(j, j->encuentro.salvaje);
}

// Ejecuta el ataque de la criatura salvaje sobre la criatura activa del jugador
static void EjecutarTurnoEnemigo(Juego *j)
{
    DatosCombate *cb = &j->combate;
    if (cb->idxCriaturaJugador < 0 || cb->idxCriaturaJugador >= j->coleccion.total)
    {
        return;
    }

    Criatura *aliada = &j->coleccion.lista[cb->idxCriaturaJugador];
    int danioRival = CalcularDanioCombate(&cb->salvaje, aliada, &j->rng);
    aliada->hp -= danioRival;
    if (aliada->hp < 0)
    {
        aliada->hp = 0;
    }

    if (aliada->hp <= 0)
    {
        int siguiente = BuscarCriaturaActivaConHp(&j->coleccion);
        if (siguiente >= 0)
        {
            cb->idxCriaturaJugador = siguiente;
            snprintf(
                cb->mensaje,
                sizeof(cb->mensaje),
                "%s te hizo %d de danio! Entra %s.",
                ESPECIES[cb->salvaje.especie].nombre,
                danioRival,
                ESPECIES[j->coleccion.lista[siguiente].especie].nombre
            );
        }
        else
        {
            cb->combateTerminado = true;
            snprintf(
                cb->mensaje,
                sizeof(cb->mensaje),
                "Tu equipo cayo debilitado! Pulsa ENTER para volver a la ciudad."
            );
        }
    }
    else
    {
        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "%s salvaje ataco e hizo %d de danio.",
            ESPECIES[cb->salvaje.especie].nombre,
            danioRival
        );
    }
}

// Resuelve la acción elegida por el jugador en un turno de combate
static void EjecutarTurnoCombate(Juego *j, int accion)
{
    DatosCombate *cb = &j->combate;
    if (cb->combateTerminado)
    {
        if (BuscarCriaturaActivaConHp(&j->coleccion) < 0)
        {
            j->zonaActual = ZONA_CIUDAD;
            ReposicionarJugadorYCamara(&j->jugador, &j->camara, &mapa[j->zonaActual], INICIO_JUGADOR);
            Aviso(j, "Regresaste a la ciudad. Descansa en la Posada o en la cama de tu Casa.");
        }
        CambiarEstado(j, ESTADO_EXPLORANDO);
        return;
    }

    Criatura *aliada = &j->coleccion.lista[cb->idxCriaturaJugador];

    if (accion == 0)
    {
        int danio = CalcularDanioCombate(aliada, &cb->salvaje, &j->rng);
        cb->salvaje.hp -= danio;
        if (cb->salvaje.hp < 0)
        {
            cb->salvaje.hp = 0;
        }

        if (cb->salvaje.hp <= 0)
        {
            int recompensa = 15 + (int)ESPECIES[cb->salvaje.especie].rango * 5;
            j->inventario.monedas += recompensa;
            cb->combateTerminado = true;
            snprintf(
                cb->mensaje,
                sizeof(cb->mensaje),
                "Venciste a %s! Ganaste %d monedas. ENTER para continuar.",
                ESPECIES[cb->salvaje.especie].nombre,
                recompensa
            );
            return;
        }

        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "%s ataco e hizo %d de danio.",
            ESPECIES[aliada->especie].nombre,
            danio
        );
        EjecutarTurnoEnemigo(j);
    }
    else if (accion == 1)
    {
        if (j->inventario.pociones <= 0)
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "No tienes Pociones Basicas!");
            return;
        }
        if (!CriaturaCurar(aliada, CURACION_POCION))
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "%s ya tiene su HP al maximo.", ESPECIES[aliada->especie].nombre);
            return;
        }

        j->inventario.pociones--;
        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "Usaste una Pocion Basica (+%d HP) en %s.",
            CURACION_POCION,
            ESPECIES[aliada->especie].nombre
        );
        if (!cb->combateTerminado)
        {
            EjecutarTurnoEnemigo(j);
        }
    }
    else if (accion == 2)
    {
        if (j->inventario.pergaminos <= 0)
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "No tienes pergaminos en tu inventario!");
            return;
        }

        j->inventario.pergaminos--;
        if (IntentarCaptura(&cb->salvaje, 1, &j->rng))
        {
            if (ColeccionAgregar(&j->coleccion, cb->salvaje))
            {
                cb->combateTerminado = true;
                snprintf(
                    cb->mensaje,
                    sizeof(cb->mensaje),
                    "Capturaste a %s! Pulsa ENTER para volver.",
                    ESPECIES[cb->salvaje.especie].nombre
                );
            }
            else
            {
                snprintf(cb->mensaje, sizeof(cb->mensaje), "Coleccion llena. No se pudo guardar.");
            }
            return;
        }

        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "%s escapo del pergamino!",
            ESPECIES[cb->salvaje.especie].nombre
        );
        EjecutarTurnoEnemigo(j);
    }
    else if (accion == 3)
    {
        CambiarEstado(j, ESTADO_EXPLORANDO);
        Aviso(j, "Huiste del combate.");
    }
}

// Intenta capturar a la criatura salvaje consumiendo un pergamino del inventario
static void IntentarCapturarSalvaje(Juego *j)
{
    DatosEncuentro *e = &j->encuentro;
    if (j->inventario.pergaminos <= 0)
    {
        snprintf(e->mensaje, sizeof(e->mensaje), "No tienes pergaminos en tu inventario.");
        return;
    }

    j->inventario.pergaminos--;
    if (IntentarCaptura(&e->salvaje, 1, &j->rng))
    {
        if (ColeccionAgregar(&j->coleccion, e->salvaje))
        {
            snprintf(
                e->mensaje,
                sizeof(e->mensaje),
                "Capturaste a %s! Presiona ENTER o ESPACIO para volver.",
                ESPECIES[e->salvaje.especie].nombre
            );
        }
        else
        {
            snprintf(e->mensaje, sizeof(e->mensaje), "Coleccion llena. No se pudo guardar.");
        }
    }
    else
    {
        snprintf(
            e->mensaje,
            sizeof(e->mensaje),
            "El %s escapo del pergamino!",
            ESPECIES[e->salvaje.especie].nombre
        );
    }
}

// Devuelve el color representativo de cada especie para el marcador de encuentro
static Color ColorEspecie(int especie)
{
    if (especie == ESPECIE_SLIME)
    {
        return LIME;
    }
    if (especie == ESPECIE_GOBLIN)
    {
        return DARKGREEN;
    }
    return PINK;
}

// Renderiza la vista de encuentro con estadísticas, probabilidad y opciones de captura o combate
static void DibujarEncuentro(const Juego *j, int screenWidth, int screenHeight)
{
    const DatosEncuentro *e = &j->encuentro;
    const Criatura *c = &e->salvaje;

    int cx = screenWidth / 2 - 220;
    int rx = screenWidth / 2 - 100;

    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 40, 30, 22, 255 });
    DrawRectangle(rx, 90, 200, 200, ColorEspecie(c->especie));

    if (c->variante > 0)
    {
        Color marco = RED;
        if (c->variante == 1)
        {
            marco = SKYBLUE;
        }
        else if (c->variante == 2)
        {
            marco = YELLOW;
        }
        DrawRectangleLinesEx((Rectangle){ (float)rx, 90.0f, 200.0f, 200.0f }, 8, marco);
    }

    char rangoLetra = "EDCBAS"[ESPECIES[c->especie].rango];
    DrawText(
        TextFormat("%s %s  (rango %c)", NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, rangoLetra),
        cx,
        305,
        28,
        WHITE
    );

    float fraccion = (float)c->hp / (float)c->hpMax;
    Color colorBarra = RED;
    if (fraccion > 0.5f)
    {
        colorBarra = GREEN;
    }
    else if (fraccion > 0.25f)
    {
        colorBarra = ORANGE;
    }

    DrawRectangle(cx, 345, 440, 20, DARKGRAY);
    DrawRectangle(cx, 345, (int)(440 * fraccion), 20, colorBarra);
    DrawText(TextFormat("HP %d / %d  |  ATK %d  DEF %d  VEL %d", c->hp, c->hpMax, c->ataque, c->defensa, c->velocidad), cx, 372, 20, LIGHTGRAY);

    int probPct = (int)(ProbabilidadCaptura(c, j->inventario.pergaminos) * 100.0f);
    DrawText(
        TextFormat("Pergaminos: %d  |  Prob. captura: %d%%", j->inventario.pergaminos, probPct),
        cx,
        405,
        22,
        SKYBLUE
    );
    DrawText(e->mensaje, cx, 440, 22, GOLD);
    DrawText("ENTER: Combate por turnos  |  C / F: Lanzar pergamino  |  ESC / ESPACIO: Huir", cx, 490, 20, WHITE);
}

// Renderiza la pantalla del combate por turnos con barras de HP y acciones
static void DibujarCombate(const Juego *j, int screenWidth, int screenHeight)
{
    const DatosCombate *cb = &j->combate;
    const Criatura *rival = &cb->salvaje;
    const Criatura *aliada = (cb->idxCriaturaJugador >= 0 && cb->idxCriaturaJugador < j->coleccion.total)
        ? &j->coleccion.lista[cb->idxCriaturaJugador]
        : NULL;

    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 24, 28, 36, 255 });

    // Panel superior derecho: criatura rival
    DrawRectangle(screenWidth - 540, 80, 440, 180, (Color){ 42, 34, 34, 255 });
    DrawRectangleLines(screenWidth - 540, 80, 440, 180, RED);
    DrawText(
        TextFormat("Rival: %s %s", NOMBRE_VARIANTE[rival->variante], ESPECIES[rival->especie].nombre),
        screenWidth - 515,
        100,
        24,
        WHITE
    );
    float fracRival = (rival->hpMax > 0) ? ((float)rival->hp / (float)rival->hpMax) : 0.0f;
    DrawRectangle(screenWidth - 515, 138, 390, 20, DARKGRAY);
    DrawRectangle(screenWidth - 515, 138, (int)(390 * fracRival), 20, RED);
    DrawText(
        TextFormat("HP %d/%d  ATK %d  DEF %d  VEL %d", rival->hp, rival->hpMax, rival->ataque, rival->defensa, rival->velocidad),
        screenWidth - 515,
        168,
        20,
        LIGHTGRAY
    );

    // Panel inferior izquierdo: criatura activa del jugador
    DrawRectangle(100, 280, 480, 190, (Color){ 30, 44, 38, 255 });
    DrawRectangleLines(100, 280, 480, 190, GREEN);
    if (aliada != NULL)
    {
        DrawText(
            TextFormat("Tu equipo: %s %s", NOMBRE_VARIANTE[aliada->variante], ESPECIES[aliada->especie].nombre),
            125,
            300,
            24,
            WHITE
        );
        float fracAliada = (aliada->hpMax > 0) ? ((float)aliada->hp / (float)aliada->hpMax) : 0.0f;
        DrawRectangle(125, 338, 430, 20, DARKGRAY);
        DrawRectangle(125, 338, (int)(430 * fracAliada), 20, GREEN);
        DrawText(
            TextFormat("HP %d/%d  ATK %d  DEF %d  VEL %d", aliada->hp, aliada->hpMax, aliada->ataque, aliada->defensa, aliada->velocidad),
            125,
            368,
            20,
            LIGHTGRAY
        );
        DrawText(
            TextFormat("Pociones: %d  |  Pergaminos: %d", j->inventario.pociones, j->inventario.pergaminos),
            125,
            405,
            20,
            SKYBLUE
        );
    }

    // Panel derecho inferior: menú de acciones de combate
    DrawRectangle(screenWidth - 540, 280, 440, 230, (Color){ 32, 36, 48, 255 });
    DrawRectangleLines(screenWidth - 540, 280, 440, 230, GOLD);
    for (int i = 0; i < NUM_ACCIONES_COMBATE; i++)
    {
        int y = 302 + i * 48;
        bool sel = (i == cb->cursorAccion);
        DrawText(
            TextFormat("%s %s", sel ? ">" : " ", ACCIONES_COMBATE[i]),
            screenWidth - 510,
            y,
            22,
            sel ? GOLD : WHITE
        );
    }

    // Caja de texto inferior con el estado y resultado del turno
    DrawRectangle(100, screenHeight - 170, screenWidth - 200, 120, Fade(BLACK, 0.9f));
    DrawRectangleLines(100, screenHeight - 170, screenWidth - 200, 120, GOLD);
    DrawText(cb->mensaje, 125, screenHeight - 145, 24, GOLD);
    DrawText("ARRIBA/ABAJO: Elegir  |  C / ENTER: Confirmar accion", 125, screenHeight - 95, 20, LIGHTGRAY);
}

// Renderiza la interfaz de la tienda con artículos, precios y monedas disponibles
static void DibujarTienda(const Juego *j, int screenWidth, int screenHeight)
{
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.85f));
    DrawRectangle(220, 120, screenWidth - 440, screenHeight - 240, (Color){ 32, 28, 24, 255 });
    DrawRectangleLines(220, 120, screenWidth - 440, screenHeight - 240, GOLD);

    DrawText("TIENDA DEL GREMIO", 260, 150, 32, GOLD);
    DrawText(TextFormat("Monedas: %d   |   Pergaminos: %d   |   Pociones: %d", j->inventario.monedas, j->inventario.pergaminos, j->inventario.pociones), 260, 195, 22, YELLOW);

    for (int i = 0; i < NUM_TIENDA_ITEMS; i++)
    {
        int y = 260 + i * 110;
        Color fondo = (i == j->cursorTienda) ? (Color){ 75, 60, 35, 255 } : (Color){ 48, 42, 36, 255 };
        DrawRectangle(260, y, screenWidth - 520, 90, fondo);
        DrawRectangleLines(260, y, screenWidth - 520, 90, (i == j->cursorTienda) ? GOLD : GRAY);

        DrawText(
            TextFormat("%s %s - %d monedas", (i == j->cursorTienda) ? ">" : " ", TIENDA_ITEMS[i].nombre, TIENDA_ITEMS[i].precio),
            280,
            y + 14,
            24,
            WHITE
        );
        DrawText(TIENDA_ITEMS[i].descripcion, 280, y + 48, 19, LIGHTGRAY);
    }

    DrawText("ARRIBA/ABAJO: Seleccionar  |  C / ENTER: Comprar  |  ESC: Salir", 260, screenHeight - 170, 20, GREEN);
}

// Renderiza el menú del jugador con pestañas de equipo, colección e inventario
static void DibujarMenu(const Juego *j, int screenWidth, int screenHeight)
{
    const char *nombresPestana[TOTAL_PESTANAS] = { "Equipo", "Coleccion", "Inventario" };

    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.85f));
    DrawRectangle(180, 100, screenWidth - 360, screenHeight - 200, (Color){ 24, 30, 38, 255 });
    DrawRectangleLines(180, 100, screenWidth - 360, screenHeight - 200, SKYBLUE);

    for (int p = 0; p < TOTAL_PESTANAS; p++)
    {
        int px = 220 + p * 220;
        Color col = (p == (int)j->pestanaMenu) ? GOLD : GRAY;
        DrawText(TextFormat("[%s]", nombresPestana[p]), px, 130, 26, col);
    }

    if (j->pestanaMenu == PESTANA_EQUIPO)
    {
        DrawText(TextFormat("Equipo activo (%d / %d):", j->coleccion.numEquipo, MAX_EQUIPO), 220, 190, 24, WHITE);
        for (int i = 0; i < MAX_EQUIPO; i++)
        {
            int idx = j->coleccion.equipo[i];
            int y = 240 + i * 90;
            DrawRectangle(220, y, 820, 72, (Color){ 38, 46, 58, 255 });
            if (idx >= 0 && idx < j->coleccion.total)
            {
                const Criatura *c = &j->coleccion.lista[idx];
                DrawText(
                    TextFormat("Slot %d: %s %s  HP %d/%d  ATK %d  DEF %d  VEL %d", i + 1, NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, c->hp, c->hpMax, c->ataque, c->defensa, c->velocidad),
                    240,
                    y + 22,
                    22,
                    WHITE
                );
            }
            else
            {
                DrawText(TextFormat("Slot %d: (Vacio)", i + 1), 240, y + 22, 22, LIGHTGRAY);
            }
        }
        DrawText("U: Usar Pocion Basica (+20 HP) en criatura activa", 220, screenHeight - 210, 20, SKYBLUE);
    }
    else if (j->pestanaMenu == PESTANA_COLECCION)
    {
        DrawText(TextFormat("Criaturas capturadas (%d / %d):", j->coleccion.total, MAX_COLECCION), 220, 190, 24, WHITE);
        for (int i = 0; i < j->coleccion.total; i++)
        {
            const Criatura *c = &j->coleccion.lista[i];
            int y = 235 + i * 44;
            if (y > screenHeight - 180)
            {
                break;
            }
            bool sel = (i == j->cursorMenu);
            bool enEq = ColeccionEnEquipo(&j->coleccion, i);
            DrawText(
                TextFormat("%s #%d %s %s  HP %d/%d  ATK %d DEF %d VEL %d  %s", sel ? ">" : " ", i + 1, NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, c->hp, c->hpMax, c->ataque, c->defensa, c->velocidad, enEq ? "[EN EQUIPO]" : ""),
                220,
                y,
                21,
                sel ? GOLD : WHITE
            );
        }
        DrawText("ARRIBA/ABAJO: Elegir  |  C / ENTER: Alternar equipo  |  U: Usar Pocion", 220, screenHeight - 210, 20, SKYBLUE);
    }
    else
    {
        DrawText(TextFormat("Monedas: %d", j->inventario.monedas), 220, 210, 26, GOLD);
        DrawText(TextFormat("Pergaminos de Captura: %d", j->inventario.pergaminos), 220, 260, 26, WHITE);
        DrawText(TextFormat("Pociones Basicas: %d", j->inventario.pociones), 220, 310, 26, WHITE);
        DrawText("U: Usar Pocion Basica (+20 HP) en criatura activa", 220, 370, 22, SKYBLUE);
    }

    DrawText("IZQUIERDA/DERECHA: Pestana  |  F5: Guardar  |  F9: Cargar  |  M / ESC: Cerrar", 220, screenHeight - 150, 20, GREEN);
}

// Inicializa la ventana, carga el mapa y ejecuta el ciclo principal del juego
int main(void)
{
    const int screenWidth = 1800;
    const int screenHeight = 900;

    InitWindow(screenWidth, screenHeight, "Scrollbound - Alpha V.");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    InicializarMapa();

    Juego juego;
    NuevaPartida(&juego, screenWidth, screenHeight);
    bool salir = false;

    while (!salir && !WindowShouldClose())
    {
        Juego *j = &juego;
        float dt = GetFrameTime();
        const NodoMapa *nodo = &mapa[j->zonaActual];

        int zonaColision = -1;
        const NpcMundo *npcCercano = NULL;
        bool mostrarInteraccion = false;

        switch (j->estado)
        {
            case ESTADO_EXPLORANDO:
            {
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    salir = true;
                    break;
                }

                if (IsKeyPressed(KEY_M))
                {
                    CambiarEstado(j, ESTADO_MENU);
                    break;
                }

                if (IsActionPressed(ACTION_FIRE))
                {
                    CambiarZona(j, &nodo, ZONA_CIUDAD, INICIO_JUGADOR);
                }

                float distanciaRecorrida = 0.0f;
                ActualizarJugadorYCamara(&j->jugador, &j->camara, nodo, dt, &j->releaseAction, &distanciaRecorrida);

                Rectangle caja = HitboxPies(j->jugador);

                // Evalúa encuentros aleatorios solo fuera de caminos y áreas seguras
                if (j->zonaActual != ZONA_CIUDAD && nodo->permiteEncuentros && distanciaRecorrida > 0.0f && !EnZonaSegura(nodo, caja))
                {
                    if (EncuentrosAvanzar(&j->encuentros, distanciaRecorrida, &j->rng))
                    {
                        int especie = SortearEspecie(&nodo->tablaEncuentros, &j->rng);
                        int variante = SortearVariante(&j->rng);
                        IniciarEncuentro(j, nodo, especie, variante);
                        break;
                    }
                }

                if (IsKeyPressed(KEY_F1))
                {
                    j->verHitbox = !j->verHitbox;
                }
                if (IsKeyPressed(KEY_F2))
                {
                    // Alterna la bandera del primer pergamino para probar el bloqueo de salida
                    if (j->banderas[BANDERA_PRIMER_PERGAMINO] == 0)
                    {
                        j->banderas[BANDERA_PRIMER_PERGAMINO] = 1;
                        Aviso(j, "Bandera de primer pergamino activada (prueba)");
                    }
                    else
                    {
                        j->banderas[BANDERA_PRIMER_PERGAMINO] = 0;
                        Aviso(j, "Bandera de primer pergamino desactivada (prueba)");
                    }
                }
                if (IsKeyPressed(KEY_F4) && j->zonaActual != ZONA_CIUDAD && nodo->permiteEncuentros)
                {
                    // Fuerza un encuentro aleatorio inmediato en la zona exterior actual
                    int especie = SortearEspecie(&nodo->tablaEncuentros, &j->rng);
                    int variante = SortearVariante(&j->rng);
                    IniciarEncuentro(j, nodo, especie, variante);
                    break;
                }
                if (IsKeyPressed(KEY_F5))
                {
                    if (GuardarEstadoJuego(j))
                    {
                        Aviso(j, "Partida guardada en scrollbound_save.dat.");
                    }
                    else
                    {
                        Aviso(j, "Error al guardar la partida.");
                    }
                }
                if (IsKeyPressed(KEY_F9))
                {
                    if (CargarEstadoJuego(j, screenWidth, screenHeight))
                    {
                        nodo = &mapa[j->zonaActual];
                        Aviso(j, "Partida cargada correctamente.");
                    }
                    else
                    {
                        Aviso(j, "No se encontro un guardado valido.");
                    }
                }
                if (IsKeyPressed(KEY_TAB))
                {
                    AlternarControles(&j->actionSet);
                }

                // Detecta NPCs cercanos incluyendo alcance desde el otro lado de un mostrador
                for (int i = 0; i < nodo->numNpcs; i++)
                {
                    Rectangle rangoNpc = {
                        nodo->npcs[i].rect.x - RANGO_INTERACCION_NPC,
                        nodo->npcs[i].rect.y - RANGO_INTERACCION_NPC,
                        nodo->npcs[i].rect.width + RANGO_INTERACCION_NPC * 2.0f,
                        nodo->npcs[i].rect.height + RANGO_INTERACCION_NPC * 2.0f
                    };

                    if (CheckCollisionRecs(caja, rangoNpc))
                    {
                        npcCercano = &nodo->npcs[i];
                        if (IsActionPressed(ACTION_INTERACCION))
                        {
                            j->npcActual = npcCercano;
                            CambiarEstado(j, ESTADO_DIALOGO);
                        }
                        break;
                    }
                }

                if (j->estado != ESTADO_EXPLORANDO)
                {
                    break;
                }

                // Evalúa colisión con zonas interactivas, cama de la casa y transiciones de zona
                for (int i = 0; i < nodo->numZonasInteraccion; i++)
                {
                    if (CheckCollisionRecs(caja, nodo->zonasInteraccion[i].rect))
                    {
                        zonaColision = i;

                        if (IsActionPressed(ACTION_INTERACCION))
                        {
                            const ZonaIn *zi = &nodo->zonasInteraccion[i];

                            if (j->zonaActual == ZONA_CASA && zi->zonaDestino == ZONA_NINGUNA)
                            {
                                AbrirConfirmacionCuracion(j, "Quieres descansar en la cama y curar a todo tu equipo?");
                            }
                            else if (zi->zonaDestino != ZONA_NINGUNA)
                            {
                                bool saleAExterior = (j->zonaActual == ZONA_CIUDAD && EsZonaExterior(zi->zonaDestino));
                                bool tienePergamino = (j->banderas[BANDERA_PRIMER_PERGAMINO] != 0);

                                if (saleAExterior && !tienePergamino)
                                {
                                    Aviso(j, "Debes obtener el primer pergamino en la tienda antes de salir a zonas exteriores.");
                                    break;
                                }

                                CambiarZona(j, &nodo, zi->zonaDestino, zi->spawnPos);

                                zonaColision = -1;
                                mostrarInteraccion = false;
                            }
                            else
                            {
                                mostrarInteraccion = !mostrarInteraccion;
                            }
                        }
                        break;
                    }
                }

                if (zonaColision == -1)
                {
                    mostrarInteraccion = false;
                }
                break;
            }

            case ESTADO_DIALOGO:
            {
                if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
                {
                    j->lineaDialogo++;
                    if (j->npcActual == NULL || j->lineaDialogo >= j->npcActual->numLineas)
                    {
                        if (j->npcActual != NULL && j->npcActual->rol == NPC_TIENDA)
                        {
                            CambiarEstado(j, ESTADO_TIENDA);
                        }
                        else if (j->npcActual != NULL && j->npcActual->rol == NPC_POSADA_CURAR)
                        {
                            AbrirConfirmacionCuracion(j, "El Posadero ofrece curar a todo tu equipo. Aceptar?");
                        }
                        else if (j->npcActual != NULL && j->npcActual->rol == NPC_PRUEBA_ENCUENTRO && nodo->permiteEncuentros)
                        {
                            int especie = SortearEspecie(&nodo->tablaEncuentros, &j->rng);
                            int variante = SortearVariante(&j->rng);
                            IniciarEncuentro(j, nodo, especie, variante);
                        }
                        else if (j->npcActual != NULL && j->npcActual->rol == NPC_PRUEBA_COMBATE)
                        {
                            int especie = (nodo->permiteEncuentros && nodo->tablaEncuentros.cantidad > 0)
                                ? SortearEspecie(&nodo->tablaEncuentros, &j->rng)
                                : ESPECIE_GOBLIN;
                            int variante = SortearVariante(&j->rng);
                            IniciarCombateDirecto(j, CrearCriatura(especie, variante));
                        }
                        else
                        {
                            CambiarEstado(j, ESTADO_EXPLORANDO);
                        }
                    }
                }

                if (IsKeyPressed(KEY_ESCAPE))
                {
                    CambiarEstado(j, ESTADO_EXPLORANDO);
                }
                break;
            }

            case ESTADO_CONFIRMAR_CURACION:
            {
                if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER))
                {
                    const char *mensajeExito = (j->zonaActual == ZONA_CASA)
                        ? "Descansaste en la cama. Todo tu equipo recupero su HP."
                        : "El Posadero curo por completo a tu equipo.";
                    CurarEquipoCompleto(j, mensajeExito);
                }
                else if (IsKeyPressed(KEY_ESCAPE))
                {
                    CambiarEstado(j, ESTADO_EXPLORANDO);
                    Aviso(j, "Decidiste no curar por ahora.");
                }
                break;
            }

            case ESTADO_ENCUENTRO:
            {
                if (IsKeyPressed(KEY_ENTER))
                {
                    IniciarCombateDesdeEncuentro(j);
                }
                else if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_F))
                {
                    IntentarCapturarSalvaje(j);
                }
                else if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE))
                {
                    CambiarEstado(j, ESTADO_EXPLORANDO);
                }
                break;
            }

            case ESTADO_COMBATE:
            {
                if (!j->combate.combateTerminado)
                {
                    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
                    {
                        j->combate.cursorAccion = (j->combate.cursorAccion - 1 + NUM_ACCIONES_COMBATE) % NUM_ACCIONES_COMBATE;
                    }
                    else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                    {
                        j->combate.cursorAccion = (j->combate.cursorAccion + 1) % NUM_ACCIONES_COMBATE;
                    }
                    else if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER))
                    {
                        EjecutarTurnoCombate(j, j->combate.cursorAccion);
                    }
                    else if (IsKeyPressed(KEY_ESCAPE))
                    {
                        CambiarEstado(j, ESTADO_EXPLORANDO);
                        Aviso(j, "Huiste del combate.");
                    }
                }
                else if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ESCAPE))
                {
                    EjecutarTurnoCombate(j, j->combate.cursorAccion);
                }
                break;
            }

            case ESTADO_TIENDA:
            {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
                {
                    j->cursorTienda = (j->cursorTienda - 1 + NUM_TIENDA_ITEMS) % NUM_TIENDA_ITEMS;
                }
                else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                {
                    j->cursorTienda = (j->cursorTienda + 1) % NUM_TIENDA_ITEMS;
                }
                else if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER))
                {
                    ComprarArticuloTienda(j, j->cursorTienda);
                }
                else if (IsKeyPressed(KEY_ESCAPE))
                {
                    CambiarEstado(j, ESTADO_EXPLORANDO);
                }
                break;
            }

            case ESTADO_MENU:
            {
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
                {
                    j->pestanaMenu = (PestanaMenu)(((int)j->pestanaMenu - 1 + TOTAL_PESTANAS) % TOTAL_PESTANAS);
                    j->cursorMenu = 0;
                }
                else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
                {
                    j->pestanaMenu = (PestanaMenu)(((int)j->pestanaMenu + 1) % TOTAL_PESTANAS);
                    j->cursorMenu = 0;
                }
                else if (j->pestanaMenu == PESTANA_COLECCION && j->coleccion.total > 0)
                {
                    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
                    {
                        j->cursorMenu = (j->cursorMenu - 1 + j->coleccion.total) % j->coleccion.total;
                    }
                    else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                    {
                        j->cursorMenu = (j->cursorMenu + 1) % j->coleccion.total;
                    }
                    else if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER))
                    {
                        if (!ColeccionAlternarEquipo(&j->coleccion, j->cursorMenu))
                        {
                            Aviso(j, "No se puede modificar el equipo en este momento.");
                        }
                    }
                }

                if (IsKeyPressed(KEY_U))
                {
                    UsarPocionEnMenu(j);
                }

                if (IsKeyPressed(KEY_F5))
                {
                    if (GuardarEstadoJuego(j))
                    {
                        Aviso(j, "Partida guardada en scrollbound_save.dat.");
                    }
                    else
                    {
                        Aviso(j, "Error al guardar la partida.");
                    }
                }
                else if (IsKeyPressed(KEY_F9))
                {
                    if (CargarEstadoJuego(j, screenWidth, screenHeight))
                    {
                        nodo = &mapa[j->zonaActual];
                        Aviso(j, "Partida cargada correctamente.");
                    }
                    else
                    {
                        Aviso(j, "No se encontro un guardado valido.");
                    }
                }
                else if (IsKeyPressed(KEY_M) || IsKeyPressed(KEY_ESCAPE))
                {
                    CambiarEstado(j, ESTADO_EXPLORANDO);
                }
                break;
            }

            default:
            {
                break;
            }
        }

        if (j->avisoTiempo > 0.0f)
        {
            j->avisoTiempo -= dt;
        }

        BeginDrawing();

            if (j->estado == ESTADO_ENCUENTRO)
            {
                DibujarEncuentro(j, screenWidth, screenHeight);
            }
            else if (j->estado == ESTADO_COMBATE)
            {
                DibujarCombate(j, screenWidth, screenHeight);
            }
            else if (j->estado == ESTADO_TIENDA)
            {
                DibujarTienda(j, screenWidth, screenHeight);
            }
            else if (j->estado == ESTADO_MENU)
            {
                DibujarMenu(j, screenWidth, screenHeight);
            }
            else
            {
                ClearBackground(DARKGRAY);

                BeginMode2D(j->camara);

                    DibujarZonaMapa(nodo);

                    Color colorJugador = j->releaseAction ? BLUE : RED;
                    DrawRectangleRec(j->jugador, colorJugador);
                    if (j->verHitbox)
                    {
                        DrawRectangleLinesEx(HitboxPies(j->jugador), 2, ORANGE);
                    }

                EndMode2D();

                const char *textoControles = (j->actionSet == 0)
                    ? "Current input set: WASD (default)"
                    : "Current input set: Arrow keys";
                const char *estadoPergamino = (j->banderas[BANDERA_PRIMER_PERGAMINO] != 0)
                    ? "listo"
                    : "pendiente";

                DrawText(textoControles, 10, 10, 20, WHITE);
                DrawText("M: Menu | TAB: Controles | C: Interactuar | F5: Guardar | F9: Cargar", 10, 40, 20, GREEN);
                DrawText(
                    TextFormat("Pergamino 1o: %s | Pergaminos: %d | Pociones: %d | Monedas: %d", estadoPergamino, j->inventario.pergaminos, j->inventario.pociones, j->inventario.monedas),
                    10,
                    70,
                    20,
                    GOLD
                );

                if (npcCercano != NULL && j->estado == ESTADO_EXPLORANDO)
                {
                    DrawText(TextFormat("C: hablar con %s", npcCercano->nombre), 10, 105, 20, SKYBLUE);
                }

                if (zonaColision != -1)
                {
                    const ZonaIn *tocada = &nodo->zonasInteraccion[zonaColision];
                    DrawText(TextFormat("Colision con zona: %s", tocada->nombre), 10, 135, 20, RED);

                    if (j->zonaActual == ZONA_CASA && tocada->zonaDestino == ZONA_NINGUNA)
                    {
                        DrawText("C: descansar en la cama y curar equipo", 10, 170, 20, SKYBLUE);
                    }
                    else if (tocada->zonaDestino != ZONA_NINGUNA)
                    {
                        DrawText(TextFormat("C: ir a %s", mapa[tocada->zonaDestino].nombre), 10, 170, 20, GREEN);
                    }
                }

                if (mostrarInteraccion && zonaColision != -1)
                {
                    DrawText(
                        TextFormat("Interactuando con zona: %s", nodo->zonasInteraccion[zonaColision].nombre),
                        10,
                        205,
                        20,
                        DARKGREEN
                    );
                }

                // Dibuja el cuadro de diálogo activo en la parte inferior de la pantalla
                if (j->estado == ESTADO_DIALOGO && j->npcActual != NULL)
                {
                    int idx = j->lineaDialogo;
                    if (idx >= j->npcActual->numLineas)
                    {
                        idx = j->npcActual->numLineas - 1;
                    }

                    DrawRectangle(40, screenHeight - 160, screenWidth - 80, 120, Fade(BLACK, 0.88f));
                    DrawRectangleLines(40, screenHeight - 160, screenWidth - 80, 120, GOLD);
                    DrawText(j->npcActual->nombre, 60, screenHeight - 148, 24, GOLD);
                    DrawText(j->npcActual->lineas[idx], 60, screenHeight - 108, 24, WHITE);
                }

                // Dibuja la ventana de confirmación para curar al equipo en Posada o Cama
                if (j->estado == ESTADO_CONFIRMAR_CURACION)
                {
                    int wx = 260;
                    int wy = screenHeight / 2 - 90;
                    int ww = screenWidth - 520;
                    int wh = 170;

                    DrawRectangle(wx, wy, ww, wh, Fade(BLACK, 0.92f));
                    DrawRectangleLines(wx, wy, ww, wh, SKYBLUE);
                    DrawText(j->textoCuracion, wx + 30, wy + 28, 24, WHITE);
                    DrawText("C / ENTER: Si, curar equipo   |   ESC: No, cancelar", wx + 30, wy + 105, 22, GREEN);
                }

                DrawText(TextFormat("Zona: %s", nodo->nombre), 10, screenHeight - 30, 20, WHITE);
            }

            // Dibuja el banner de aviso temporal si hay uno activo
            if (j->avisoTiempo > 0.0f)
            {
                float opacidad = fminf(1.0f, j->avisoTiempo / 0.5f);
                int ancho = MeasureText(j->aviso, 24) + 40;
                int x = (screenWidth - ancho) / 2;
                DrawRectangle(x, 20, ancho, 46, Fade(BLACK, 0.85f * opacidad));
                DrawText(j->aviso, x + 20, 32, 24, Fade(WHITE, opacidad));
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}