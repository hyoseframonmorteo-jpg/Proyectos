#include "raylib.h"
#include "TiposJuego.h"
#include "Zonas.h"
#include "MundoEventos.h"
#include "MovimientoCamara.h"
#include "Sistemas.h"
#include "IntroMenu.h"
#include "villano_raylib/rostro.h"

/* Dibuja un letrero centrado horizontalmente con fondo de papel UI. */
void DibujarCartelCentrado(
    int anchoPantalla,
    int y,
    int alto,
    int tamTexto,
    int anchoMin,
    int margenX,
    const char *texto,
    Color colorTexto
)
{
    int w = MeasureText(texto, tamTexto) + margenX * 2;
    if (w < anchoMin) w = anchoMin;
    if (w > anchoPantalla - 40) w = anchoPantalla - 40;
    int x = (anchoPantalla - w) / 2;
    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)x, (float)y, (float)w, (float)alto }, 14.0f, WHITE);
    DrawText(texto, x + margenX, y + (alto - tamTexto) / 2, tamTexto, colorTexto);
}

/* Muestra el aviso temporal de eventos en la parte superior de la pantalla. */
void DibujarBannerAviso(const EstadoJuego *juego, int anchoActual)
{
    if (juego == NULL || juego->eventos.avisoTiempo <= 0.0f || juego->eventos.aviso[0] == '\0')
    {
        return;
    }

    DibujarCartelCentrado(
        anchoActual,
        72,
        46,
        20,
        340,
        18,
        juego->eventos.aviso,
        WHITE
    );
}

/* Dibuja la cinta con el nombre de la zona y el aviso de interaccion cercano. */
void DibujarIndicadoresExploracion(
    const EstadoJuego *juego,
    const NodoMapa *nodoActual,
    const NpcMundo *npcCercano,
    int zonaColision,
    bool mostrarInteraccion,
    int anchoActual,
    int altoActual
)
{
    if (juego == NULL || nodoActual == NULL)
    {
        return;
    }

    /* Banner superior de zona actual */
    const char *textoZona = TextFormat("Zona: %s", nodoActual->nombre);
    int wZona = MeasureText(textoZona, 20) + 46;
    if (wZona < 380) wZona = 380;
    DibujarCintaUI(4, (Rectangle){ 14.0f, 14.0f, (float)wZona, 46.0f }, WHITE);
    DrawText(textoZona, 36, 26, 20, WHITE);

    /* Aviso de interaccion / colision con NPC o zona interactuable */
    const char *textoAccion = NULL;
    if (npcCercano != NULL && npcCercano->nombre != NULL)
    {
        textoAccion = TextFormat("C: Hablar con %s", npcCercano->nombre);
    }
    else if (zonaColision >= 0 && zonaColision < nodoActual->numZonasInteraccion)
    {
        const ZonaIn *zi = &nodoActual->zonasInteraccion[zonaColision];
        if (mostrarInteraccion && zi->nombre != NULL)
        {
            textoAccion = TextFormat("Interactuando con: %s (C para cerrar)", zi->nombre);
        }
        else if (zi->nombre != NULL)
        {
            textoAccion = TextFormat("C: Interactuar (%s)", zi->nombre);
        }
        else
        {
            textoAccion = "C: Interactuar";
        }
    }

    if (textoAccion != NULL)
    {
        DibujarCartelCentrado(
            anchoActual,
            altoActual - 130,
            40,
            22,
            0,
            16,
            textoAccion,
            YELLOW
        );
    }
}

/* Inicializa la ventana, carga recursos y ejecuta el ciclo principal del juego. */
int main(void)
{
    int screenWidth = 1600;
    int screenHeight = 900;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Scrollbound");
    SetExitKey(KEY_NULL);
    MaximizeWindow();
    SetTargetFPS(60);

    InicializarMapa();
    CargarRecursosJuego("assets/");
    CargarVillanoRostro("src/villano_raylib/puntos.txt");

    EstadoJuego juego = { 0 };
    NuevaPartidaJuego(&juego, GetScreenWidth(), GetScreenHeight(), true);

    const NodoMapa *nodoActual = &mapa[juego.zonaActual];
    const NpcMundo *npcCercano = NULL;
    int zonaColision = -1;
    bool mostrarInteraccion = false;

    while (!WindowShouldClose() && !juego.salirSolicitado)
    {
        float dt = GetFrameTime();
        int anchoActual = GetScreenWidth();
        int altoActual = GetScreenHeight();

        ActualizarEstadoJuego(
            &juego,
            &nodoActual,
            anchoActual,
            altoActual,
            dt,
            &npcCercano,
            &zonaColision,
            &mostrarInteraccion
        );

        EstadoPartida estadoDibujo = (juego.estado == ESTADO_PAUSA) ? juego.estadoAntesPausa : juego.estado;
        bool enCombateJefe = (estadoDibujo == ESTADO_COMBATE && juego.combate.esCombateJefe);
        if (juego.estado != ESTADO_PAUSA)
        {
            float fracDragon = 1.0f;
            if (enCombateJefe && juego.combate.equipoRival[0].hpMax > 0)
            {
                fracDragon = (float)juego.combate.equipoRival[0].hp / (float)juego.combate.equipoRival[0].hpMax;
            }
            if (juego.estado == ESTADO_CINEMATICA_INICIO)
            {
                if (juego.intro.tiempo < 3.2f) EstablecerExpresionVillano("Seria");
                else if (juego.intro.tiempo < 8.8f) EstablecerExpresionVillano("Feliz");
                else EstablecerExpresionVillano("Enojado");
                RenderizarTexturaVillano();
            }
            else if (juego.estado == ESTADO_CINEMATICA_FINAL)
            {
                EstablecerExpresionVillano("Seria");
                RenderizarTexturaVillano();
            }
            else if (juego.zonaActual == ZONA_JEFE || enCombateJefe)
            {
                ActualizarVillanoRostro(dt, enCombateJefe, fracDragon);
                RenderizarTexturaVillano();
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (estadoDibujo == ESTADO_INTRO_LOGO)
        {
            DibujarIntroLogo(&juego.intro, anchoActual, altoActual);
        }
        else if (estadoDibujo == ESTADO_INTRO_BATALLA)
        {
            DibujarIntroBatalla(&juego.intro, anchoActual, altoActual);
        }
        else if (estadoDibujo == ESTADO_MENU_PRINCIPAL)
        {
            DibujarMenuPrincipal(&juego, anchoActual, altoActual);
        }
        else if (estadoDibujo == ESTADO_CINEMATICA_INICIO)
        {
            DibujarCinematicaInicio(&juego, anchoActual, altoActual);
        }
        else if (estadoDibujo == ESTADO_CINEMATICA_FINAL)
        {
            DibujarCinematicaFinal(&juego, anchoActual, altoActual);
        }
        else
        {
            BeginMode2D(juego.camara);
            DibujarZonaMapa(nodoActual, juego.verHitbox);

            if (estadoDibujo == ESTADO_EXPLORANDO ||
                estadoDibujo == ESTADO_DIALOGO ||
                estadoDibujo == ESTADO_CONFIRMAR_CURACION ||
                estadoDibujo == ESTADO_MENU ||
                estadoDibujo == ESTADO_TIENDA)
            {
                DibujarNpcsDeZona(nodoActual, juego.verHitbox);
                DibujarJugadorTextura(juego.jugador, WHITE);
                if (juego.verHitbox)
                {
                    DrawRectangleLinesEx(juego.jugador, 2, RED);
                    DrawRectangleLinesEx(HitboxPies(juego.jugador), 2, LIME);
                }
            }
            EndMode2D();

            if (estadoDibujo == ESTADO_EXPLORANDO)
            {
                DibujarIndicadoresExploracion(&juego, nodoActual, npcCercano, zonaColision, mostrarInteraccion, anchoActual, altoActual);
            }
            else if (estadoDibujo == ESTADO_DIALOGO)
            {
                DibujarCuadroDialogo(&juego.eventos, anchoActual, altoActual);
            }
            else if (estadoDibujo == ESTADO_CONFIRMAR_CURACION)
            {
                DibujarConfirmacionCuracion(&juego.eventos, anchoActual, altoActual);
            }
            else if (estadoDibujo == ESTADO_ENCUENTRO)
            {
                DibujarEncuentroJuego(&juego, anchoActual, altoActual);
            }
            else if (estadoDibujo == ESTADO_COMBATE)
            {
                DibujarCombateJuego(&juego, anchoActual, altoActual);
            }
            else if (estadoDibujo == ESTADO_TIENDA)
            {
                DibujarTiendaJuego(&juego, anchoActual, altoActual);
            }
            else if (estadoDibujo == ESTADO_MENU)
            {
                DibujarMenuJuego(&juego, anchoActual, altoActual);
            }
        }

        if (estadoDibujo != ESTADO_CINEMATICA_INICIO && estadoDibujo != ESTADO_CINEMATICA_FINAL)
        {
            DibujarBannerAviso(&juego, anchoActual);
        }

        if (juego.estado == ESTADO_PAUSA)
        {
            DrawRectangle(0, 0, anchoActual, altoActual, Fade(BLACK, 0.58f));
            Rectangle cajaPausa = { (float)(anchoActual / 2 - 220), (float)(altoActual / 2 - 90), 440.0f, 180.0f };
            DibujarPanelUI(UI_PANEL_MADERA, cajaPausa, 22.0f, WHITE);
            const char *txtPausa = "PAUSA";
            const char *txtReanudar = "Presiona P para reanudar";
            DrawText(txtPausa, anchoActual / 2 - MeasureText(txtPausa, 48) / 2, altoActual / 2 - 42, 48, GOLD);
            DrawText(txtReanudar, anchoActual / 2 - MeasureText(txtReanudar, 22) / 2, altoActual / 2 + 28, 22, WHITE);
        }
        EndDrawing();
    }

    DescargarVillanoRostro();
    DescargarRecursosJuego();
    CloseWindow();
    return 0;
}