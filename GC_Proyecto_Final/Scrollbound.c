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

// Estados principales del bucle de juego
typedef enum Estado {
    ESTADO_EXPLORANDO,
    ESTADO_DIALOGO,
    ESTADO_ENCUENTRO,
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
    char mensaje[96];
} DatosEncuentro;

// Estado global de la sesión, entidades, menús, tienda, persistencia y avisos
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
    DatosEncuentro encuentro;
    int cursorTienda;
    PestanaMenu pestanaMenu;
    int cursorMenu;
    char aviso[128];
    float avisoTiempo;
} Juego;

// Coordenada inicial del jugador dentro de la ciudad
static const Vector2 INICIO_JUGADOR = { 1180.0f, 1000.0f };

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

// Inicia un encuentro salvaje solo si nodo permite encuentros y la especie es válida
static void IniciarEncuentro(Juego *j, const NodoMapa *nodo, int especie, int variante)
{
    if (nodo == NULL || !nodo->permiteEncuentros || nodo->tablaEncuentros.cantidad <= 0)
    {
        return;
    }
    if (especie < 0 || especie >= TOTAL_ESPECIES)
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

// Renderiza la vista de encuentro con estadísticas, probabilidad y opciones de captura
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
    DrawText("C / F: Lanzar pergamino  |  ESC / ENTER / ESPACIO: Huir y volver", cx, 490, 20, WHITE);
}

// Renderiza la interfaz de la tienda con artículos, precios y monedas disponibles
static void DibujarTienda(const Juego *j, int screenWidth, int screenHeight)
{
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.85f));
    DrawRectangle(220, 120, screenWidth - 440, screenHeight - 240, (Color){ 32, 28, 24, 255 });
    DrawRectangleLines(220, 120, screenWidth - 440, screenHeight - 240, GOLD);

    DrawText("TIENDA DEL GREMIO", 260, 150, 32, GOLD);
    DrawText(TextFormat("Monedas: %d   |   Pergaminos: %d", j->inventario.monedas, j->inventario.pergaminos), 260, 195, 22, YELLOW);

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
                TextFormat("%s #%d %s %s  ATK %d DEF %d VEL %d  %s", sel ? ">" : " ", i + 1, NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, c->ataque, c->defensa, c->velocidad, enEq ? "[EN EQUIPO]" : ""),
                220,
                y,
                21,
                sel ? GOLD : WHITE
            );
        }
        DrawText("ARRIBA/ABAJO: Elegir  |  C / ENTER: Alternar en equipo", 220, screenHeight - 210, 20, SKYBLUE);
    }
    else
    {
        DrawText(TextFormat("Monedas: %d", j->inventario.monedas), 220, 210, 26, GOLD);
        DrawText(TextFormat("Pergaminos de Captura: %d", j->inventario.pergaminos), 220, 260, 26, WHITE);
        DrawText(TextFormat("Pociones Basicas: %d", j->inventario.pociones), 220, 310, 26, WHITE);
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
                    j->zonaActual = ZONA_CIUDAD;
                    nodo = &mapa[j->zonaActual];
                    ReposicionarJugadorYCamara(&j->jugador, &j->camara, nodo, INICIO_JUGADOR);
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

                // Detecta NPCs cercanos y abre su diálogo al pulsar la tecla de interacción
                for (int i = 0; i < nodo->numNpcs; i++)
                {
                    Rectangle rangoNpc = {
                        nodo->npcs[i].rect.x - 28.0f,
                        nodo->npcs[i].rect.y - 28.0f,
                        nodo->npcs[i].rect.width + 56.0f,
                        nodo->npcs[i].rect.height + 56.0f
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

                // Evalúa colisión con zonas interactivas y permite entrar a edificios de la ciudad libremente
                for (int i = 0; i < nodo->numZonasInteraccion; i++)
                {
                    if (CheckCollisionRecs(caja, nodo->zonasInteraccion[i].rect))
                    {
                        zonaColision = i;

                        if (IsActionPressed(ACTION_INTERACCION))
                        {
                            const ZonaIn *zi = &nodo->zonasInteraccion[i];

                            if (zi->zonaDestino != ZONA_NINGUNA)
                            {
                                bool saleAExterior = (j->zonaActual == ZONA_CIUDAD && EsZonaExterior(zi->zonaDestino));
                                bool tienePergamino = (j->banderas[BANDERA_PRIMER_PERGAMINO] != 0);

                                if (saleAExterior && !tienePergamino)
                                {
                                    Aviso(j, "Debes obtener el primer pergamino en la tienda antes de salir a zonas exteriores.");
                                    break;
                                }

                                j->zonaActual = zi->zonaDestino;
                                nodo = &mapa[j->zonaActual];
                                ReposicionarJugadorYCamara(&j->jugador, &j->camara, nodo, zi->spawnPos);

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
                        else if (j->npcActual != NULL && j->npcActual->rol == NPC_PRUEBA_ENCUENTRO && nodo->permiteEncuentros)
                        {
                            int especie = SortearEspecie(&nodo->tablaEncuentros, &j->rng);
                            int variante = SortearVariante(&j->rng);
                            IniciarEncuentro(j, nodo, especie, variante);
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

            case ESTADO_ENCUENTRO:
            {
                if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_F))
                {
                    IntentarCapturarSalvaje(j);
                }
                else if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
                {
                    CambiarEstado(j, ESTADO_EXPLORANDO);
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
                    TextFormat("Pergamino 1o: %s | Pergaminos: %d | Monedas: %d", estadoPergamino, j->inventario.pergaminos, j->inventario.monedas),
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

                    if (tocada->zonaDestino != ZONA_NINGUNA)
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