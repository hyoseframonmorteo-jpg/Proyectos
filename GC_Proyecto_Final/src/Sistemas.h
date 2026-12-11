#ifndef SISTEMAS_H
#define SISTEMAS_H

#include "raylib.h"
#include "TiposJuego.h"
#include "Zonas.h"
#include "MundoEventos.h"
#include "MovimientoCamara.h"
#include <stdint.h>
#include <stdbool.h>

#define ARCHIVO_GUARDADO "scrollbound_save.dat"
#define NUM_ACCIONES_COMBATE 5

extern const Vector2 INICIO_JUGADOR;
extern const char *ACCIONES_COMBATE[NUM_ACCIONES_COMBATE];

typedef enum EstadoPartida {
    ESTADO_INTRO_LOGO,
    ESTADO_INTRO_BATALLA,
    ESTADO_MENU_PRINCIPAL,
    ESTADO_CINEMATICA_INICIO,
    ESTADO_EXPLORANDO,
    ESTADO_DIALOGO,
    ESTADO_CONFIRMAR_CURACION,
    ESTADO_ENCUENTRO,
    ESTADO_COMBATE,
    ESTADO_CINEMATICA_FINAL,
    ESTADO_TIENDA,
    ESTADO_MENU,
    ESTADO_PAUSA
} EstadoPartida;

typedef enum PestanaMenu {
    PESTANA_EQUIPO = 0,
    PESTANA_COLECCION,
    PESTANA_INVENTARIO,
    PESTANA_MEJORA,
    PESTANA_DESARROLLADOR,
    TOTAL_PESTANAS
} PestanaMenu;

typedef struct DatosEncuentro {
    Criatura salvaje;
    char mensaje[128];
} DatosEncuentro;

typedef struct DatosCombate {
    Criatura salvaje;
    Criatura equipoRival[MAX_EQUIPO];
    int totalRivales;
    int idxRivalActivo;
    bool esCombateJefe;
    int idxCriaturaJugador;
    int cursorAccion;
    int turno;
    bool eligiendoCambio;
    int cursorCambio;
    bool combateTerminado;
    char mensaje[128];
    char detalleTurno[128];
} DatosCombate;

typedef struct DatosIntro {
    float tiempo;
    Criatura criaturaA;
    Criatura criaturaB;
} DatosIntro;

typedef struct EstadoJuego {
    EstadoPartida estado;
    EstadoPartida estadoAntesPausa;
    int zonaActual;
    Rectangle jugador;
    Camera2D camara;
    char actionSet;
    bool verHitbox;
    bool modoDesarrollador;
    Encuentros encuentros;
    Rng rng;
    DatosIntro intro;
    int cursorPrincipal;
    EstadoMundoEventos eventos;
    DatosEncuentro encuentro;
    DatosCombate combate;
    int cursorTienda;
    PestanaMenu pestanaMenu;
    int cursorMenu;
    int slotOrigenSwap;
    int criaturaMejora;
    bool devEligiendoCriatura;
    bool salirSolicitado;
} EstadoJuego;

typedef enum PanelUiTipo {
    UI_PANEL_BANNER = 0,
    UI_PANEL_PAPEL,
    UI_PANEL_PAPEL_ESP,
    UI_PANEL_MADERA,
    UI_BOTON_AZUL,
    UI_BOTON_AZUL_SEL,
    UI_BOTON_ROJO,
    UI_BOTON_ROJO_SEL
} PanelUiTipo;

typedef enum TexturaEdificioIdx {
    EDIF_TEX_GREMIO = 0,
    EDIF_TEX_TIENDA,
    EDIF_TEX_POSADA,
    EDIF_TEX_CASA,
    EDIF_TEX_CABANA_INV,
    EDIF_TEX_CASA_OESTE,
    EDIF_TEX_CASA_ESTE,
    TOTAL_TEXTURAS_EDIFICIOS
} TexturaEdificioIdx;

typedef enum TexturaTerrenoIdx {
    TERR_TEX_ARBOL1 = 0,
    TERR_TEX_ARBOL2,
    TERR_TEX_ARBUSTO,
    TERR_TEX_ROCA,
    TERR_TEX_TILEMAP,
    TOTAL_TEXTURAS_TERRENO
} TexturaTerrenoIdx;

typedef enum TexturaEntornoIdx {
    TEX_ENT_PROPS = 0,
    TEX_ENT_PLANT,
    TEX_ENT_STRUCT,
    TEX_ENT_GRASS,
    TEX_ENT_STONE,
    TEX_ENT_WALL,
    TOTAL_TEXTURAS_ENTORNO
} TexturaEntornoIdx;

typedef enum DireccionSpriteJugador {
    SPRITE_DIR_FRENTE = 0,
    SPRITE_DIR_ATRAS,
    SPRITE_DIR_IZQUIERDA,
    SPRITE_DIR_DERECHA
} DireccionSpriteJugador;

typedef enum IndiceSpriteNpc {
    NPC_TEX_AVENTURERO = 0,
    NPC_TEX_GREMIO,
    NPC_TEX_GUARDIA,
    NPC_TEX_INVESTIGADOR,
    NPC_TEX_MENSAJERO,
    NPC_TEX_POSADA,
    NPC_TEX_TENDERO,
    TOTAL_SPRITES_NPC
} IndiceSpriteNpc;

void CargarRecursosJuego(const char *carpetaAssets);
void DescargarRecursosJuego(void);
Texture2D ObtenerTexturaJugador(int dir);
Texture2D ObtenerTexturaNpc(int idx);
Texture2D ObtenerTexturaEntorno(int idx);
Texture2D ObtenerTexturaEdificio(int idx);
Texture2D ObtenerTexturaTerreno(int idx);
Texture2D ObtenerTexturaCriatura(int especie);
void DibujarCriaturaTextura(int especie, int variante, Rectangle rect, bool voltearX, Color tint);
void DibujarPanelUI(int tipo, Rectangle rect, float borde, Color tint);
void DibujarCintaUI(int filaColor, Rectangle rect, Color tint);
void DibujarBarraUI(Rectangle rect, float fraccion, Color colorRelleno);

void DibujarJugadorTextura(Rectangle jugadorRect, Color tint);
void DibujarNpcsDeZona(const NodoMapa *nodo, bool verHitbox);

void CambiarEstadoJuego(EstadoJuego *j, EstadoPartida nuevo);
void CambiarZonaJuego(EstadoJuego *j, const NodoMapa **nodo, int zonaDestino, Vector2 spawnPos);
void TeletransportarACasaJuego(EstadoJuego *j, const NodoMapa **nodo);
void AbrirConfirmacionCuracionJuego(EstadoJuego *j, const char *mensaje);
bool GuardarEstadoJuego(EstadoJuego *j);
bool CargarEstadoJuego(EstadoJuego *j, int screenWidth, int screenHeight);
void NuevaPartidaJuego(EstadoJuego *j, int screenWidth, int screenHeight, bool mostrarIntro);
void UsarPocionEnMenuJuego(EstadoJuego *j);
void ComprarArticuloTiendaJuego(EstadoJuego *j, int idx);
void IniciarEncuentroJuego(EstadoJuego *j, const NodoMapa *nodo, int especie, int variante);
int BuscarCriaturaActivaConHp(const Coleccion *col);
void IniciarCombateDirectoJuego(EstadoJuego *j, Criatura rival);
void IniciarCombateDesdeEncuentroJuego(EstadoJuego *j);
void EjecutarTurnoEnemigoJuego(EstadoJuego *j);
void ConfirmarCambioCriaturaCombateJuego(EstadoJuego *j, int slot);
void EjecutarTurnoCombateJuego(EstadoJuego *j, const NodoMapa **nodo, int accion);
void IntentarCapturarSalvajeJuego(EstadoJuego *j);
void ActualizarEstadoJuego(EstadoJuego *j, const NodoMapa **nodo, int screenWidth, int screenHeight, float dt, const NpcMundo **npcCercano, int *zonaColision, bool *mostrarInteraccion);

#endif