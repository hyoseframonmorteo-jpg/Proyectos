#include "Sistemas.h"
#include "IntroMenu.h"
#include "villano_raylib/rostro.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <time.h>

const Vector2 INICIO_JUGADOR = { 1000.0f, 150.0f };

const char *ACCIONES_COMBATE[NUM_ACCIONES_COMBATE] = {
    "Atacar",
    "Usar Pocion (+20 HP)",
    "Cambiar Criatura",
    "Lanzar Pergamino",
    "Huir"
};

typedef enum TexturaUiIdx {
    UI_TEX_BANNER = 0,
    UI_TEX_PAPEL,
    UI_TEX_PAPEL_ESP,
    UI_TEX_MADERA,
    UI_TEX_BOTON_AZUL,
    UI_TEX_BOTON_AZUL_SEL,
    UI_TEX_BOTON_ROJO,
    UI_TEX_BOTON_ROJO_SEL,
    UI_TEX_BARRA_BASE,
    UI_TEX_BARRA_LLENO,
    UI_TEX_CINTAS,
    TOTAL_TEXTURAS_UI
} TexturaUiIdx;

DireccionSpriteJugador g_dirJugador = SPRITE_DIR_FRENTE;
Texture2D g_texturasJugador[4] = { 0 };
bool g_texturasJugadorCargadas = false;

Texture2D g_texturasNpc[TOTAL_SPRITES_NPC] = { 0 };
bool g_texturasNpcCargadas = false;

Texture2D g_texturasEntorno[TOTAL_TEXTURAS_ENTORNO] = { 0 };
bool g_texturasEntornoCargadas = false;

Texture2D g_texturasEdificios[TOTAL_TEXTURAS_EDIFICIOS] = { 0 };
Rectangle g_recorteEdificios[TOTAL_TEXTURAS_EDIFICIOS] = { 0 };
bool g_texturasEdificiosCargadas = false;

Texture2D g_texturasTerreno[TOTAL_TEXTURAS_TERRENO] = { 0 };
bool g_texturasTerrenoCargadas = false;

Texture2D g_texturasUi[TOTAL_TEXTURAS_UI] = { 0 };
bool g_texturasUiCargadas = false;

Texture2D g_texturasCriaturas[TOTAL_ESPECIES] = { 0 };
bool g_texturasCriaturasCargadas = false;

bool g_capturaExitosaEnEncuentro = false;

typedef struct PanelSlice9 {
    int texIdx;
    int x[6];
    int y[6];
    float borde;
} PanelSlice9;

typedef struct PalabraSpriteNpc {
    const char *clave;
    IndiceSpriteNpc indice;
} PalabraSpriteNpc;

/* Busca si sub aparece dentro de texto ignorando mayusculas y minusculas. */
bool ContieneSubcadenaMinuscula(const char *texto, const char *sub)
{
    if (texto == NULL || sub == NULL || sub[0] == '\0')
    {
        return false;
    }

    size_t lenTexto = strlen(texto);
    size_t lenSub = strlen(sub);
    if (lenSub > lenTexto)
    {
        return false;
    }

    for (size_t i = 0; i <= lenTexto - lenSub; i++)
    {
        bool coincide = true;
        for (size_t j = 0; j < lenSub; j++)
        {
            unsigned char c1 = (unsigned char)tolower((unsigned char)texto[i + j]);
            unsigned char c2 = (unsigned char)tolower((unsigned char)sub[j]);
            if (c1 != c2)
            {
                coincide = false;
                break;
            }
        }
        if (coincide)
        {
            return true;
        }
    }

    return false;
}

/* Verifica si texto contiene cualquiera de las palabras clave del arreglo. */
bool ContieneAlgunaSubcadena(const char *texto, const char **claves, int total)
{
    for (int i = 0; i < total; i++)
    {
        if (ContieneSubcadenaMinuscula(texto, claves[i]))
        {
            return true;
        }
    }
    return false;
}

/* Asigna el indice de sprite adecuado segun el rol o el nombre del NPC. */
IndiceSpriteNpc ResolverIndiceSpriteNpc(const NpcMundo *npc)
{
    if (npc == NULL)
    {
        return NPC_TEX_AVENTURERO;
    }

    if (npc->rol == NPC_GREMIO_EVENTO) return NPC_TEX_GREMIO;
    if (npc->rol == NPC_TIENDA) return NPC_TEX_TENDERO;
    if (npc->rol == NPC_POSADA_CURAR) return NPC_TEX_POSADA;

    PalabraSpriteNpc tablaPalabras[] = {
        { "guardia",      NPC_TEX_GUARDIA },
        { "mensajero",    NPC_TEX_MENSAJERO },
        { "investigador", NPC_TEX_INVESTIGADOR },
        { "gremio",       NPC_TEX_GREMIO },
        { "tienda",       NPC_TEX_TENDERO },
        { "tendero",      NPC_TEX_TENDERO },
        { "posada",       NPC_TEX_POSADA },
        { "posadero",     NPC_TEX_POSADA }
    };
    int totalPalabras = (int)(sizeof(tablaPalabras) / sizeof(tablaPalabras[0]));

    for (int i = 0; i < totalPalabras; i++)
    {
        if (ContieneSubcadenaMinuscula(npc->nombre, tablaPalabras[i].clave))
        {
            return tablaPalabras[i].indice;
        }
    }

    return NPC_TEX_AVENTURERO;
}

/* Carga el sprite de un NPC y vuelve transparente el fondo blanco puro. */
Texture2D CargarTexturaNpcLimpia(const char *ruta)
{
    Image img = LoadImage(ruta);
    if (img.data == NULL)
    {
        return (Texture2D){ 0 };
    }

    /* Si la esquina superior izquierda es blanco puro, vuelve transparente ese fondo */
    Color esquina = GetImageColor(img, 0, 0);
    if (esquina.a > 0 && esquina.r >= 250 && esquina.g >= 250 && esquina.b >= 250)
    {
        ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        Color *pixeles = (Color *)img.data;
        int totalPixeles = img.width * img.height;
        for (int i = 0; i < totalPixeles; i++)
        {
            if (pixeles[i].r >= 245 && pixeles[i].g >= 245 && pixeles[i].b >= 245)
            {
                pixeles[i].a = 0;
            }
        }
    }

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    return tex;
}

/* Obtiene el rectangulo minimo visible de una imagen descartando margenes transparentes. */
Rectangle CalcularRecorteOpacoImagen(Image img)
{
    int minX = img.width;
    int minY = img.height;
    int maxX = -1;
    int maxY = -1;
    Color *pix = LoadImageColors(img);
    if (pix != NULL)
    {
        for (int y = 0; y < img.height; y++)
        {
            for (int x = 0; x < img.width; x++)
            {
                if (pix[y * img.width + x].a > 10)
                {
                    if (x < minX) minX = x;
                    if (x > maxX) maxX = x;
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                }
            }
        }
        UnloadImageColors(pix);
    }

    if (maxX < minX || maxY < minY)
    {
        return (Rectangle){ 0.0f, 0.0f, (float)img.width, (float)img.height };
    }

    return (Rectangle){
        (float)minX,
        (float)minY,
        (float)(maxX - minX + 1),
        (float)(maxY - minY + 1)
    };
}

/* Busca un archivo dentro de la ruta indicada o en rutas relativas de respaldo. */
bool BuscarRutaAsset(const char *carpetaBase, const char *carpetaSub, const char *archivo, char *rutaSalida, int tamRuta)
{
    const char *prefijos[3] = { "assets/", "../assets/", "../../assets/" };

    for (int i = 0; i < 4; i++)
    {
        if (i == 0)
        {
            if (carpetaBase == NULL || carpetaBase[0] == '\0')
            {
                continue;
            }
            snprintf(rutaSalida, tamRuta, "%s%s/%s", carpetaBase, carpetaSub, archivo);
        }
        else
        {
            snprintf(rutaSalida, tamRuta, "%s%s/%s", prefijos[i - 1], carpetaSub, archivo);
        }

        if (FileExists(rutaSalida))
        {
            return true;
        }
    }

    return false;
}

/* Carga una textura desde assets aplicando filtro puntual para pixel art. */
Texture2D CargarTexturaConRutas(const char *carpetaBase, const char *carpetaSub, const char *archivo, bool limpiarFondo)
{
    char ruta[300];
    if (BuscarRutaAsset(carpetaBase, carpetaSub, archivo, ruta, (int)sizeof(ruta)))
    {
        Texture2D tex = limpiarFondo ? CargarTexturaNpcLimpia(ruta) : LoadTexture(ruta);
        if (tex.id != 0)
        {
            SetTextureFilter(tex, TEXTURE_FILTER_POINT);
            return tex;
        }
    }

    return (Texture2D){ 0 };
}

/* Carga la textura de un edificio y guarda su recorte visible sin transparencia. */
Texture2D CargarEdificioConRecorte(const char *carpetaBase, const char *carpetaSub, const char *archivo, Rectangle *recorteOut)
{
    char ruta[300];
    if (recorteOut != NULL)
    {
        *recorteOut = (Rectangle){ 0 };
    }

    if (!BuscarRutaAsset(carpetaBase, carpetaSub, archivo, ruta, (int)sizeof(ruta)))
    {
        return (Texture2D){ 0 };
    }

    Image img = LoadImage(ruta);
    if (img.data == NULL)
    {
        return (Texture2D){ 0 };
    }

    if (recorteOut != NULL)
    {
        *recorteOut = CalcularRecorteOpacoImagen(img);
    }

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    if (tex.id != 0)
    {
        SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    }
    return tex;
}

/* Carga un bloque completo de texturas si aun no ha sido inicializado. */
void CargarArregloTexturas(
    Texture2D *texturas,
    int total,
    bool *cargadas,
    const char *carpetaBase,
    const char *carpetaSub,
    const char **archivos,
    bool limpiarFondo
)
{
    if (*cargadas)
    {
        return;
    }

    for (int i = 0; i < total; i++)
    {
        texturas[i] = CargarTexturaConRutas(carpetaBase, carpetaSub, archivos[i], limpiarFondo);
    }

    *cargadas = true;
}

/* Descarga todas las texturas de un arreglo y reinicia su bandera de carga. */
void DescargarArregloTexturas(Texture2D *texturas, int total, bool *cargadas)
{
    if (!(*cargadas))
    {
        return;
    }

    for (int i = 0; i < total; i++)
    {
        if (texturas[i].id != 0)
        {
            UnloadTexture(texturas[i]);
            texturas[i] = (Texture2D){ 0 };
        }
    }

    *cargadas = false;
}

/* Carga al inicio todos los sprites, tilesets, criaturas y elementos de interfaz. */
void CargarRecursosJuego(const char *carpetaAssets)
{
    const char *archJugador[4] = {
        "MC_frente.png",
        "MC_atras.png",
        "MC_izquierda.png",
        "MC_derecha.png"
    };
    const char *archNpcs[TOTAL_SPRITES_NPC] = {
        "NPC_aventurero.png",
        "NPC_gremio.png",
        "NPC_guardia.png",
        "NPC_investigador.png",
        "NPC_mensajero.png",
        "NPC_posada.png",
        "NPC_tendero.png"
    };
    const char *archEntorno[TOTAL_TEXTURAS_ENTORNO] = {
        "Extra/TX Props with Shadow.png",
        "Extra/TX Plant with Shadow.png",
        "TX Struct.png",
        "TX Tileset Grass.png",
        "TX Tileset Stone Ground.png",
        "TX Tileset Wall.png"
    };
    const char *archEdificiosCiudad[4] = {
        "gremio.png",
        "tienda.png",
        "posada.png",
        "casa.png"
    };
    const char *archEdificiosPueblo[3] = {
        "Black Buildings/House1.png",
        "Blue Buildings/House3.png",
        "Red Buildings/House3.png"
    };
    const char *archTerreno[TOTAL_TEXTURAS_TERRENO] = {
        "Resources/Wood/Trees/Tree1.png",
        "Resources/Wood/Trees/Tree2.png",
        "Decorations/Bushes/Bushe1.png",
        "Decorations/Rocks/Rock1.png",
        "Tileset/Tilemap_color1.png"
    };
    const char *archCriaturas[TOTAL_ESPECIES] = {
        "slime.png",
        "goblin.png",
        "hada.png",
        "golem.png",
        "wyvern.png",
        "grifo.png",
        "yeti.png",
        "sabueso.png",
        "fenix.png",
        "dragon.png"
    };
    const char *archUi[TOTAL_TEXTURAS_UI] = {
        "UI Elements/Banners/Banner.png",
        "UI Elements/Papers/RegularPaper.png",
        "UI Elements/Papers/SpecialPaper.png",
        "UI Elements/Wood Table/WoodTable.png",
        "UI Elements/Buttons/BigBlueButton_Regular.png",
        "UI Elements/Buttons/BigBlueButton_Pressed.png",
        "UI Elements/Buttons/BigRedButton_Regular.png",
        "UI Elements/Buttons/BigRedButton_Pressed.png",
        "UI Elements/Bars/BigBar_Base.png",
        "UI Elements/Bars/BigBar_Fill.png",
        "UI Elements/Ribbons/SmallRibbons.png"
    };

    CargarArregloTexturas(g_texturasJugador, 4, &g_texturasJugadorCargadas, carpetaAssets, "jugador", archJugador, false);
    g_dirJugador = SPRITE_DIR_FRENTE;
    CargarArregloTexturas(g_texturasNpc, TOTAL_SPRITES_NPC, &g_texturasNpcCargadas, carpetaAssets, "npcs", archNpcs, true);
    CargarArregloTexturas(g_texturasEntorno, TOTAL_TEXTURAS_ENTORNO, &g_texturasEntornoCargadas, carpetaAssets, "Texture", archEntorno, false);
    if (!g_texturasEdificiosCargadas)
    {
        for (int i = 0; i < 4; i++)
        {
            g_texturasEdificios[i] = CargarEdificioConRecorte(carpetaAssets, "edificios_ciudad", archEdificiosCiudad[i], &g_recorteEdificios[i]);
        }
        for (int i = 0; i < 3; i++)
        {
            g_texturasEdificios[4 + i] = CargarEdificioConRecorte(carpetaAssets, "Buildings", archEdificiosPueblo[i], &g_recorteEdificios[4 + i]);
        }
        g_texturasEdificiosCargadas = true;
    }
    CargarArregloTexturas(g_texturasTerreno, TOTAL_TEXTURAS_TERRENO, &g_texturasTerrenoCargadas, carpetaAssets, "Terrain", archTerreno, false);
    CargarArregloTexturas(g_texturasCriaturas, TOTAL_ESPECIES, &g_texturasCriaturasCargadas, carpetaAssets, "criaturas", archCriaturas, false);
    CargarArregloTexturas(g_texturasUi, TOTAL_TEXTURAS_UI, &g_texturasUiCargadas, carpetaAssets, "UI Elements", archUi, false);
}

/* Libera de la GPU todas las texturas cargadas para el juego. */
void DescargarRecursosJuego(void)
{
    DescargarArregloTexturas(g_texturasJugador, 4, &g_texturasJugadorCargadas);
    DescargarArregloTexturas(g_texturasNpc, TOTAL_SPRITES_NPC, &g_texturasNpcCargadas);
    DescargarArregloTexturas(g_texturasEntorno, TOTAL_TEXTURAS_ENTORNO, &g_texturasEntornoCargadas);
    DescargarArregloTexturas(g_texturasEdificios, TOTAL_TEXTURAS_EDIFICIOS, &g_texturasEdificiosCargadas);
    DescargarArregloTexturas(g_texturasTerreno, TOTAL_TEXTURAS_TERRENO, &g_texturasTerrenoCargadas);
    DescargarArregloTexturas(g_texturasCriaturas, TOTAL_ESPECIES, &g_texturasCriaturasCargadas);
    DescargarArregloTexturas(g_texturasUi, TOTAL_TEXTURAS_UI, &g_texturasUiCargadas);
}

/* Devuelve una textura de un arreglo validando que el indice sea correcto. */
Texture2D ObtenerTexturaDeArreglo(Texture2D *lista, int total, int idx)
{
    if (lista == NULL || idx < 0 || idx >= total)
    {
        return (Texture2D){ 0 };
    }
    return lista[idx];
}

/* Devuelve el sprite del jugador para una direccion dada. */
Texture2D ObtenerTexturaJugador(int dir)
{
    return ObtenerTexturaDeArreglo(g_texturasJugador, 4, dir);
}

/* Devuelve el sprite del NPC correspondiente al indice indicado. */
Texture2D ObtenerTexturaNpc(int idx)
{
    return ObtenerTexturaDeArreglo(g_texturasNpc, TOTAL_SPRITES_NPC, idx);
}

/* Devuelve una textura de utileria o suelo del entorno. */
Texture2D ObtenerTexturaEntorno(int idx)
{
    return ObtenerTexturaDeArreglo(g_texturasEntorno, TOTAL_TEXTURAS_ENTORNO, idx);
}

/* Devuelve la textura de edificio correspondiente al indice indicado. */
Texture2D ObtenerTexturaEdificio(int idx)
{
    return ObtenerTexturaDeArreglo(g_texturasEdificios, TOTAL_TEXTURAS_EDIFICIOS, idx);
}

/* Devuelve una textura de terreno natural (arboles, arbustos o roca). */
Texture2D ObtenerTexturaTerreno(int idx)
{
    return ObtenerTexturaDeArreglo(g_texturasTerreno, TOTAL_TEXTURAS_TERRENO, idx);
}

/* Devuelve el sprite correspondiente a una especie de criatura. */
Texture2D ObtenerTexturaCriatura(int especie)
{
    return ObtenerTexturaDeArreglo(g_texturasCriaturas, TOTAL_ESPECIES, especie);
}

/* Dibuja la criatura ajustada a rect y con aura inferior si es variante especial. */
void DibujarCriaturaTextura(int especie, int variante, Rectangle rect, bool voltearX, Color tint)
{
    Texture2D tex = ObtenerTexturaCriatura(especie);
    if (tex.id == 0 || tex.width <= 0 || tex.height <= 0)
    {
        DrawRectangleRec(rect, GRAY);
        return;
    }

    float altoSrc = (especie == ESPECIE_DRAGON && tex.height > 1) ? (float)(tex.height - 1) : (float)tex.height;
    float aspect = (float)tex.width / altoSrc;
    float anchoDest = rect.width;
    float altoDest = anchoDest / aspect;
    if (altoDest > rect.height)
    {
        altoDest = rect.height;
        anchoDest = altoDest * aspect;
    }

    Rectangle src = { 0.0f, 0.0f, voltearX ? -(float)tex.width : (float)tex.width, altoSrc };
    Rectangle dst = {
        rect.x + (rect.width - anchoDest) * 0.5f,
        rect.y + rect.height - altoDest,
        anchoDest,
        altoDest
    };

    if (variante > 0)
    {
        Color aura = (variante == 1) ? SKYBLUE : ((variante == 2) ? YELLOW : RED);
        DrawEllipse((int)(dst.x + dst.width * 0.5f), (int)(dst.y + dst.height - 4.0f), dst.width * 0.42f, 10.0f, Fade(aura, 0.55f));
    }
    DrawTexturePro(tex, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
}

/* Dibuja un panel o boton de interfaz usando 9-slice para conservar esquinas limpias. */
void DibujarPanelUI(int tipo, Rectangle rect, float borde, Color tint)
{
    PanelSlice9 tabla[8] = {
        { UI_TEX_BANNER,        { 28, 127, 192, 255, 320, 403 }, { 60, 127, 192, 255, 320, 430 }, 24.0f },
        { UI_TEX_PAPEL,         { 12,  63, 128, 191, 256, 307 }, { 20,  63, 128, 191, 256, 300 }, 16.0f },
        { UI_TEX_PAPEL_ESP,     {  9,  63, 128, 191, 256, 310 }, { 20,  63, 128, 191, 256, 298 }, 16.0f },
        { UI_TEX_MADERA,        { 44, 127, 192, 255, 320, 403 }, { 43, 127, 192, 255, 320, 422 }, 22.0f },
        { UI_TEX_BOTON_AZUL,    { 19,  63, 128, 191, 256, 300 }, { 17,  63, 128, 191, 256, 302 }, 14.0f },
        { UI_TEX_BOTON_AZUL_SEL,{ 19,  63, 128, 191, 256, 300 }, { 17,  63, 128, 191, 256, 302 }, 14.0f },
        { UI_TEX_BOTON_ROJO,    { 19,  63, 128, 191, 256, 300 }, { 17,  63, 128, 191, 256, 302 }, 14.0f },
        { UI_TEX_BOTON_ROJO_SEL,{ 19,  63, 128, 191, 256, 300 }, { 17,  63, 128, 191, 256, 302 }, 14.0f }
    };

    if (tipo < 0 || tipo >= 8)
    {
        return;
    }

    Texture2D tex = g_texturasUi[tabla[tipo].texIdx];
    if (tex.id == 0)
    {
        DrawRectangleRec(rect, (Color){ 28, 36, 50, 235 });
        DrawRectangleLinesEx(rect, 2.0f, GOLD);
        return;
    }

    float b = (borde > 0.0f) ? borde : tabla[tipo].borde;
    if (b * 2.0f > rect.width) b = rect.width * 0.45f;
    if (b * 2.0f > rect.height) b = rect.height * 0.45f;

    float dstX[4] = { rect.x, rect.x + b, rect.x + rect.width - b, rect.x + rect.width };
    float dstY[4] = { rect.y, rect.y + b, rect.y + rect.height - b, rect.y + rect.height };

    for (int fy = 0; fy < 3; fy++)
    {
        for (int cx = 0; cx < 3; cx++)
        {
            Rectangle src = {
                (float)tabla[tipo].x[cx * 2],
                (float)tabla[tipo].y[fy * 2],
                (float)(tabla[tipo].x[cx * 2 + 1] - tabla[tipo].x[cx * 2] + 1),
                (float)(tabla[tipo].y[fy * 2 + 1] - tabla[tipo].y[fy * 2] + 1)
            };
            Rectangle dst = {
                dstX[cx],
                dstY[fy],
                dstX[cx + 1] - dstX[cx],
                dstY[fy + 1] - dstY[fy]
            };
            DrawTexturePro(tex, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
        }
    }
}

/* Dibuja un liston o cinta horizontal de titulo en 3 segmentos. */
void DibujarCintaUI(int filaColor, Rectangle rect, Color tint)
{
    Texture2D tex = g_texturasUi[UI_TEX_CINTAS];
    if (tex.id == 0)
    {
        DrawRectangleRec(rect, (Color){ 48, 66, 94, 240 });
        return;
    }

    int filasY[5][2] = {
        {   4,  63 },
        { 132, 191 },
        { 260, 319 },
        { 388, 447 },
        { 516, 575 }
    };
    if (filaColor < 0 || filaColor > 4) filaColor = 0;

    int xSeg[6] = { 2, 63, 128, 191, 256, 317 };
    float ala = rect.height * 0.95f;
    if (ala * 2.0f > rect.width) ala = rect.width * 0.4f;
    float dstX[4] = { rect.x, rect.x + ala, rect.x + rect.width - ala, rect.x + rect.width };

    for (int cx = 0; cx < 3; cx++)
    {
        Rectangle src = {
            (float)xSeg[cx * 2],
            (float)filasY[filaColor][0],
            (float)(xSeg[cx * 2 + 1] - xSeg[cx * 2] + 1),
            (float)(filasY[filaColor][1] - filasY[filaColor][0] + 1)
        };
        Rectangle dst = { dstX[cx], rect.y, dstX[cx + 1] - dstX[cx], rect.height };
        DrawTexturePro(tex, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
    }
}

/* Dibuja una barra de progreso (vida) con su fondo y relleno proporcional. */
void DibujarBarraUI(Rectangle rect, float fraccion, Color colorRelleno)
{
    if (fraccion < 0.0f) fraccion = 0.0f;
    if (fraccion > 1.0f) fraccion = 1.0f;

    Texture2D base = g_texturasUi[UI_TEX_BARRA_BASE];
    Texture2D fill = g_texturasUi[UI_TEX_BARRA_LLENO];

    if (base.id == 0 || fill.id == 0)
    {
        DrawRectangleRec(rect, DARKGRAY);
        DrawRectangle((int)rect.x, (int)rect.y, (int)(rect.width * fraccion), (int)rect.height, colorRelleno);
        return;
    }

    int xSeg[6] = { 40, 63, 128, 191, 256, 279 };
    float tapa = rect.height * 0.55f;
    if (tapa * 2.0f > rect.width) tapa = rect.width * 0.4f;
    float dstX[4] = { rect.x, rect.x + tapa, rect.x + rect.width - tapa, rect.x + rect.width };

    for (int cx = 0; cx < 3; cx++)
    {
        Rectangle src = { (float)xSeg[cx * 2], 9.0f, (float)(xSeg[cx * 2 + 1] - xSeg[cx * 2] + 1), 51.0f };
        Rectangle dst = { dstX[cx], rect.y, dstX[cx + 1] - dstX[cx], rect.height };
        DrawTexturePro(base, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }

    if (fraccion > 0.0f)
    {
        float padX = rect.height * 0.25f;
        float padY = rect.height * 0.22f;
        float anchoUtil = rect.width - padX * 2.0f;
        if (anchoUtil > 2.0f)
        {
            Rectangle srcFill = { 0.0f, 20.0f, 64.0f, 24.0f };
            Rectangle dstFill = { rect.x + padX, rect.y + padY, anchoUtil * fraccion, rect.height - padY * 2.0f };
            DrawTexturePro(fill, srcFill, dstFill, (Vector2){ 0.0f, 0.0f }, 0.0f, colorRelleno);
        }
    }
}

/* Dibuja un sprite alineado a la base de rectBase conservando su proporcion. */
Rectangle DibujarTexturaAjustada(Texture2D tex, Rectangle rectBase, Color tint)
{
    if (tex.id == 0 || tex.width <= 0 || tex.height <= 0)
    {
        return (Rectangle){ 0 };
    }

    float escala = rectBase.width / (float)tex.width;
    float anchoDestino = rectBase.width;
    float altoDestino = (float)tex.height * escala;

    Rectangle origen = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
    Rectangle destino = {
        rectBase.x,
        rectBase.y + rectBase.height - altoDestino,
        anchoDestino,
        altoDestino
    };

    DrawTexturePro(tex, origen, destino, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
    return destino;
}

/* Dibuja los NPCs de una zona, el modelo 3D del villano, el dragon jefe y sus nombres. */
void DibujarNpcsDeZona(const NodoMapa *nodo, bool verHitbox)
{
    if (nodo == NULL || nodo->npcs == NULL)
    {
        return;
    }

    for (int i = 0; i < nodo->numNpcs; i++)
    {
        const NpcMundo *npc = &nodo->npcs[i];
        bool esVillano = (npc->nombre != NULL && strcmp(npc->nombre, "El Villano") == 0);
        Rectangle destino = { 0 };

        if (esVillano)
        {
            destino = DibujarVillanoEnMapa(npc->rect);
        }
        else if (npc->rol == NPC_JEFE && ObtenerTexturaCriatura(ESPECIE_DRAGON).id != 0)
        {
            Texture2D texDragon = ObtenerTexturaCriatura(ESPECIE_DRAGON);
            float alto = 112.0f;
            float ancho = alto * ((float)texDragon.width / (float)texDragon.height);
            DrawEllipse((int)(npc->rect.x + npc->rect.width * 0.5f), (int)(npc->rect.y + npc->rect.height - 4.0f), ancho * 0.42f, 14.0f, Fade(BLACK, 0.38f));
            destino = (Rectangle){
                npc->rect.x + (npc->rect.width - ancho) * 0.5f,
                npc->rect.y + npc->rect.height - alto,
                ancho,
                alto
            };
            DibujarCriaturaTextura(ESPECIE_DRAGON, 0, destino, false, WHITE);
        }
        else if (g_texturasNpcCargadas)
        {
            destino = DibujarTexturaAjustada(g_texturasNpc[ResolverIndiceSpriteNpc(npc)], npc->rect, WHITE);
        }

        if (verHitbox)
        {
            DrawRectangleLinesEx(npc->rect, 2, YELLOW);
        }

        if (npc->nombre != NULL)
        {
            int anchoTexto = MeasureText(npc->nombre, 18);
            int xTexto = (int)(npc->rect.x + (npc->rect.width - (float)anchoTexto) * 0.5f);
            float techoSprite = (destino.height > 0.0f) ? destino.y : npc->rect.y;
            int yTexto = (int)techoSprite - 22;
            DrawText(npc->nombre, xTexto, yTexto, 18, DARKBLUE);
        }
    }
}

/* Indica si el jugador presiono alguna tecla de confirmacion (C, ENTER o ESPACIO). */
bool TeclaConfirmarPulsada(void)
{
    return IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);
}

/* Compara dos colores RGBA componente por componente. */
bool ColorIgual(Color a, Color b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

/* Rellena un area rectangular repitiendo un mosaico de textura sin deformarlo. */
void DibujarTexturaRepetida(Texture2D tex, Rectangle origen, Rectangle area, float escala, Color tint)
{
    if (tex.id == 0 || origen.width <= 0.0f || origen.height <= 0.0f || escala <= 0.0f)
    {
        return;
    }

    float pasoW = origen.width * escala;
    float pasoH = origen.height * escala;

    for (float y = area.y; y < area.y + area.height; y += pasoH)
    {
        float altoRest = (area.y + area.height) - y;
        float drawH = (altoRest < pasoH) ? altoRest : pasoH;
        float srcH = origen.height * (drawH / pasoH);

        for (float x = area.x; x < area.x + area.width; x += pasoW)
        {
            float anchoRest = (area.x + area.width) - x;
            float drawW = (anchoRest < pasoW) ? anchoRest : pasoW;
            float srcW = origen.width * (drawW / pasoW);

            Rectangle src = { origen.x, origen.y, srcW, srcH };
            Rectangle dst = { x, y, drawW, drawH };
            DrawTexturePro(tex, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
        }
    }
}

/* Dibuja un objeto centrado horizontalmente y apoyado en la base de rect. */
void DibujarPropCentrado(Texture2D tex, Rectangle origen, Rectangle rect, float anchoDest, float altoDest, Color tint)
{
    Rectangle dst = {
        rect.x + (rect.width - anchoDest) * 0.5f,
        rect.y + rect.height - altoDest,
        anchoDest,
        altoDest
    };
    DrawTexturePro(tex, origen, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
}

/* Dibuja el edificio escalado por su recorte visible para ajustarse a su hitbox. */
void DibujarEdificioConTextura(int idxEdificio, Rectangle rectBase)
{
    if (idxEdificio < 0 || idxEdificio >= TOTAL_TEXTURAS_EDIFICIOS)
    {
        DrawRectangleRec(rectBase, BROWN);
        return;
    }

    Texture2D tex = g_texturasEdificios[idxEdificio];
    if (tex.id == 0 || tex.width <= 0 || tex.height <= 0)
    {
        DrawRectangleRec(rectBase, BROWN);
        return;
    }

    Rectangle origen = g_recorteEdificios[idxEdificio];
    if (origen.width <= 0.0f || origen.height <= 0.0f)
    {
        origen = (Rectangle){ 0.0f, 0.0f, (float)tex.width, (float)tex.height };
    }

    /* Escala uniforme usando solo el recorte visible (sin margenes transparentes) */
    float escala = rectBase.width / origen.width;
    float anchoDest = rectBase.width;
    float altoDest = origen.height * escala;
    if (idxEdificio >= 4 && altoDest > rectBase.height * 1.25f)
    {
        altoDest = rectBase.height * 1.25f;
        anchoDest = altoDest * (origen.width / origen.height);
    }

    DrawEllipse((int)(rectBase.x + rectBase.width * 0.5f), (int)(rectBase.y + rectBase.height - 6.0f), anchoDest * 0.46f, 14.0f, Fade(BLACK, 0.25f));
    DibujarPropCentrado(tex, origen, rectBase, anchoDest, altoDest, WHITE);
}

/* Dibuja uno o dos arboles dentro del area de una zona boscosa. */
void DibujarGrupoArboles(Rectangle rect, Color tint)
{
    Texture2D texA = g_texturasTerreno[TERR_TEX_ARBOL1];
    Texture2D texB = g_texturasTerreno[TERR_TEX_ARBOL2];
    if (texA.id == 0)
    {
        texA = g_texturasEntorno[TEX_ENT_PLANT];
    }
    if (texB.id == 0)
    {
        texB = texA;
    }

    Rectangle srcA = (g_texturasTerreno[TERR_TEX_ARBOL1].id != 0) ? (Rectangle){ 0, 0, 192, 256 } : (Rectangle){ 24, 14, 113, 139 };
    Rectangle srcB = (g_texturasTerreno[TERR_TEX_ARBOL2].id != 0) ? (Rectangle){ 0, 0, 192, 256 } : (Rectangle){ 161, 17, 95, 136 };

    if (rect.width >= 150.0f)
    {
        float altoArbol = rect.height * 1.35f;
        if (altoArbol < 130.0f) altoArbol = 130.0f;
        float anchoA = altoArbol * (srcA.width / srcA.height);
        float anchoB = altoArbol * (srcB.width / srcB.height);

        Rectangle mitadIzq = { rect.x, rect.y, rect.width * 0.52f, rect.height };
        Rectangle mitadDer = { rect.x + rect.width * 0.48f, rect.y, rect.width * 0.52f, rect.height };
        DibujarPropCentrado(texA, srcA, mitadIzq, anchoA, altoArbol, tint);
        DibujarPropCentrado(texB, srcB, mitadDer, anchoB, altoArbol, tint);
    }
    else
    {
        float altoArbol = rect.height * 1.25f;
        float anchoArbol = altoArbol * (srcA.width / srcA.height);
        DibujarPropCentrado(texA, srcA, rect, anchoArbol, altoArbol, tint);
    }
}

/* Dibuja una hilera horizontal o vertical de arbustos dentro de rect. */
void DibujarGrupoArbustos(Rectangle rect, Color tint)
{
    Texture2D tex = g_texturasTerreno[TERR_TEX_ARBUSTO];
    Rectangle arbusto = { 0, 0, 128, 128 };
    if (tex.id == 0)
    {
        tex = g_texturasEntorno[TEX_ENT_PLANT];
        arbusto = (Rectangle){ 156, 190, 41, 33 };
    }

    if (rect.width >= rect.height)
    {
        int cantidad = (int)(rect.width / 46.0f);
        if (cantidad < 1) cantidad = 1;
        float anchoUno = rect.width / (float)cantidad;
        for (int i = 0; i < cantidad; i++)
        {
            Rectangle dst = { rect.x + i * anchoUno, rect.y - 6.0f, anchoUno, rect.height + 10.0f };
            DrawTexturePro(tex, arbusto, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
        }
    }
    else
    {
        int cantidad = (int)(rect.height / 42.0f);
        if (cantidad < 1) cantidad = 1;
        float altoUno = rect.height / (float)cantidad;
        for (int i = 0; i < cantidad; i++)
        {
            Rectangle dst = { rect.x - 4.0f, rect.y + i * altoUno, rect.width + 8.0f, altoUno };
            DrawTexturePro(tex, arbusto, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
        }
    }
}

/* Dibuja el suelo con textura de la zona segun su nombre; devuelve false si usa rejilla. */
bool DibujarSueloZonaTextura(const NodoMapa *nodo)
{
    if (!g_texturasEntornoCargadas || nodo == NULL || nodo->nombre == NULL)
    {
        return false;
    }

    typedef struct SueloZona {
        const char *clave;
        int texIdx;
        Rectangle origen;
        Color tinte;
    } SueloZona;

    SueloZona tabla[6] = {
        { "zona norte",               TEX_ENT_GRASS, {   0, 0, 128, 128 }, WHITE },
        { "intermedia investigador",  TEX_ENT_GRASS, {   0, 0, 128, 128 }, { 200, 230, 190, 255 } },
        { "pueblo del investigador",  TEX_ENT_GRASS, { 128, 0, 128, 128 }, { 230, 240, 205, 255 } },
        { "cueva del jefe",           TEX_ENT_STONE, { 160, 0,  96,  96 }, { 105,  95, 118, 255 } },
        { "intermedia jefe",          TEX_ENT_STONE, { 160, 0,  96,  96 }, { 165, 100,  92, 255 } },
        { "zona este",                TEX_ENT_STONE, { 160, 0,  96,  96 }, { 200, 200, 205, 255 } }
    };

    Rectangle area = { 0.0f, 0.0f, (float)nodo->ancho, (float)nodo->alto };
    for (int i = 0; i < 6; i++)
    {
        if (ContieneSubcadenaMinuscula(nodo->nombre, tabla[i].clave))
        {
            DibujarTexturaRepetida(g_texturasEntorno[tabla[i].texIdx], tabla[i].origen, area, 1.0f, tabla[i].tinte);
            return true;
        }
    }

    return false;
}

/* Dibuja el sprite de roca de terreno o su respaldo de props. */
void DibujarRocaEntorno(Rectangle r, Texture2D texProps)
{
    Texture2D texRoca = g_texturasTerreno[TERR_TEX_ROCA];
    if (texRoca.id != 0)
    {
        DibujarPropCentrado(texRoca, (Rectangle){ 0, 0, (float)texRoca.width, (float)texRoca.height }, r, r.width, r.height, WHITE);
    }
    else
    {
        DibujarPropCentrado(texProps, (Rectangle){ 3, 430, 60, 42 }, r, r.width, r.height, WHITE);
    }
}

/* Dibuja decoraciones, edificios y obstaculos del mapa usando los assets del entorno. */
bool DibujarElementoEntorno(const Edificio *el, bool esDecoracion)
{
    if (!g_texturasEntornoCargadas || el == NULL)
    {
        return false;
    }

    Texture2D texProps = g_texturasEntorno[TEX_ENT_PROPS];
    Texture2D texStruct = g_texturasEntorno[TEX_ENT_STRUCT];
    Texture2D texGrass = g_texturasEntorno[TEX_ENT_GRASS];
    Texture2D texStone = g_texturasEntorno[TEX_ENT_STONE];
    Texture2D texWall = g_texturasEntorno[TEX_ENT_WALL];
    Rectangle r = el->rect;
    const char *nom = el->nombre;

    if (esDecoracion)
    {
        const char *clavesCamino[4] = { "camino", "cruce", "ladrillo", "campo" };
        if (nom != NULL && ContieneAlgunaSubcadena(nom, clavesCamino, 4))
        {
            Color t = ColorIgual(el->color, (Color){ 245, 130, 35, 255 }) ? (Color){ 225, 190, 145, 255 } : WHITE;
            DibujarTexturaRepetida(texStone, (Rectangle){ 160, 0, 96, 96 }, r, 1.0f, t);
            return true;
        }
        if (ColorIgual(el->color, (Color){ 232, 220, 186, 255 }) ||
            ColorIgual(el->color, (Color){ 214, 178, 122, 255 }) ||
            ColorIgual(el->color, (Color){ 224, 210, 178, 255 }) ||
            ColorIgual(el->color, (Color){ 115, 105, 105, 255 }))
        {
            Color t = ColorIgual(el->color, (Color){ 214, 178, 122, 255 }) ? (Color){ 225, 195, 150, 255 } : (Color){ 245, 238, 220, 255 };
            DibujarTexturaRepetida(texStone, (Rectangle){ 160, 0, 96, 96 }, r, 1.0f, t);
            return true;
        }
        if (ColorIgual(el->color, (Color){ 170, 190, 120, 255 }) || ColorIgual(el->color, (Color){ 150, 170, 150, 255 }))
        {
            DibujarTexturaRepetida(texGrass, (Rectangle){ 128, 0, 128, 128 }, r, 1.0f, WHITE);
            return true;
        }
        if (ColorIgual(el->color, (Color){ 170, 205, 225, 255 }))
        {
            DibujarTexturaRepetida(texStone, (Rectangle){ 0, 0, 96, 96 }, r, 1.0f, (Color){ 190, 225, 245, 255 });
            return true;
        }
        if (ColorIgual(el->color, (Color){ 72, 62, 78, 255 }) || ColorIgual(el->color, (Color){ 88, 68, 96, 255 }))
        {
            DibujarTexturaRepetida(texStone, (Rectangle){ 0, 0, 96, 96 }, r, 1.0f, (Color){ 140, 120, 155, 255 });
            return true;
        }
        if (nom == NULL && ColorIgual(el->color, DARKBROWN) && r.width <= 30.0f && r.height <= 50.0f)
        {
            DibujarPropCentrado(texProps, (Rectangle){ 99, 160, 29, 32 }, r, 34.0f, 38.0f, WHITE);
            return true;
        }
        return false;
    }

    if (nom != NULL)
    {
        if (ContieneSubcadenaMinuscula(nom, "barril"))
        {
            DibujarPropCentrado(texProps, (Rectangle){ 162, 153, 31, 36 }, r, r.width, r.height * 1.1f, WHITE);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "roca"))
        {
            DibujarRocaEntorno(r, texProps);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "pilar"))
        {
            DibujarPropCentrado(texProps, (Rectangle){ 352, 174, 43, 77 }, r, 64.0f, 114.0f, WHITE);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "fuente"))
        {
            DrawTexturePro(texProps, (Rectangle){ 353, 269, 97, 72 }, r, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
            DrawCircle((int)(r.x + r.width * 0.5f), (int)(r.y + r.height * 0.48f), r.height * 0.16f, (Color){ 90, 185, 245, 230 });
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "escaleras"))
        {
            DibujarTexturaRepetida(texStruct, (Rectangle){ 32, 32, 64, 96 }, r, 1.4f, WHITE);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "arboleda"))
        {
            DibujarGrupoArboles(r, WHITE);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "silla"))
        {
            Rectangle orig = (r.height > r.width) ? (Rectangle){ 387, 2, 32, 61 } : (Rectangle){ 292, 19, 63, 41 };
            DibujarPropCentrado(texProps, orig, r, r.width, r.height, WHITE);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "mesa"))
        {
            DrawTexturePro(texProps, (Rectangle){ 288, 87, 67, 36 }, r, (Vector2){ 0.0f, 0.0f }, 0.0f, (Color){ 210, 170, 130, 255 });
            return true;
        }
        const char *clavesMueble[4] = { "mostrador", "barra", "estante", "mueble" };
        if (ContieneAlgunaSubcadena(nom, clavesMueble, 4))
        {
            DibujarTexturaRepetida(texStone, (Rectangle){ 0, 0, 96, 96 }, r, 1.0f, (Color){ 195, 145, 95, 255 });
            return true;
        }
        const char *clavesInterior[5] = { "muro", "mostrador", "mesa", "silla", "bloque" };
        if (g_texturasEdificiosCargadas && !ContieneAlgunaSubcadena(nom, clavesInterior, 5))
        {
            const char *clavesEdif[TOTAL_TEXTURAS_EDIFICIOS] = {
                "gremio",
                "tienda",
                "posada",
                "casa",
                "cabana investigador",
                "casa oeste",
                "casa este"
            };
            for (int i = TOTAL_TEXTURAS_EDIFICIOS - 1; i >= 0; i--)
            {
                if (ContieneSubcadenaMinuscula(nom, clavesEdif[i]) && g_texturasEdificios[i].id != 0)
                {
                    DibujarEdificioConTextura(i, r);
                    return true;
                }
            }
        }
        const char *clavesMuro[11] = {
            "muro", "pared", "bloque", "almacen", "gremio",
            "tienda", "posada", "casa", "cabana", "armas", "escudos"
        };
        if (ContieneAlgunaSubcadena(nom, clavesMuro, 11))
        {
            Color t = ColorIgual(el->color, BROWN) ? (Color){ 215, 170, 135, 255 }
                : (ColorIgual(el->color, (Color){ 145, 25, 30, 255 }) ? (Color){ 210, 120, 115, 255 }
                : (ColorIgual(el->color, (Color){ 42, 38, 44, 255 }) ? (Color){ 120, 110, 130, 255 } : WHITE));
            DibujarTexturaRepetida(texWall, (Rectangle){ 32, 192, 128, 64 }, r, 1.0f, t);
            return true;
        }
        if (ContieneSubcadenaMinuscula(nom, "leños"))
        {
            DibujarTexturaRepetida(texProps, (Rectangle){ 160, 18, 39, 46 }, r, 1.2f, WHITE);
            return true;
        }
    }

    if (ColorIgual(el->color, (Color){ 181, 126, 74, 255 }))
    {
        DibujarPropCentrado(texProps, (Rectangle){ 160, 18, 39, 46 }, r, r.width, r.height * 1.1f, WHITE);
        return true;
    }
    if (ColorIgual(el->color, DARKBROWN) && r.width <= 45.0f && r.height <= 45.0f)
    {
        DibujarPropCentrado(texProps, (Rectangle){ 162, 153, 31, 36 }, r, r.width, r.height * 1.12f, WHITE);
        return true;
    }
    if (ColorIgual(el->color, DARKBROWN) && r.width == 80.0f && r.height == 24.0f)
    {
        DibujarPropCentrado(texProps, (Rectangle){ 292, 19, 63, 41 }, r, 76.0f, 44.0f, WHITE);
        return true;
    }
    if (ColorIgual(el->color, DARKBROWN) && r.width >= 160.0f && r.height == 80.0f)
    {
        DibujarTexturaRepetida(texProps, (Rectangle){ 288, 87, 67, 36 }, r, 1.2f, (Color){ 210, 170, 130, 255 });
        return true;
    }
    if (ColorIgual(el->color, GOLD))
    {
        DibujarPropCentrado(texProps, (Rectangle){ 96, 30, 37, 31 }, r, 38.0f, 32.0f, WHITE);
        return true;
    }
    if (ColorIgual(el->color, DARKGRAY) && r.width <= 120.0f && r.height <= 90.0f)
    {
        DibujarRocaEntorno(r, texProps);
        return true;
    }
    if (ColorIgual(el->color, (Color){ 90, 140, 170, 255 }))
    {
        DibujarPropCentrado(texProps, (Rectangle){ 420, 359, 58, 49 }, r, 100.0f, 84.0f, WHITE);
        return true;
    }
    if (ColorIgual(el->color, (Color){ 35, 165, 75, 255 }))
    {
        DibujarGrupoArboles(r, WHITE);
        return true;
    }
    if (ColorIgual(el->color, DARKGREEN))
    {
        if (r.width >= 140.0f && r.height >= 100.0f)
        {
            DibujarGrupoArboles(r, (Color){ 215, 235, 200, 255 });
        }
        else
        {
            DibujarGrupoArbustos(r, WHITE);
        }
        return true;
    }
    if (ColorIgual(el->color, GREEN))
    {
        DibujarGrupoArbustos(r, (Color){ 235, 255, 220, 255 });
        return true;
    }

    return false;
}

/* Dibuja las puertas y puntos de interaccion con sprites o recuadros de aviso. */
bool DibujarZonaInteraccionTextura(const ZonaIn *zi)
{
    if (!g_texturasEntornoCargadas || zi == NULL || zi->nombre == NULL)
    {
        return false;
    }

    Texture2D texProps = g_texturasEntorno[TEX_ENT_PROPS];
    Texture2D texStruct = g_texturasEntorno[TEX_ENT_STRUCT];
    Rectangle r = zi->rect;

    if (ContieneSubcadenaMinuscula(zi->nombre, "puerta de") || ContieneSubcadenaMinuscula(zi->nombre, "puerta del"))
    {
        DrawRectangleRounded((Rectangle){ r.x + 4.0f, r.y + 2.0f, r.width - 8.0f, 18.0f }, 0.35f, 4, (Color){ 152, 114, 72, 220 });
        DrawRectangleRoundedLinesEx((Rectangle){ r.x + 4.0f, r.y + 2.0f, r.width - 8.0f, 18.0f }, 0.35f, 4, 2.0f, (Color){ 88, 58, 32, 255 });
        return true;
    }

    if (ContieneSubcadenaMinuscula(zi->nombre, "puerta") ||
        (zi->zonaDestino == ZONA_CIUDAD && ContieneSubcadenaMinuscula(zi->nombre, "salida de")))
    {
        DibujarPropCentrado(texProps, (Rectangle){ 29, 103, 46, 50 }, r, 54.0f, 58.0f, WHITE);
        return true;
    }

    if (zi->zonaDestino != ZONA_NINGUNA)
    {
        float ancho = (r.width >= 100.0f) ? 100.0f : r.width;
        float alto = (r.height >= 80.0f) ? 80.0f : r.height;
        if (ancho < 60.0f) ancho = 60.0f;
        if (alto < 56.0f) alto = 56.0f;
        DibujarPropCentrado(texStruct, (Rectangle){ 408, 27, 80, 64 }, r, ancho, alto, WHITE);
        return true;
    }

    DrawRectangleRec(r, Fade(zi->color, 0.35f));
    DrawRectangleLinesEx(r, 2, zi->color);
    return true;
}

/* Cambia el sprite direccional del jugador segun su desplazamiento o tecla pulsada. */
void ActualizarDireccionPorEntrada(Vector2 posAntes, Vector2 posDespues)
{
    float dx = posDespues.x - posAntes.x;
    float dy = posDespues.y - posAntes.y;

    if (fabsf(dx) > 0.001f || fabsf(dy) > 0.001f)
    {
        if (fabsf(dx) > fabsf(dy))
        {
            g_dirJugador = (dx < 0.0f) ? SPRITE_DIR_IZQUIERDA : SPRITE_DIR_DERECHA;
        }
        else
        {
            g_dirJugador = (dy < 0.0f) ? SPRITE_DIR_ATRAS : SPRITE_DIR_FRENTE;
        }
        return;
    }

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    {
        g_dirJugador = SPRITE_DIR_ATRAS;
    }
    else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    {
        g_dirJugador = SPRITE_DIR_FRENTE;
    }
    else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        g_dirJugador = SPRITE_DIR_IZQUIERDA;
    }
    else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        g_dirJugador = SPRITE_DIR_DERECHA;
    }
}

/* Dibuja al jugador con su sprite direccional o un cuadro azul de respaldo. */
void DibujarJugadorTextura(Rectangle jugadorRect, Color tint)
{
    Rectangle destino = g_texturasJugadorCargadas
        ? DibujarTexturaAjustada(g_texturasJugador[g_dirJugador], jugadorRect, tint)
        : (Rectangle){ 0 };

    if (destino.height <= 0.0f)
    {
        DrawRectangleRec(jugadorRect, BLUE);
    }
}

/* Cambia el estado actual del juego y reinicia temporizadores o cursores de ese estado. */
void CambiarEstadoJuego(EstadoJuego *j, EstadoPartida nuevo)
{
    if (j == NULL)
    {
        return;
    }

    if (nuevo != ESTADO_ENCUENTRO)
    {
        g_capturaExitosaEnEncuentro = false;
    }

    if (nuevo == ESTADO_INTRO_LOGO ||
        nuevo == ESTADO_INTRO_BATALLA ||
        nuevo == ESTADO_CINEMATICA_INICIO ||
        nuevo == ESTADO_CINEMATICA_FINAL)
    {
        j->intro.tiempo = 0.0f;
    }
    else if (nuevo == ESTADO_MENU_PRINCIPAL)
    {
        j->cursorPrincipal = 0;
    }
    else if (nuevo == ESTADO_EXPLORANDO && !j->eventos.avisoBienvenidaMostrado)
    {
        j->eventos.avisoBienvenidaMostrado = true;
        AvisoMundo(&j->eventos, "Encontraste 60 monedas en el cuarto. Ve al Gremio para iniciar tu registro.");
    }
    else if (nuevo == ESTADO_DIALOGO)
    {
        j->eventos.lineaDialogo = 0;
    }
    else if (nuevo == ESTADO_TIENDA)
    {
        j->cursorTienda = 0;
    }
    else if (nuevo == ESTADO_MENU)
    {
        j->cursorMenu = 0;
        j->slotOrigenSwap = -1;
        j->criaturaMejora = -1;
        j->devEligiendoCriatura = false;
    }
    j->estado = nuevo;
}

/* Cambia de zona y ubica al jugador y la camara en la posicion inicial indicada. */
void CambiarZonaJuego(EstadoJuego *j, const NodoMapa **nodo, int zonaDestino, Vector2 spawnPos)
{
    if (j == NULL || nodo == NULL)
    {
        return;
    }
    j->zonaActual = zonaDestino;
    *nodo = &mapa[j->zonaActual];
    ReposicionarJugadorYCamara(&j->jugador, &j->camara, *nodo, spawnPos);
}

/* Lleva al jugador y su camara a casa en la ciudad limpiando encuentros pendientes. */
void TeletransportarACasaJuego(EstadoJuego *j, const NodoMapa **nodo)
{
    if (j == NULL || nodo == NULL)
    {
        return;
    }
    CambiarZonaJuego(j, nodo, ZONA_CASA, INICIO_JUGADOR);
    j->encuentros.acumulada = 0.0f;
    j->eventos.npcActual = NULL;
    j->eventos.lineaDialogo = 0;
}

/* Abre el cuadro de confirmacion para curar al equipo en casa o posada. */
void AbrirConfirmacionCuracionJuego(EstadoJuego *j, const char *mensaje)
{
    if (j == NULL)
    {
        return;
    }
    snprintf(j->eventos.textoCuracion, sizeof(j->eventos.textoCuracion), "%s", mensaje);
    CambiarEstadoJuego(j, ESTADO_CONFIRMAR_CURACION);
}

/* Empaqueta el progreso actual de la partida y lo guarda en disco. */
bool GuardarEstadoJuego(EstadoJuego *j)
{
    if (j == NULL)
    {
        return false;
    }

    ArchivoGuardado datos;
    memset(&datos, 0, sizeof(datos));

    datos.zonaActual = j->zonaActual;
    datos.jugadorX = j->jugador.x;
    datos.jugadorY = j->jugador.y;
    memcpy(datos.banderas, j->eventos.banderas, sizeof(datos.banderas));
    datos.inventario = j->eventos.inventario;
    datos.coleccion = j->eventos.coleccion;
    datos.rngEstado = j->rng.estado;

    return GuardarPartida(ARCHIVO_GUARDADO, &datos);
}

/* Lee la partida guardada desde disco y restaura zona, jugador y camara. */
bool CargarEstadoJuego(EstadoJuego *j, int screenWidth, int screenHeight)
{
    if (j == NULL)
    {
        return false;
    }

    ArchivoGuardado datos;
    if (!CargarPartida(ARCHIVO_GUARDADO, &datos, TOTAL_ZONAS))
    {
        return false;
    }

    j->zonaActual = datos.zonaActual;
    j->eventos.inventario = datos.inventario;
    j->eventos.coleccion = datos.coleccion;
    memcpy(j->eventos.banderas, datos.banderas, sizeof(datos.banderas));
    RngIniciar(&j->rng, datos.rngEstado);

    j->camara.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    j->camara.zoom = 1.0f;
    ReposicionarJugadorYCamara(
        &j->jugador,
        &j->camara,
        &mapa[j->zonaActual],
        (Vector2){ datos.jugadorX, datos.jugadorY }
    );
    j->eventos.avisoBienvenidaMostrado = true;
    g_capturaExitosaEnEncuentro = false;
    j->verHitbox = false;
    j->criaturaMejora = -1;
    j->devEligiendoCriatura = false;
    j->estado = ESTADO_EXPLORANDO;
    return true;
}

/* Reinicia todos los datos del juego para comenzar una partida nueva. */
void NuevaPartidaJuego(EstadoJuego *j, int screenWidth, int screenHeight, bool mostrarIntro)
{
    if (j == NULL)
    {
        return;
    }

    memset(j, 0, sizeof(*j));
    InicializarControles(&j->actionSet);

    j->zonaActual = ZONA_CASA;
    j->jugador = (Rectangle){ INICIO_JUGADOR.x, INICIO_JUGADOR.y, 40.0f, 40.0f };
    j->camara.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    j->camara.target = (Vector2){
        j->jugador.x + j->jugador.width / 2.0f,
        j->jugador.y + j->jugador.height / 2.0f
    };
    j->camara.zoom = 1.0f;
    LimitarCamara(&j->camara, &mapa[j->zonaActual]);

    InventarioIniciar(&j->eventos.inventario, 60, 0, 1);
    ColeccionIniciar(&j->eventos.coleccion);
    ColeccionAgregar(&j->eventos.coleccion, CrearCriatura(ESPECIE_SLIME, 0));

    EncuentrosIniciar(&j->encuentros, 40.0f, 0.08f, 200.0f);
    RngIniciar(&j->rng, (uint32_t)time(NULL));
    j->pestanaMenu = PESTANA_EQUIPO;
    j->slotOrigenSwap = -1;
    j->criaturaMejora = -1;
    j->devEligiendoCriatura = false;
    j->intro.tiempo = 0.0f;
    j->intro.criaturaA = CrearCriatura(ESPECIE_GOLEM, 0);
    j->intro.criaturaB = CrearCriatura(ESPECIE_WYVERN, 0);
    g_dirJugador = SPRITE_DIR_FRENTE;
    g_capturaExitosaEnEncuentro = false;

    if (mostrarIntro)
    {
        j->estado = ESTADO_INTRO_LOGO;
    }
    else
    {
        CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
    }
}

/* Usa una pocion basica desde el menu sobre la criatura seleccionada o activa. */
void UsarPocionEnMenuJuego(EstadoJuego *j)
{
    if (j == NULL)
    {
        return;
    }

    int idxObjetivo = -1;
    if (j->pestanaMenu == PESTANA_EQUIPO && j->cursorMenu >= 0 && j->cursorMenu < MAX_EQUIPO)
    {
        idxObjetivo = j->eventos.coleccion.equipo[j->cursorMenu];
    }
    else if (j->pestanaMenu == PESTANA_COLECCION && j->cursorMenu >= 0 && j->cursorMenu < j->eventos.coleccion.total)
    {
        idxObjetivo = j->cursorMenu;
    }
    else
    {
        for (int i = 0; i < MAX_EQUIPO; i++)
        {
            int idx = j->eventos.coleccion.equipo[i];
            if (idx >= 0 && idx < j->eventos.coleccion.total)
            {
                idxObjetivo = idx;
                break;
            }
        }
    }

    UsarPocionEnEquipo(&j->eventos, idxObjetivo);
}

/* Procesa la compra de objetos o venta de drops en la tienda. */
void ComprarArticuloTiendaJuego(EstadoJuego *j, int idx)
{
    if (j == NULL || idx < 0 || idx >= NUM_TIENDA_ITEMS)
    {
        return;
    }

    const ItemTienda *item = &TIENDA_ITEMS[idx];
    Inventario *inv = &j->eventos.inventario;

    if (item->tipoItem == 4)
    {
        if (inv->dropsVendibles <= 0)
        {
            AvisoMundo(&j->eventos, "No tienes drops vendibles para entregar.");
            return;
        }
        inv->dropsVendibles--;
        inv->monedas += item->precio;
        AvisoMundo(&j->eventos, TextFormat("Vendiste un drop por %d monedas.", item->precio));
        return;
    }

    if (inv->monedas < item->precio)
    {
        AvisoMundo(&j->eventos, "No tienes suficientes monedas.");
        return;
    }

    inv->monedas -= item->precio;

    int *destinos[4] = {
        &inv->pergaminos,
        &inv->pociones,
        &inv->pergaminosDefensa,
        &inv->fragmentosMana
    };
    const char *avisos[4] = {
        "Compraste un Pergamino de Captura.",
        "Compraste una Pocion Basica.",
        "Compraste un Pergamino de Defensa.",
        "Compraste un Fragmento de Mana."
    };

    if (item->tipoItem >= 0 && item->tipoItem < 4)
    {
        *destinos[item->tipoItem] += item->cantidad;
        if (item->tipoItem == 0)
        {
            j->eventos.banderas[BANDERA_PRIMER_PERGAMINO] = 1;
            AvisoMundo(
                &j->eventos,
                (j->eventos.banderas[BANDERA_PERMISO_GREMIO] == 0)
                    ? "Compraste el Pergamino. Vuelve al Gremio para registrarte y obtener tu permiso."
                    : avisos[0]
            );
        }
        else
        {
            AvisoMundo(&j->eventos, avisos[item->tipoItem]);
        }
    }
}

/* Genera una criatura salvaje y pasa al estado de encuentro. */
void IniciarEncuentroJuego(EstadoJuego *j, const NodoMapa *nodo, int especie, int variante)
{
    if (j == NULL || nodo == NULL || especie < 0 || especie >= TOTAL_ESPECIES)
    {
        return;
    }

    g_capturaExitosaEnEncuentro = false;
    DatosEncuentro *e = &j->encuentro;
    e->salvaje = CrearCriatura(especie, variante);
    snprintf(
        e->mensaje,
        sizeof(e->mensaje),
        "Aparece un %s salvaje en %s!",
        ESPECIES[especie].nombre,
        nodo->nombre
    );
    CambiarEstadoJuego(j, ESTADO_ENCUENTRO);
}

/* Devuelve el indice de la primera criatura del equipo con HP mayor a 0. */
int BuscarCriaturaActivaConHp(const Coleccion *col)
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

/* Prepara un combate 1v1 o de jefe 3v3 y cambia al estado de combate. */
void IniciarCombateDirectoJuego(EstadoJuego *j, Criatura rival)
{
    if (j == NULL)
    {
        return;
    }

    int idxActiva = BuscarCriaturaActivaConHp(&j->eventos.coleccion);
    if (idxActiva < 0)
    {
        AvisoMundo(&j->eventos, "Tu equipo no tiene HP! Descansa en la Posada o en la cama de tu Casa.");
        CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
        return;
    }

    memset(&j->combate, 0, sizeof(j->combate));
    j->combate.esCombateJefe = ESPECIES[rival.especie].esJefe;

    if (j->combate.esCombateJefe)
    {
        j->combate.totalRivales = MAX_EQUIPO;
        j->combate.equipoRival[0] = rival;
        j->combate.equipoRival[1] = CrearCriatura(ESPECIE_WYVERN, 2);
        j->combate.equipoRival[2] = CrearCriatura(ESPECIE_GOLEM, 1);
    }
    else
    {
        j->combate.totalRivales = 1;
        j->combate.equipoRival[0] = rival;
    }

    j->combate.idxRivalActivo = 0;
    j->combate.salvaje = j->combate.equipoRival[0];
    j->combate.idxCriaturaJugador = idxActiva;
    j->combate.cursorAccion = 0;
    j->combate.turno = 1;
    j->combate.eligiendoCambio = false;
    j->combate.cursorCambio = 0;
    j->combate.combateTerminado = false;

    const Criatura *aliada = &j->eventos.coleccion.lista[idxActiva];
    const char *quienInicia = (aliada->velocidad >= j->combate.salvaje.velocidad)
        ? ESPECIES[aliada->especie].nombre
        : ESPECIES[j->combate.salvaje.especie].nombre;

    snprintf(
        j->combate.mensaje,
        sizeof(j->combate.mensaje),
        "Turno 1 (%s): Elige una accion para %s.",
        j->combate.esCombateJefe ? "Jefe 3v3" : "Duelo 1v1",
        ESPECIES[aliada->especie].nombre
    );
    snprintf(
        j->combate.detalleTurno,
        sizeof(j->combate.detalleTurno),
        "Iniciativa por velocidad: %s (%d vs %d).",
        quienInicia,
        aliada->velocidad,
        j->combate.salvaje.velocidad
    );
    CambiarEstadoJuego(j, ESTADO_COMBATE);
}

/* Inicia combate usando la criatura salvaje del encuentro actual. */
void IniciarCombateDesdeEncuentroJuego(EstadoJuego *j)
{
    if (j == NULL)
    {
        return;
    }

    int idxActiva = BuscarCriaturaActivaConHp(&j->eventos.coleccion);
    if (idxActiva < 0)
    {
        snprintf(j->encuentro.mensaje, sizeof(j->encuentro.mensaje), "Tu equipo no tiene HP! Visita la Posada o Casa.");
        return;
    }

    IniciarCombateDirectoJuego(j, j->encuentro.salvaje);
}

/* Ejecuta el ataque del rival y verifica si el jugador debe cambiar o perdio. */
void EjecutarTurnoEnemigoJuego(EstadoJuego *j)
{
    if (j == NULL)
    {
        return;
    }

    DatosCombate *cb = &j->combate;
    Coleccion *col = &j->eventos.coleccion;
    if (cb->idxCriaturaJugador < 0 || cb->idxCriaturaJugador >= col->total)
    {
        return;
    }

    Criatura *aliada = &col->lista[cb->idxCriaturaJugador];
    int danioRival = CalcularDanioCombate(&cb->salvaje, aliada, &j->rng);
    aliada->hp -= danioRival;
    if (aliada->hp < 0)
    {
        aliada->hp = 0;
    }

    if (aliada->hp <= 0)
    {
        int siguiente = BuscarCriaturaActivaConHp(col);
        if (siguiente >= 0)
        {
            cb->idxCriaturaJugador = siguiente;
            snprintf(
                cb->detalleTurno,
                sizeof(cb->detalleTurno),
                "Turno rival: %s hizo %d de danio y debilito a tu criatura. Entra %s!",
                ESPECIES[cb->salvaje.especie].nombre,
                danioRival,
                ESPECIES[col->lista[siguiente].especie].nombre
            );
            cb->turno++;
        }
        else
        {
            cb->combateTerminado = true;
            snprintf(
                cb->detalleTurno,
                sizeof(cb->detalleTurno),
                "Tu equipo cayo debilitado! Pulsa ENTER para volver a la ciudad."
            );
        }
    }
    else
    {
        snprintf(
            cb->detalleTurno,
            sizeof(cb->detalleTurno),
            "Turno rival: %s salvaje ataco e hizo %d de danio.",
            ESPECIES[cb->salvaje.especie].nombre,
            danioRival
        );
        cb->turno++;
    }
}

/* Cambia a la criatura del slot elegido y cede el turno al rival. */
void ConfirmarCambioCriaturaCombateJuego(EstadoJuego *j, int slot)
{
    if (j == NULL || slot < 0 || slot >= MAX_EQUIPO)
    {
        return;
    }

    DatosCombate *cb = &j->combate;
    Coleccion *col = &j->eventos.coleccion;
    int idxNuevo = col->equipo[slot];

    if (idxNuevo < 0 || idxNuevo >= col->total)
    {
        snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Ese slot esta vacio.");
        return;
    }
    if (idxNuevo == cb->idxCriaturaJugador)
    {
        snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Esa criatura ya esta combatiendo.");
        return;
    }
    if (col->lista[idxNuevo].hp <= 0)
    {
        snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Esa criatura no tiene HP.");
        return;
    }

    cb->idxCriaturaJugador = idxNuevo;
    cb->eligiendoCambio = false;
    snprintf(
        cb->mensaje,
        sizeof(cb->mensaje),
        "Turno %d (Tu turno): Cambiaste a %s.",
        cb->turno,
        ESPECIES[col->lista[idxNuevo].especie].nombre
    );
    EjecutarTurnoEnemigoJuego(j);
}

/* Evalua un intento de captura comun respetando el primer pergamino garantizado. */
bool IntentarCapturaComun(EstadoJuego *j, Criatura salvaje)
{
    j->eventos.inventario.pergaminos--;
    if (j->eventos.coleccion.total <= 1 && j->eventos.banderas[BANDERA_PRIMER_PERGAMINO] != 0)
    {
        return true;
    }
    return IntentarCaptura(&salvaje, 1, &j->rng);
}

/* Procesa la accion elegida por el jugador o el cierre al terminar el combate. */
void EjecutarTurnoCombateJuego(EstadoJuego *j, const NodoMapa **nodo, int accion)
{
    if (j == NULL)
    {
        return;
    }

    DatosCombate *cb = &j->combate;
    Coleccion *col = &j->eventos.coleccion;
    Inventario *inv = &j->eventos.inventario;

    if (cb->combateTerminado)
    {
        if (BuscarCriaturaActivaConHp(col) < 0)
        {
            TeletransportarACasaJuego(j, nodo);
            AvisoMundo(&j->eventos, "Regresaste a casa en la ciudad. Descansa en la cama para recuperar tu equipo.");
            CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
        }
        else if (cb->esCombateJefe)
        {
            CambiarEstadoJuego(j, ESTADO_CINEMATICA_FINAL);
        }
        else
        {
            CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
        }
        return;
    }

    Criatura *aliada = &col->lista[cb->idxCriaturaJugador];

    if (accion == 0)
    {
        int danio = CalcularDanioCombate(aliada, &cb->salvaje, &j->rng);
        cb->salvaje.hp -= danio;
        if (cb->salvaje.hp < 0)
        {
            cb->salvaje.hp = 0;
        }
        cb->equipoRival[cb->idxRivalActivo] = cb->salvaje;

        if (cb->salvaje.hp <= 0)
        {
            if (cb->esCombateJefe && cb->idxRivalActivo + 1 < cb->totalRivales)
            {
                cb->idxRivalActivo++;
                cb->salvaje = cb->equipoRival[cb->idxRivalActivo];
                cb->turno++;
                snprintf(
                    cb->mensaje,
                    sizeof(cb->mensaje),
                    "Turno %d: Derribaste a un rival del jefe (%d/%d).",
                    cb->turno,
                    cb->idxRivalActivo,
                    cb->totalRivales
                );
                snprintf(
                    cb->detalleTurno,
                    sizeof(cb->detalleTurno),
                    "Aparece %s! Elige tu siguiente accion.",
                    ESPECIES[cb->salvaje.especie].nombre
                );
                return;
            }

            int recompensa = cb->esCombateJefe ? 100 : (15 + (int)ESPECIES[cb->salvaje.especie].rango * 5);
            inv->monedas += recompensa;
            inv->dropsVendibles++;
            inv->fragmentosMana++;
            cb->combateTerminado = true;
            snprintf(
                cb->mensaje,
                sizeof(cb->mensaje),
                "Turno %d (Tu turno): %s ataco e hizo %d de danio.",
                cb->turno,
                ESPECIES[aliada->especie].nombre,
                danio
            );
            snprintf(
                cb->detalleTurno,
                sizeof(cb->detalleTurno),
                "Victoria! +%d monedas, +1 drop y +1 mana. ENTER para continuar.",
                recompensa
            );
            return;
        }

        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "Turno %d (Tu turno): %s ataco e hizo %d de danio.",
            cb->turno,
            ESPECIES[aliada->especie].nombre,
            danio
        );
        EjecutarTurnoEnemigoJuego(j);
    }
    else if (accion == 1)
    {
        if (inv->pociones <= 0)
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "No tienes Pociones Basicas!");
            snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Elige otra accion para tu turno.");
            return;
        }
        if (!CriaturaCurar(aliada, CURACION_POCION))
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "%s ya tiene su HP al maximo.", ESPECIES[aliada->especie].nombre);
            snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Elige otra accion para tu turno.");
            return;
        }

        inv->pociones--;
        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "Turno %d (Tu turno): Usaste Pocion (+%d HP) en %s.",
            cb->turno,
            CURACION_POCION,
            ESPECIES[aliada->especie].nombre
        );
        EjecutarTurnoEnemigoJuego(j);
    }
    else if (accion == 2)
    {
        cb->eligiendoCambio = true;
        cb->cursorCambio = 0;
        snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Elige un slot del equipo activo (ESC para cancelar).");
    }
    else if (accion == 3)
    {
        if (cb->esCombateJefe)
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "No puedes capturar criaturas en un combate de jefe!");
            snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Elige otra accion para tu turno.");
            return;
        }
        if (inv->pergaminos <= 0)
        {
            snprintf(cb->mensaje, sizeof(cb->mensaje), "No tienes pergaminos en tu inventario!");
            snprintf(cb->detalleTurno, sizeof(cb->detalleTurno), "Elige otra accion para tu turno.");
            return;
        }

        bool atrapado = IntentarCapturaComun(j, cb->salvaje);

        if (atrapado)
        {
            if (ColeccionAgregar(col, cb->salvaje))
            {
                cb->combateTerminado = true;
                snprintf(cb->mensaje, sizeof(cb->mensaje), "Turno %d (Tu turno): Lanzaste un pergamino.", cb->turno);
                snprintf(
                    cb->detalleTurno,
                    sizeof(cb->detalleTurno),
                    "Capturaste a %s! Pulsa ENTER para volver.",
                    ESPECIES[cb->salvaje.especie].nombre
                );
                return;
            }
            snprintf(cb->mensaje, sizeof(cb->mensaje), "Coleccion llena. No se pudo guardar.");
            EjecutarTurnoEnemigoJuego(j);
            return;
        }

        snprintf(
            cb->mensaje,
            sizeof(cb->mensaje),
            "Turno %d (Tu turno): %s escapo del pergamino!",
            cb->turno,
            ESPECIES[cb->salvaje.especie].nombre
        );
        EjecutarTurnoEnemigoJuego(j);
    }
    else if (accion == 4)
    {
        CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
        AvisoMundo(&j->eventos, "Huiste del combate.");
    }
}

/* Mueve un cursor de menu verticalmente con envolvimiento circular. */
int MoverCursorVertical(int cursor, int total)
{
    if (total <= 0)
    {
        return 0;
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        return (cursor - 1 + total) % total;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        return (cursor + 1) % total;
    }
    return cursor;
}

/* Ejecuta el guardado rapido y muestra si la operacion tuvo exito. */
void ProcesarGuardadoRapido(EstadoJuego *j)
{
    AvisoMundo(
        &j->eventos,
        GuardarEstadoJuego(j) ? "Partida guardada en scrollbound_save.dat." : "Error al guardar la partida."
    );
}

/* Carga la partida guardada y actualiza el puntero a la zona cargada. */
void ProcesarCargaRapida(EstadoJuego *j, const NodoMapa **nodo, int screenWidth, int screenHeight)
{
    if (CargarEstadoJuego(j, screenWidth, screenHeight))
    {
        *nodo = &mapa[j->zonaActual];
        AvisoMundo(&j->eventos, "Partida cargada correctamente.");
    }
    else
    {
        AvisoMundo(&j->eventos, "No se encontro un guardado valido.");
    }
}

/* Entrega objetos o recursos de prueba segun la opcion elegida en el panel dev. */
void AgregarItemDesarrollador(EstadoJuego *j, int opcion)
{
    Inventario *inv = &j->eventos.inventario;
    int *campos[7] = {
        &inv->monedas,
        &inv->fragmentosMana,
        &inv->fragmentosManaGrandes,
        &inv->dropsVendibles,
        &inv->pociones,
        &inv->pergaminos,
        &inv->pergaminosDefensa
    };
    int cantidades[7] = { 100, 4, 1, 1, 1, 1, 1 };
    const char *mensajes[7] = {
        "Dev: +100 monedas.",
        "Dev: +4 fragmentos de mana pequenios.",
        "Dev: +1 fragmento de mana grande.",
        "Dev: +1 drop vendible.",
        "Dev: +1 pocion basica.",
        "Dev: +1 pergamino de captura.",
        "Dev: +1 pergamino de defensa."
    };

    if (opcion >= 1 && opcion <= 7)
    {
        int idx = opcion - 1;
        if (*campos[idx] <= INT_MAX - cantidades[idx])
        {
            *campos[idx] += cantidades[idx];
            AvisoMundo(&j->eventos, mensajes[idx]);
        }
        else
        {
            AvisoMundo(&j->eventos, "Limite maximo alcanzado para ese objeto.");
        }
    }
}

/* Gestiona la entrada de la pestania Mejora (combinar mana y subir stats). */
void ActualizarPestanaMejora(EstadoJuego *j)
{
    Coleccion *col = &j->eventos.coleccion;
    Inventario *inv = &j->eventos.inventario;

    if (j->criaturaMejora >= 0 && j->criaturaMejora < col->total)
    {
        j->cursorMenu = MoverCursorVertical(j->cursorMenu, 5);
        if (TeclaConfirmarPulsada())
        {
            if (j->cursorMenu == 4)
            {
                j->criaturaMejora = -1;
                j->cursorMenu = 0;
            }
            else if (MejorarStatCriatura(&col->lista[j->criaturaMejora], inv, j->cursorMenu))
            {
                Criatura *c = &col->lista[j->criaturaMejora];
                AvisoMundo(
                    &j->eventos,
                    TextFormat("%s subio a Nv.%d!", ESPECIES[c->especie].nombre, c->nivel)
                );
            }
            else
            {
                AvisoMundo(&j->eventos, "No tienes fragmentos de mana grandes suficientes.");
            }
        }
        return;
    }

    int totalOpciones = 1 + col->total;
    j->cursorMenu = MoverCursorVertical(j->cursorMenu, totalOpciones);
    if (TeclaConfirmarPulsada())
    {
        if (j->cursorMenu == 0)
        {
            if (CombinarFragmentosMana(inv))
            {
                AvisoMundo(&j->eventos, "Combinaste 4 fragmentos pequenios en 1 grande.");
            }
            else
            {
                AvisoMundo(&j->eventos, "Necesitas al menos 4 fragmentos pequenios.");
            }
        }
        else
        {
            j->criaturaMejora = j->cursorMenu - 1;
            j->cursorMenu = 0;
        }
    }
}

/* Gestiona las opciones del panel desarrollador y el regalo de criaturas. */
void ActualizarPestanaDesarrollador(EstadoJuego *j, const NodoMapa *nodo)
{
    if (!j->modoDesarrollador)
    {
        j->cursorMenu = 0;
        if (TeclaConfirmarPulsada())
        {
            j->modoDesarrollador = true;
            AvisoMundo(&j->eventos, "Modo desarrollador activado.");
        }
        return;
    }

    if (j->devEligiendoCriatura)
    {
        j->cursorMenu = MoverCursorVertical(j->cursorMenu, TOTAL_ESPECIES + 1);
        if (TeclaConfirmarPulsada())
        {
            if (j->cursorMenu == TOTAL_ESPECIES)
            {
                j->devEligiendoCriatura = false;
                j->cursorMenu = 8;
            }
            else
            {
                bool equipoLleno = (j->eventos.coleccion.numEquipo >= MAX_EQUIPO);
                if (ColeccionAgregar(&j->eventos.coleccion, CrearCriatura(j->cursorMenu, 0)))
                {
                    AvisoMundo(
                        &j->eventos,
                        TextFormat(
                            equipoLleno
                                ? "Equipo lleno: %s guardado en el casillero."
                                : "%s agregado al equipo.",
                            ESPECIES[j->cursorMenu].nombre
                        )
                    );
                }
                else
                {
                    AvisoMundo(&j->eventos, "Casillero lleno (30/30). No se pudo agregar.");
                }
            }
        }
        return;
    }

    j->cursorMenu = MoverCursorVertical(j->cursorMenu, 11);
    if (TeclaConfirmarPulsada())
    {
        if (j->cursorMenu == 0)
        {
            j->modoDesarrollador = false;
            j->verHitbox = false;
            j->devEligiendoCriatura = false;
            AvisoMundo(&j->eventos, "Modo desarrollador desactivado.");
        }
        else if (j->cursorMenu == 8)
        {
            j->devEligiendoCriatura = true;
            j->cursorMenu = 0;
        }
        else if (j->cursorMenu == 9)
        {
            if (j->eventos.banderas[BANDERA_PERMISO_GREMIO] == 0)
            {
                j->eventos.banderas[BANDERA_PRIMER_PERGAMINO] = 1;
                j->eventos.banderas[BANDERA_PERMISO_GREMIO] = 1;
                AvisoMundo(&j->eventos, "Dev: Permiso de aventurero activado.");
            }
            else
            {
                j->eventos.banderas[BANDERA_PERMISO_GREMIO] = 0;
                AvisoMundo(&j->eventos, "Dev: Permiso de aventurero desactivado.");
            }
        }
        else if (j->cursorMenu == 10)
        {
            if (j->zonaActual != ZONA_CIUDAD && nodo != NULL && nodo->permiteEncuentros)
            {
                IniciarEncuentroJuego(j, nodo, SortearEspecie(&nodo->tablaEncuentros, &j->rng), SortearVariante(&j->rng));
            }
            else
            {
                AvisoMundo(&j->eventos, "Solo funciona en zonas con encuentros.");
            }
        }
        else
        {
            AgregarItemDesarrollador(j, j->cursorMenu);
        }
    }
}

/* Intenta capturar a la criatura salvaje durante la pantalla de encuentro. */
void IntentarCapturarSalvajeJuego(EstadoJuego *j)
{
    if (j == NULL)
    {
        return;
    }

    DatosEncuentro *e = &j->encuentro;
    if (j->eventos.inventario.pergaminos <= 0)
    {
        snprintf(e->mensaje, sizeof(e->mensaje), "No tienes pergaminos en tu inventario.");
        return;
    }

    bool atrapado = IntentarCapturaComun(j, e->salvaje);

    if (atrapado)
    {
        if (ColeccionAgregar(&j->eventos.coleccion, e->salvaje))
        {
            g_capturaExitosaEnEncuentro = true;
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
        snprintf(e->mensaje, sizeof(e->mensaje), "El %s escapo del pergamino!", ESPECIES[e->salvaje.especie].nombre);
    }
}

/* Actualiza toda la logica y controles del juego segun el estado actual. */
void ActualizarEstadoJuego(
    EstadoJuego *j,
    const NodoMapa **nodo,
    int screenWidth,
    int screenHeight,
    float dt,
    const NpcMundo **npcCercano,
    int *zonaColision,
    bool *mostrarInteraccion
)
{
    if (j == NULL || nodo == NULL || *nodo == NULL)
    {
        return;
    }

    if (j->estado == ESTADO_PAUSA)
    {
        if (IsKeyPressed(KEY_P))
        {
            j->estado = j->estadoAntesPausa;
        }
        return;
    }

    if (j->estado != ESTADO_MENU_PRINCIPAL && IsKeyPressed(KEY_P))
    {
        j->estadoAntesPausa = j->estado;
        j->estado = ESTADO_PAUSA;
        return;
    }

    *zonaColision = -1;
    *npcCercano = NULL;

    switch (j->estado)
    {
        case ESTADO_INTRO_LOGO:
        {
            j->intro.tiempo += dt;
            if (j->intro.tiempo >= DURACION_INTRO_LOGO)
            {
                CambiarEstadoJuego(j, ESTADO_INTRO_BATALLA);
            }
            else if (TeclaConfirmarPulsada())
            {
                CambiarEstadoJuego(j, ESTADO_MENU_PRINCIPAL);
            }
            break;
        }

        case ESTADO_INTRO_BATALLA:
        {
            j->intro.tiempo += dt;
            if (j->intro.tiempo >= DURACION_INTRO_BATALLA || TeclaConfirmarPulsada())
            {
                CambiarEstadoJuego(j, ESTADO_MENU_PRINCIPAL);
            }
            break;
        }

        case ESTADO_MENU_PRINCIPAL:
        {
            j->cursorPrincipal = MoverCursorVertical(j->cursorPrincipal, NUM_OPCIONES_PRINCIPAL);
            if (TeclaConfirmarPulsada())
            {
                if (j->cursorPrincipal == 0)
                {
                    NuevaPartidaJuego(j, screenWidth, screenHeight, false);
                    *nodo = &mapa[j->zonaActual];
                    CambiarEstadoJuego(j, ESTADO_CINEMATICA_INICIO);
                }
                else if (j->cursorPrincipal == 1)
                {
                    ProcesarCargaRapida(j, nodo, screenWidth, screenHeight);
                }
                else if (j->cursorPrincipal == 2)
                {
                    j->salirSolicitado = true;
                }
            }
            break;
        }

        case ESTADO_CINEMATICA_INICIO:
        {
            j->intro.tiempo += dt;
            if (j->intro.tiempo >= DURACION_CINEMATICA_INICIO || TeclaConfirmarPulsada() || IsKeyPressed(KEY_ESCAPE))
            {
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            break;
        }

        case ESTADO_CINEMATICA_FINAL:
        {
            j->intro.tiempo += dt;
            if (j->intro.tiempo >= DURACION_CINEMATICA_FINAL || TeclaConfirmarPulsada() || IsKeyPressed(KEY_ESCAPE))
            {
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            break;
        }

        case ESTADO_EXPLORANDO:
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                j->salirSolicitado = true;
                break;
            }
            if (IsKeyPressed(KEY_M))
            {
                CambiarEstadoJuego(j, ESTADO_MENU);
                break;
            }
            if (j->modoDesarrollador && IsActionPressed(ACTION_FIRE))
            {
                TeletransportarACasaJuego(j, nodo);
            }

            Vector2 posAntes = { j->jugador.x, j->jugador.y };
            float distanciaRecorrida = 0.0f;
            ActualizarJugadorYCamara(&j->jugador, &j->camara, *nodo, dt, &distanciaRecorrida);
            ActualizarDireccionPorEntrada(posAntes, (Vector2){ j->jugador.x, j->jugador.y });

            Rectangle caja = HitboxPies(j->jugador);

            if (j->zonaActual != ZONA_CIUDAD && (*nodo)->permiteEncuentros && distanciaRecorrida > 0.0f && !EnZonaSegura(*nodo, caja))
            {
                if (EncuentrosAvanzar(&j->encuentros, distanciaRecorrida, &j->rng))
                {
                    IniciarEncuentroJuego(j, *nodo, SortearEspecie(&(*nodo)->tablaEncuentros, &j->rng), SortearVariante(&j->rng));
                    break;
                }
            }

            if (j->modoDesarrollador && IsKeyPressed(KEY_F1))
            {
                j->verHitbox = !j->verHitbox;
            }
            if (j->modoDesarrollador && IsKeyPressed(KEY_F6))
            {
                AlternarMallaVillano();
            }
            if (IsKeyPressed(KEY_F3))
            {
                IniciarCombateDirectoJuego(j, CrearCriatura(ESPECIE_DRAGON, 0));
                break;
            }
            if (IsKeyPressed(KEY_F5))
            {
                ProcesarGuardadoRapido(j);
            }
            if (IsKeyPressed(KEY_F9))
            {
                ProcesarCargaRapida(j, nodo, screenWidth, screenHeight);
            }
            if (IsKeyPressed(KEY_TAB))
            {
                AlternarControles(&j->actionSet);
            }

            *npcCercano = BuscarNpcCercano(*nodo, caja);
            if (*npcCercano != NULL && IsActionPressed(ACTION_INTERACCION))
            {
                j->eventos.npcActual = *npcCercano;
                CambiarEstadoJuego(j, ESTADO_DIALOGO);
                break;
            }

            for (int i = 0; i < (*nodo)->numZonasInteraccion; i++)
            {
                if (CheckCollisionRecs(caja, (*nodo)->zonasInteraccion[i].rect))
                {
                    *zonaColision = i;
                    if (IsActionPressed(ACTION_INTERACCION))
                    {
                        const ZonaIn *zi = &(*nodo)->zonasInteraccion[i];
                        if ((j->zonaActual == ZONA_CASA || j->zonaActual == ZONA_INVESTIGADOR) && zi->zonaDestino == ZONA_NINGUNA)
                        {
                            AbrirConfirmacionCuracionJuego(
                                j,
                                (j->zonaActual == ZONA_CASA)
                                    ? "Quieres descansar en la cama y curar a todo tu equipo?"
                                    : "Quieres beber de la fuente curativa y sanar a todo tu equipo?"
                            );
                        }
                        else if (zi->zonaDestino != ZONA_NINGUNA)
                        {
                            bool saleAExterior = (j->zonaActual == ZONA_CIUDAD && EsZonaExterior(zi->zonaDestino));
                            bool tienePermiso = (j->eventos.banderas[BANDERA_PERMISO_GREMIO] != 0);
                            if (saleAExterior && !tienePermiso)
                            {
                                AvisoMundo(
                                    &j->eventos,
                                    (j->eventos.banderas[BANDERA_PRIMER_PERGAMINO] == 0)
                                        ? "Ve al Gremio, compra un pergamino en la Tienda y vuelve por tu permiso."
                                        : "Ya tienes el pergamino: vuelve al Gremio para registrarte y obtener el permiso."
                                );
                                break;
                            }
                            CambiarZonaJuego(j, nodo, zi->zonaDestino, zi->spawnPos);
                            *zonaColision = -1;
                            *mostrarInteraccion = false;
                        }
                        else
                        {
                            *mostrarInteraccion = !(*mostrarInteraccion);
                        }
                    }
                    break;
                }
            }

            if (*zonaColision == -1)
            {
                *mostrarInteraccion = false;
            }
            break;
        }

        case ESTADO_DIALOGO:
        {
            if (TeclaConfirmarPulsada())
            {
                const NpcMundo *npc = j->eventos.npcActual;
                int totalLineas = ObtenerTotalLineasNpc(&j->eventos);

                j->eventos.lineaDialogo++;
                if (npc == NULL || totalLineas <= 0 || j->eventos.lineaDialogo >= totalLineas)
                {
                    j->eventos.lineaDialogo = 0;
                    if (npc == NULL)
                    {
                        CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                        break;
                    }

                    switch (npc->rol)
                    {
                        case NPC_GREMIO_EVENTO:
                            ProcesarEncargadoGremio(&j->eventos);
                            CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                            break;
                        case NPC_TIENDA:
                            CambiarEstadoJuego(j, ESTADO_TIENDA);
                            break;
                        case NPC_POSADA_CURAR:
                            AbrirConfirmacionCuracionJuego(j, "Quieres que cure a todo tu equipo ahora?");
                            break;
                        case NPC_PRUEBA_ENCUENTRO:
                            if ((*nodo)->permiteEncuentros)
                            {
                                IniciarEncuentroJuego(j, *nodo, SortearEspecie(&(*nodo)->tablaEncuentros, &j->rng), SortearVariante(&j->rng));
                            }
                            else
                            {
                                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                            }
                            break;
                        case NPC_PRUEBA_COMBATE:
                        {
                            int especie = ((*nodo)->permiteEncuentros && (*nodo)->tablaEncuentros.cantidad > 0)
                                ? SortearEspecie(&(*nodo)->tablaEncuentros, &j->rng)
                                : ESPECIE_GOBLIN;
                            IniciarCombateDirectoJuego(j, CrearCriatura(especie, SortearVariante(&j->rng)));
                            break;
                        }
                        case NPC_JEFE:
                            IniciarCombateDirectoJuego(j, CrearCriatura(ESPECIE_DRAGON, 0));
                            break;
                        default:
                            CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                            break;
                    }
                }
            }
            else if (IsKeyPressed(KEY_ESCAPE))
            {
                j->eventos.lineaDialogo = 0;
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            break;
        }

        case ESTADO_CONFIRMAR_CURACION:
        {
            if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_ENTER))
            {
                const char *msgCuracion = "El Posadero curo por completo a tu equipo.";
                if (j->zonaActual == ZONA_CASA)
                {
                    msgCuracion = "Descansaste en la cama. Todo tu equipo recupero su HP.";
                }
                else if (j->zonaActual == ZONA_INVESTIGADOR)
                {
                    msgCuracion = "Bebiste de la fuente curativa. Todo tu equipo recupero su HP.";
                }
                CurarEquipoCompletoMundo(&j->eventos, msgCuracion);
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            else if (IsKeyPressed(KEY_ESCAPE))
            {
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                AvisoMundo(&j->eventos, "Decidiste no curar por ahora.");
            }
            break;
        }

        case ESTADO_ENCUENTRO:
        {
            if (g_capturaExitosaEnEncuentro)
            {
                if (TeclaConfirmarPulsada() || IsKeyPressed(KEY_ESCAPE))
                {
                    g_capturaExitosaEnEncuentro = false;
                    CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                }
            }
            else if (IsKeyPressed(KEY_ENTER))
            {
                IniciarCombateDesdeEncuentroJuego(j);
            }
            else if (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_F))
            {
                IntentarCapturarSalvajeJuego(j);
            }
            else if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE))
            {
                g_capturaExitosaEnEncuentro = false;
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            break;
        }

        case ESTADO_COMBATE:
        {
            if (j->modoDesarrollador && IsKeyPressed(KEY_F6))
            {
                AlternarMallaVillano();
            }
            if (j->combate.combateTerminado)
            {
                if (TeclaConfirmarPulsada() || IsKeyPressed(KEY_ESCAPE))
                {
                    EjecutarTurnoCombateJuego(j, nodo, j->combate.cursorAccion);
                    *npcCercano = NULL;
                    *zonaColision = -1;
                    *mostrarInteraccion = false;
                }
                break;
            }

            if (j->combate.eligiendoCambio)
            {
                j->combate.cursorCambio = MoverCursorVertical(j->combate.cursorCambio, MAX_EQUIPO);
                if (TeclaConfirmarPulsada())
                {
                    ConfirmarCambioCriaturaCombateJuego(j, j->combate.cursorCambio);
                }
                else if (IsKeyPressed(KEY_ESCAPE))
                {
                    j->combate.eligiendoCambio = false;
                    snprintf(j->combate.detalleTurno, sizeof(j->combate.detalleTurno), "Cambio cancelado. Sigue tu turno.");
                }
            }
            else
            {
                j->combate.cursorAccion = MoverCursorVertical(j->combate.cursorAccion, NUM_ACCIONES_COMBATE);
                if (TeclaConfirmarPulsada())
                {
                    EjecutarTurnoCombateJuego(j, nodo, j->combate.cursorAccion);
                }
                else if (IsKeyPressed(KEY_ESCAPE))
                {
                    CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
                    AvisoMundo(&j->eventos, "Huiste del combate.");
                }
            }
            break;
        }

        case ESTADO_TIENDA:
        {
            j->cursorTienda = MoverCursorVertical(j->cursorTienda, NUM_TIENDA_ITEMS);
            if (TeclaConfirmarPulsada())
            {
                ComprarArticuloTiendaJuego(j, j->cursorTienda);
            }
            else if (IsKeyPressed(KEY_ESCAPE))
            {
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            break;
        }

        case ESTADO_MENU:
        {
            int dirTab = 0;
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) dirTab = -1;
            else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) dirTab = 1;

            if (dirTab != 0)
            {
                j->pestanaMenu = (PestanaMenu)(((int)j->pestanaMenu + dirTab + TOTAL_PESTANAS) % TOTAL_PESTANAS);
                j->cursorMenu = 0;
                j->slotOrigenSwap = -1;
                j->criaturaMejora = -1;
                j->devEligiendoCriatura = false;
            }
            else if (j->pestanaMenu == PESTANA_EQUIPO)
            {
                j->cursorMenu = MoverCursorVertical(j->cursorMenu, MAX_EQUIPO);
                if (TeclaConfirmarPulsada())
                {
                    if (j->slotOrigenSwap == -1)
                    {
                        j->slotOrigenSwap = j->cursorMenu;
                    }
                    else
                    {
                        if (ColeccionIntercambiarEquipo(&j->eventos.coleccion, j->slotOrigenSwap, j->cursorMenu))
                        {
                            AvisoMundo(&j->eventos, "Orden del equipo actualizado.");
                        }
                        j->slotOrigenSwap = -1;
                    }
                }
            }
            else if (j->pestanaMenu == PESTANA_COLECCION && j->eventos.coleccion.total > 0)
            {
                j->cursorMenu = MoverCursorVertical(j->cursorMenu, j->eventos.coleccion.total);
                if (TeclaConfirmarPulsada())
                {
                    if (!ColeccionAlternarEquipo(&j->eventos.coleccion, j->cursorMenu))
                    {
                        AvisoMundo(&j->eventos, "No se puede modificar el equipo en este momento.");
                    }
                }
            }
            else if (j->pestanaMenu == PESTANA_MEJORA)
            {
                ActualizarPestanaMejora(j);
            }
            else if (j->pestanaMenu == PESTANA_DESARROLLADOR)
            {
                ActualizarPestanaDesarrollador(j, *nodo);
            }

            if (IsKeyPressed(KEY_U) && (j->pestanaMenu == PESTANA_EQUIPO || j->pestanaMenu == PESTANA_COLECCION))
            {
                UsarPocionEnMenuJuego(j);
            }

            if (IsKeyPressed(KEY_F5))
            {
                ProcesarGuardadoRapido(j);
            }
            else if (IsKeyPressed(KEY_F9))
            {
                ProcesarCargaRapida(j, nodo, screenWidth, screenHeight);
            }
            else if (IsKeyPressed(KEY_ESCAPE) && j->criaturaMejora >= 0)
            {
                j->criaturaMejora = -1;
                j->cursorMenu = 0;
            }
            else if (IsKeyPressed(KEY_ESCAPE) && j->devEligiendoCriatura)
            {
                j->devEligiendoCriatura = false;
                j->cursorMenu = 8;
            }
            else if (IsKeyPressed(KEY_M) || IsKeyPressed(KEY_ESCAPE))
            {
                CambiarEstadoJuego(j, ESTADO_EXPLORANDO);
            }
            break;
        }

        default:
        {
            break;
        }
    }

    ActualizarAvisoMundo(&j->eventos, dt);
}
