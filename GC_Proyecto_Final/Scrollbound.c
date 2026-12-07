#include "raylib.h"
#include "Zonas.h"
#include "MovimientoCamara.h"
#include "sistemas.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

// Estados principales del bucle de juego
typedef enum Estado {
    ESTADO_EXPLORANDO,
    ESTADO_DIALOGO
} Estado;

// Estado global de la sesión, entidad del jugador, cámara, banderas y avisos
typedef struct Juego {
    Estado estado;
    int zonaActual;
    Rectangle jugador;
    Camera2D camara;
    char actionSet;
    bool releaseAction;
    bool verHitbox;
    int banderas[MAX_BANDERAS];
    const NpcMundo *npcActual;
    int lineaDialogo;
    char aviso[128];
    float avisoTiempo;
} Juego;

// Coordenada inicial del jugador dentro de la ciudad
static const Vector2 INICIO_JUGADOR = { 1180.0f, 1000.0f };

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
    j->estado = nuevo;
}

// Reinicia la estructura Juego, controles, zona inicial y cámara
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

    j->estado = ESTADO_EXPLORANDO;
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

                if (IsActionPressed(ACTION_FIRE))
                {
                    j->zonaActual = ZONA_CIUDAD;
                    nodo = &mapa[j->zonaActual];
                    ReposicionarJugadorYCamara(&j->jugador, &j->camara, nodo, INICIO_JUGADOR);
                }

                ActualizarJugadorYCamara(&j->jugador, &j->camara, nodo, dt, &j->releaseAction);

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
                if (IsKeyPressed(KEY_TAB))
                {
                    AlternarControles(&j->actionSet);
                }

                Rectangle caja = HitboxPies(j->jugador);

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

                // Evalúa colisión con zonas interactivas y valida requisitos para salir de la ciudad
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
                                bool saleDeCiudad = (j->zonaActual == ZONA_CIUDAD && zi->zonaDestino != ZONA_CIUDAD);
                                bool tienePergamino = (j->banderas[BANDERA_PRIMER_PERGAMINO] != 0);

                                if (saleDeCiudad && !tienePergamino)
                                {
                                    Aviso(j, "Debes obtener el primer pergamino en la tienda antes de salir de la ciudad.");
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
                        CambiarEstado(j, ESTADO_EXPLORANDO);
                    }
                }

                if (IsKeyPressed(KEY_ESCAPE))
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
            DrawText("TAB: cambiar teclas | C: interactuar | F1: hitbox | F2: probar pergamino 1o", 10, 40, 20, GREEN);
            DrawText(TextFormat("Pergamino 1o: %s", estadoPergamino), 10, 70, 20, GOLD);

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