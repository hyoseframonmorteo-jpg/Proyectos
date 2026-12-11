#include "IntroMenu.h"
#include "villano_raylib/rostro.h"
#include <math.h>
#include <stdlib.h>

/* Dibuja una barra de salud reutilizando la barra de interfaz. */
void DibujarBarraHp(int x, int y, int ancho, int alto, int hp, int hpMax, Color colorLleno)
{
    float fraccion = (hpMax > 0) ? ((float)hp / (float)hpMax) : 0.0f;
    DibujarBarraUI((Rectangle){ (float)x, (float)y, (float)ancho, (float)alto }, fraccion, colorLleno);
}

/* Dibuja un sprite centrado por la base en (piesX, piesY) con sombra opcional. */
void DibujarSpriteEnEscena2D(Texture2D tex, Rectangle src, float piesX, float piesY, float ancho, float alto, bool conSombra, Color tint)
{
    if (tex.id == 0)
    {
        return;
    }

    if (conSombra)
    {
        DrawEllipse((int)piesX, (int)piesY, ancho * 0.34f, alto * 0.09f, Fade(BLACK, 0.32f));
    }
    Rectangle dst = { piesX - ancho * 0.5f, piesY - alto, ancho, alto };
    DrawTexturePro(tex, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
}

/* Rellena un area repitiendo una region de textura en cuadros de tamanio tamTile. */
void DibujarTexturaMosaico(Texture2D tex, Rectangle src, Rectangle area, float tamTile, Color tint)
{
    if (tex.id == 0 || tamTile <= 0.0f)
    {
        return;
    }

    for (float y = area.y; y < area.y + area.height; y += tamTile)
    {
        float drawH = fminf(tamTile, (area.y + area.height) - y);
        float srcH = src.height * (drawH / tamTile);
        for (float x = area.x; x < area.x + area.width; x += tamTile)
        {
            float drawW = fminf(tamTile, (area.x + area.width) - x);
            float srcW = src.width * (drawW / tamTile);
            DrawTexturePro(tex, (Rectangle){ src.x, src.y, srcW, srcH }, (Rectangle){ x, y, drawW, drawH }, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
        }
    }
}

/* Dibuja el fondo de pradera con cielo, arboles y edificios opcionales. */
void DibujarFondoPraderaTextura(int inicioY, int ancho, int alto, bool conEdificios)
{
    Texture2D tilemap = ObtenerTexturaTerreno(TERR_TEX_TILEMAP);
    Texture2D arbolA = ObtenerTexturaTerreno(TERR_TEX_ARBOL1);
    Texture2D arbolB = ObtenerTexturaTerreno(TERR_TEX_ARBOL2);
    Texture2D arbusto = ObtenerTexturaTerreno(TERR_TEX_ARBUSTO);
    Texture2D roca = ObtenerTexturaTerreno(TERR_TEX_ROCA);
    Texture2D castillo = ObtenerTexturaEdificio(EDIF_TEX_GREMIO);
    Texture2D casa = ObtenerTexturaEdificio(EDIF_TEX_CASA);

    int horizonteY = inicioY + (int)((float)alto * 0.62f);
    DrawRectangleGradientV(0, inicioY, ancho, alto, (Color){ 48, 86, 126, 255 }, (Color){ 116, 168, 178, 255 });

    if (tilemap.id != 0)
    {
        DibujarTexturaMosaico(tilemap, (Rectangle){ 64, 64, 64, 64 }, (Rectangle){ 0.0f, (float)horizonteY, (float)ancho, (float)(inicioY + alto - horizonteY) }, 80.0f, WHITE);
    }
    else
    {
        DrawRectangle(0, horizonteY, ancho, inicioY + alto - horizonteY, (Color){ 92, 168, 124, 255 });
    }

    if (conEdificios && castillo.id != 0)
    {
        DrawTexturePro(castillo, (Rectangle){ 0, 0, (float)castillo.width, (float)castillo.height }, (Rectangle){ (float)ancho * 0.42f, (float)horizonteY - 120.0f, 180.0f, 144.0f }, (Vector2){ 0, 0 }, 0.0f, Fade(WHITE, 0.90f));
    }
    if (conEdificios && casa.id != 0)
    {
        DrawTexturePro(casa, (Rectangle){ 0, 0, (float)casa.width, (float)casa.height }, (Rectangle){ (float)ancho * 0.14f, (float)horizonteY - 96.0f, 92.0f, 124.0f }, (Vector2){ 0, 0 }, 0.0f, Fade(WHITE, 0.90f));
    }

    for (int i = 0; i < 8; i++)
    {
        float x = 50.0f + (float)i * ((float)ancho / 7.5f);
        Texture2D texArb = (i % 2 == 0) ? arbolA : arbolB;
        if (texArb.id != 0)
        {
            DibujarSpriteEnEscena2D(texArb, (Rectangle){ 0, 0, 192, 256 }, x, (float)horizonteY + 18.0f, 140.0f, 185.0f, false, WHITE);
        }
        if (arbusto.id != 0)
        {
            DibujarSpriteEnEscena2D(arbusto, (Rectangle){ 0, 0, 128, 128 }, x + 78.0f, (float)horizonteY + 26.0f, 84.0f, 84.0f, false, WHITE);
        }
    }

    if (roca.id != 0)
    {
        DibujarSpriteEnEscena2D(roca, (Rectangle){ 0, 0, (float)roca.width, (float)roca.height }, (float)ancho * 0.08f, (float)horizonteY + 72.0f, 52.0f, 52.0f, false, WHITE);
        DibujarSpriteEnEscena2D(roca, (Rectangle){ 0, 0, (float)roca.width, (float)roca.height }, (float)ancho * 0.91f, (float)horizonteY + 84.0f, 56.0f, 56.0f, false, WHITE);
    }
}

/* Dibuja el emblema pixelado de Scrollbit en pantalla. */
void DibujarEmblemaScrollbit(int cx, int cy, int px, float alfa, float pulso)
{
    Color tinta = Fade((Color){ 238, 240, 244, 255 }, alfa);
    Color dorado = Fade((Color){ 245, 178, 38, 255 }, alfa * (0.75f + 0.25f * pulso));

    int bloques[8][4] = {
        { -5, -11, 10, 3 },
        { -4,  -8,  8, 1 },
        { -3,  -6,  6, 3 },
        { -4,  -3,  8, 2 },
        { -5,  -1, 10, 2 },
        { -4,   1,  8, 2 },
        { -3,   3,  6, 2 },
        { -2,   5,  4, 2 }
    };
    for (int i = 0; i < 8; i++)
    {
        DrawRectangle(cx + bloques[i][0] * px, cy + bloques[i][1] * px, bloques[i][2] * px, bloques[i][3] * px, tinta);
    }

    DrawRectangle(cx - px / 2, cy - 2 * px, px, 7 * px, (Color){ 18, 20, 26, 255 });
    DrawRectangle(cx - px, cy - px, 2 * px, 2 * px, (Color){ 18, 20, 26, 255 });

    DrawRectangle(cx - 3 * px, cy + 8 * px, px, px, tinta);
    DrawRectangle(cx + px, cy + 9 * px, px, px, dorado);
    DrawRectangle(cx - px, cy + 10 * px, px, px, tinta);
}

/* Dibuja un rectangulo desplazado y rotado respecto al centro (cx, cy). */
void DibujarPixelRotado(float cx, float cy, float cosA, float sinA, float anguloGrados, float lx, float ly, float w, float h, Color color)
{
    float wx = cx + lx * cosA - ly * sinA;
    float wy = cy + lx * sinA + ly * cosA;
    DrawRectanglePro(
        (Rectangle){ wx, wy, w, h },
        (Vector2){ w * 0.5f, h * 0.5f },
        anguloGrados,
        color
    );
}

/* Dibuja el logo animado del pergamino con runas y chispas en el menu principal. */
void DibujarLogoPergaminoScrollbound(int cx, int cy, float tiempo, float pulso)
{
    float flotarY = sinf(tiempo * 2.6f) * 5.0f;
    float anguloGrados = 36.0f + sinf(tiempo * 1.3f) * 1.8f;
    float angulo = anguloGrados * DEG2RAD;
    float cosA = cosf(angulo);
    float sinA = sinf(angulo);
    float px = 4.0f;

    float baseX = (float)cx;
    float baseY = (float)cy + flotarY;

    DrawCircleGradient(
        (Vector2){ baseX, baseY },
        64.0f + pulso * 8.0f,
        Fade((Color){ 245, 190, 60, 255 }, 0.14f + 0.06f * pulso),
        BLANK
    );

    Color bordeOscuro = (Color){ 36, 31, 27, 255 };
    Color sombraPergamino = (Color){ 176, 163, 138, 255 };
    Color pergaminoMedio = (Color){ 214, 203, 180, 255 };
    Color pergaminoClaro = (Color){ 244, 239, 224, 255 };
    Color interiorRollo = (Color){ 112, 99, 80, 255 };
    Color runaBrillante = Fade((Color){ 255, 196, 38, 255 }, 0.82f + 0.18f * pulso);
    Color runaTenue = Fade((Color){ 235, 158, 28, 255 }, 0.65f + 0.25f * pulso);

    float anchoCuerpo = 11.0f * px;
    float altoCuerpo = 7.0f * px;

    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, 0.0f, 0.0f, anchoCuerpo + 2.0f * px, altoCuerpo + 2.0f * px, bordeOscuro);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, 0.0f, 0.0f, anchoCuerpo, altoCuerpo, pergaminoClaro);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, 0.0f, altoCuerpo * 0.34f, anchoCuerpo, altoCuerpo * 0.28f, sombraPergamino);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, 0.0f, -altoCuerpo * 0.38f, anchoCuerpo, px * 0.8f, pergaminoMedio);

    float xIzq = -anchoCuerpo * 0.5f - px * 0.5f;
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xIzq, 0.0f, 3.0f * px, altoCuerpo + 2.5f * px, bordeOscuro);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xIzq, 0.0f, 2.2f * px, altoCuerpo + px, pergaminoMedio);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xIzq - 0.2f * px, 0.2f * px, 1.2f * px, altoCuerpo * 0.52f, interiorRollo);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xIzq + 0.2f * px, -0.3f * px, 0.7f * px, altoCuerpo * 0.25f, sombraPergamino);

    float xDer = anchoCuerpo * 0.5f + px * 0.5f;
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xDer, 0.0f, 2.6f * px, altoCuerpo + 2.0f * px, bordeOscuro);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xDer, 0.0f, 1.8f * px, altoCuerpo + 0.5f * px, pergaminoMedio);
    DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, xDer + 0.3f * px, 0.0f, 0.6f * px, altoCuerpo * 0.75f, sombraPergamino);

    for (int i = -4; i <= 4; i++)
    {
        float rx = i * (2.1f * px);
        float ry = ((i % 2 == 0) ? -0.6f : 0.5f) * px;
        Color cRuna = (abs(i) % 2 == 0) ? runaBrillante : runaTenue;

        DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, rx, ry, px * 0.85f, px * 0.85f, cRuna);
        DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, rx + px * 0.55f, ry - px * 0.45f, px * 0.55f, px * 0.55f, cRuna);
    }

    float fase = tiempo * 3.4f;
    float s1 = sinf(fase) * 3.0f;
    float s2 = cosf(fase * 0.85f) * 3.0f;
    Color chispa = Fade((Color){ 255, 204, 58, 255 }, 0.55f + 0.45f * pulso);

    float offsetsChispas[8][4] = {
        { xIzq - 3.5f * px,  1.5f * px + s1 * 0.4f, 0.80f, 1.0f },
        { xIzq - 2.2f * px,  3.6f * px + s2 * 0.4f, 0.70f, 0.0f },
        { xIzq - 4.8f * px,  3.2f * px - s1 * 0.4f, 0.60f, 1.0f },
        { xIzq - 1.8f * px, -2.6f * px - s2 * 0.4f, 0.65f, 1.0f },
        { -2.0f * px,       -5.8f * px + s1 * 0.35f, 0.70f, 1.0f },
        { xDer + 2.2f * px, -4.4f * px + s2 * 0.35f, 0.75f, 1.0f },
        { xDer + 3.4f * px, -1.2f * px - s1 * 0.35f, 0.65f, 0.0f },
        { xDer + 2.8f * px,  2.2f * px + s2 * 0.35f, 0.60f, 1.0f }
    };
    for (int i = 0; i < 8; i++)
    {
        float tam = px * offsetsChispas[i][2];
        Color c = (offsetsChispas[i][3] > 0.5f) ? chispa : runaTenue;
        DibujarPixelRotado(baseX, baseY, cosA, sinA, anguloGrados, offsetsChispas[i][0], offsetsChispas[i][1], tam, tam, c);
    }
}

/* Dibuja la pantalla de presentacion del emblema de Scrollbit. */
void DibujarIntroLogo(const DatosIntro *intro, int screenWidth, int screenHeight)
{
    float t = intro->tiempo;
    float alfa = fminf(1.0f, t / 1.0f);
    if (t > DURACION_INTRO_LOGO - 0.8f)
    {
        alfa = fmaxf(0.0f, (DURACION_INTRO_LOGO - t) / 0.8f);
    }

    float pulso = 0.5f + 0.5f * sinf(t * 5.0f);
    int cx = screenWidth / 2;
    int cy = screenHeight / 2 - 55;

    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 16, 20, 28, 255 });
    for (int y = 0; y < screenHeight; y += 6)
    {
        DrawRectangle(0, y, screenWidth, 2, Fade(BLACK, 0.25f));
    }

    DibujarEmblemaScrollbit(cx, cy, 12, alfa, pulso);

    const char *marca = "SCROLLBIT";
    DrawText(marca, cx - MeasureText(marca, 54) / 2, cy + 145, 54, Fade(WHITE, alfa));

    const char *presenta = "PRESENTA";
    float alfaPresenta = fmaxf(0.0f, fminf(1.0f, (t - 0.75f) / 0.8f)) * alfa;
    DrawText(presenta, cx - MeasureText(presenta, 28) / 2, cy + 208, 28, Fade((Color){ 155, 225, 95, 255 }, alfaPresenta));

    const char *saltar = "ENTER / ESPACIO / C: Saltar al menu";
    DrawText(saltar, screenWidth - MeasureText(saltar, 18) - 24, screenHeight - 32, 18, Fade(LIGHTGRAY, 0.7f));
}

/* Dibuja una criatura de la batalla introductoria con su sombra. */
void DibujarCriaturaIntro(const Criatura *c, float x, float y, float tam, bool invertido)
{
    DrawEllipse((int)(x + tam * 0.50f), (int)(y + tam + 8.0f), tam * 0.44f, tam * 0.14f, Fade(BLACK, 0.42f));
    DibujarCriaturaTextura(c->especie, c->variante, (Rectangle){ x, y, tam, tam }, invertido, WHITE);
}

/* Calcula el desplazamiento de embestida y sacudida de una fase del duelo introductorio. */
bool CalcularImpactoFaseIntro(
    float t,
    float inicio,
    float duracion,
    float *posX,
    float *posY,
    float despX,
    float despY,
    float *shakeX
)
{
    float p = sinf(((t - inicio) / duracion) * PI);
    *posX += p * despX;
    *posY += p * despY;
    if (p > 0.72f)
    {
        *shakeX = sinf(t * 45.0f) * 6.0f;
        return true;
    }
    return false;
}

/* Dibuja la animacion de batalla previa al menu principal. */
void DibujarIntroBatalla(const DatosIntro *intro, int screenWidth, int screenHeight)
{
    float t = intro->tiempo;
    int franjaH = 95;
    int escenaTop = franjaH;
    int escenaH = screenHeight - franjaH * 2;

    DibujarFondoPraderaTextura(escenaTop, screenWidth, escenaH, true);
    for (int r = 0; r < 6; r++)
    {
        float rx = fmodf(180.0f + r * 280.0f + t * 28.0f, (float)screenWidth + 200.0f) - 100.0f;
        DrawRectangle((int)rx, escenaTop + 55, 24, 110, Fade(WHITE, 0.12f));
    }

    float ax = screenWidth * 0.21f;
    float ay = escenaTop + escenaH * 0.44f + sinf(t * 2.4f) * 5.0f;
    float bx = screenWidth * 0.66f;
    float by = escenaTop + escenaH * 0.48f + cosf(t * 2.6f) * 5.0f;
    float shakeX = 0.0f;
    float shakeY = 0.0f;
    bool mostrarImpacto = false;
    float impactX = 0.0f;
    float impactY = 0.0f;

    if (t >= 1.6f && t < 4.5f)
    {
        if (CalcularImpactoFaseIntro(t, 1.6f, 2.9f, &ax, &ay, 155.0f, -22.0f, &shakeX))
        {
            mostrarImpacto = true;
            impactX = bx - 10.0f;
            impactY = by + 70.0f;
        }
    }
    else if (t >= 4.8f && t < 7.8f)
    {
        if (CalcularImpactoFaseIntro(t, 4.8f, 3.0f, &bx, &by, -165.0f, -18.0f, &shakeX))
        {
            mostrarImpacto = true;
            impactX = ax + 145.0f;
            impactY = ay + 70.0f;
            shakeY = sinf(t * 42.0f) * 4.0f;
        }
    }
    else if (t >= 8.0f)
    {
        float p = sinf(((t - 8.0f) / 2.5f) * PI);
        ax += p * 95.0f;
        bx -= p * 95.0f;
        if (p > 0.68f)
        {
            mostrarImpacto = true;
            impactX = (ax + bx + 130.0f) * 0.5f;
            impactY = (ay + by) * 0.5f + 70.0f;
            shakeX = sinf(t * 50.0f) * 5.0f;
        }
    }

    DibujarCriaturaIntro(&intro->criaturaA, ax + shakeX, ay + shakeY, 155.0f, false);
    DibujarCriaturaIntro(&intro->criaturaB, bx + shakeX, by + shakeY, 145.0f, false);

    if (mostrarImpacto)
    {
        DrawCircle((int)(impactX + shakeX), (int)(impactY + shakeY), 44.0f, Fade(YELLOW, 0.55f));
        DrawCircleLines((int)(impactX + shakeX), (int)(impactY + shakeY), 62.0f, ORANGE);
    }

    DrawRectangle(0, 0, screenWidth, franjaH, BLACK);
    DrawRectangle(0, screenHeight - franjaH, screenWidth, franjaH, BLACK);

    const char *saltar = "ENTER / ESPACIO / C: Ir al menu principal";
    DrawText(saltar, screenWidth - MeasureText(saltar, 18) - 32, screenHeight - 34, 18, LIGHTGRAY);
}

/* Dibuja el menu principal con el logo, el fondo y los botones de inicio. */
void DibujarMenuPrincipal(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    const char *opciones[NUM_OPCIONES_PRINCIPAL] = { "Partida Nueva", "Cargar Partida", "Salir" };
    float t = (float)GetTime();
    float pulso = 0.5f + 0.5f * sinf(t * 3.0f);

    DibujarFondoPraderaTextura(0, screenWidth, screenHeight, true);
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade((Color){ 12, 18, 28, 255 }, 0.62f));

    for (int i = 0; i < 18; i++)
    {
        float px = fmodf(i * 115.0f + t * 22.0f, (float)screenWidth);
        float py = 90.0f + fmodf(i * 67.0f + sinf(t + i) * 18.0f, (float)(screenHeight - 240));
        DrawCircle((int)px, (int)py, 3.0f, Fade(GOLD, 0.45f));
    }

    DibujarLogoPergaminoScrollbound(screenWidth / 2, 130, t, pulso);

    int cintaW = 540;
    DibujarCintaUI(4, (Rectangle){ (float)(screenWidth / 2 - cintaW / 2), 218.0f, (float)cintaW, 86.0f }, WHITE);
    const char *titulo = "SCROLLBOUND";
    int xTitulo = screenWidth / 2 - MeasureText(titulo, 56) / 2;
    DrawText(titulo, xTitulo + 3, 236, 56, BLACK);
    DrawText(titulo, xTitulo, 233, 56, WHITE);

    const char *subtitulo = "Desarrollado por Scrollbit";
    DrawText(subtitulo, screenWidth / 2 - MeasureText(subtitulo, 22) / 2, 318, 22, RAYWHITE);

    int cajaX = screenWidth / 2 - 225;
    int cajaY = 365;
    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ (float)cajaX, (float)cajaY, 450.0f, 250.0f }, 22.0f, WHITE);

    for (int i = 0; i < NUM_OPCIONES_PRINCIPAL; i++)
    {
        int oy = cajaY + 30 + i * 66;
        bool sel = (i == j->cursorPrincipal);
        DibujarPanelUI(sel ? UI_BOTON_AZUL_SEL : UI_BOTON_AZUL, (Rectangle){ (float)(cajaX + 34), (float)oy, 382.0f, 52.0f }, 14.0f, WHITE);
        DrawText(TextFormat("%s %s", sel ? ">" : " ", opciones[i]), cajaX + 64, oy + 12, 26, sel ? GOLD : WHITE);
    }

    const char *controlesMenu = "ARRIBA / ABAJO o W / S: Mover   |   C / ENTER: Seleccionar";
    DrawText(controlesMenu, screenWidth / 2 - MeasureText(controlesMenu, 20) / 2, screenHeight - 52, 20, WHITE);
}

/* Dibuja la pantalla de encuentro salvaje con datos de especie, vida y captura. */
void DibujarEncuentroJuego(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    const DatosEncuentro *e = &j->encuentro;
    const Criatura *c = &e->salvaje;
    int panelW = 680;
    int panelH = 490;
    int px = (screenWidth - panelW) / 2;
    int py = (screenHeight - panelH) / 2;
    int rx = screenWidth / 2 - 90;

    DibujarFondoPraderaTextura(0, screenWidth, screenHeight, false);
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.55f));
    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ (float)px, (float)py, (float)panelW, (float)panelH }, 22.0f, WHITE);
    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)(px + 30), (float)(py + 235), (float)(panelW - 60), 220.0f }, 16.0f, WHITE);

    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)rx, (float)(py + 28), 184.0f, 188.0f }, 14.0f, WHITE);
    DibujarCriaturaTextura(c->especie, c->variante, (Rectangle){ (float)(rx + 12), (float)(py + 40), 160.0f, 164.0f }, false, WHITE);
    if (c->variante > 0)
    {
        Color marco = (c->variante == 1) ? SKYBLUE : ((c->variante == 2) ? YELLOW : RED);
        DrawRectangleLinesEx((Rectangle){ (float)rx, (float)(py + 28), 184.0f, 188.0f }, 4.0f, marco);
    }

    char rangoLetra = "EDCBAS"[ESPECIES[c->especie].rango];
    DrawText(TextFormat("%s %s  (rango %c)", NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, rangoLetra), px + 60, py + 255, 28, WHITE);

    float fraccion = (c->hpMax > 0) ? ((float)c->hp / (float)c->hpMax) : 0.0f;
    Color colorBarra = (fraccion > 0.5f) ? GREEN : ((fraccion > 0.25f) ? ORANGE : RED);
    DibujarBarraHp(px + 60, py + 294, 440, 22, c->hp, c->hpMax, colorBarra);
    DrawText(TextFormat("HP %d / %d  |  ATK %d  DEF %d  VEL %d", c->hp, c->hpMax, c->ataque, c->defensa, c->velocidad), px + 60, py + 324, 20, LIGHTGRAY);

    int probPct = (int)(ProbabilidadCaptura(c, j->eventos.inventario.pergaminos) * 100.0f);
    DrawText(TextFormat("Pergaminos: %d  |  Prob. captura: %d%%", j->eventos.inventario.pergaminos, probPct), px + 60, py + 356, 22, SKYBLUE);
    DrawText(e->mensaje, px + 60, py + 388, 20, GOLD);
    DrawText("ENTER: Combate  |  C / F: Lanzar pergamino  |  ESC / ESPACIO: Huir", px + 60, py + 422, 18, WHITE);
}

/* Dibuja la interfaz de combate por turnos (duelo normal o jefe 3v3). */
void DibujarCombateJuego(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    const DatosCombate *cb = &j->combate;
    const Coleccion *col = &j->eventos.coleccion;
    const Criatura *rival = &cb->salvaje;
    const Criatura *aliada = (cb->idxCriaturaJugador >= 0 && cb->idxCriaturaJugador < col->total) ? &col->lista[cb->idxCriaturaJugador] : NULL;

    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 24, 28, 36, 255 });
    DibujarCintaUI(cb->esCombateJefe ? 2 : 0, (Rectangle){ 96.0f, 16.0f, 488.0f, 52.0f }, WHITE);
    DrawText(cb->combateTerminado ? "COMBATE FINALIZADO" : TextFormat("TURNO %d  |  %s", cb->turno, cb->esCombateJefe ? "JEFE 3v3" : "DUELO 1v1"), 136, 30, 22, WHITE);

    if (cb->esCombateJefe)
    {
        int espacioCentro = (screenWidth - 550) - 595;
        if (espacioCentro >= 240)
        {
            int cajaW = 260;
            int cajaH = 380;
            int cajaX = 595 + (espacioCentro - cajaW) / 2;
            int cajaY = 78;
            DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)cajaX, (float)cajaY, (float)cajaW, (float)cajaH }, 16.0f, WHITE);
            DrawText("EL VILLANO", cajaX + (cajaW - MeasureText("EL VILLANO", 20)) / 2, cajaY + 14, 20, GOLD);
            DibujarVillanoEnCombate(cajaX + 18, cajaY + 38, cajaW - 36, cajaH - 76);
            const char *etiquetaExp = TextFormat("Expresion: %s", ObtenerExpresionVillanoActual());
            DrawText(etiquetaExp, cajaX + (cajaW - MeasureText(etiquetaExp, 18)) / 2, cajaY + cajaH - 30, 18, SKYBLUE);
        }
        else
        {
            DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ 130.0f, 74.0f, 420.0f, 176.0f }, 16.0f, WHITE);
            DibujarVillanoEnCombate(148, 82, 118, 160);
            DrawText("EL VILLANO", 288, 118, 22, GOLD);
            const char *etiquetaExp = TextFormat("Expresion: %s", ObtenerExpresionVillanoActual());
            DrawText(etiquetaExp, 288, 158, 20, SKYBLUE);
        }
    }

    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)(screenWidth - 540), 80.0f, 440.0f, 180.0f }, 16.0f, WHITE);
    DrawText(TextFormat("Rival (%d/%d): %s %s", cb->idxRivalActivo + 1, cb->totalRivales, NOMBRE_VARIANTE[rival->variante], ESPECIES[rival->especie].nombre), screenWidth - 515, 100, 22, WHITE);
    DibujarBarraHp(screenWidth - 515, 136, 240, 24, rival->hp, rival->hpMax, RED);
    DrawText(TextFormat("HP %d/%d  ATK %d\nDEF %d  VEL %d", rival->hp, rival->hpMax, rival->ataque, rival->defensa, rival->velocidad), screenWidth - 515, 170, 19, LIGHTGRAY);
    DibujarCriaturaTextura(rival->especie, rival->variante, (Rectangle){ (float)(screenWidth - 252), 118.0f, 128.0f, 128.0f }, false, WHITE);

    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ 100.0f, 260.0f, 480.0f, 190.0f }, 16.0f, WHITE);
    if (aliada != NULL)
    {
        DrawText(TextFormat("Tu equipo: %s %s (Nv.%d)", NOMBRE_VARIANTE[aliada->variante], ESPECIES[aliada->especie].nombre, aliada->nivel), 125, 280, 22, WHITE);
        DibujarBarraHp(125, 316, 275, 24, aliada->hp, aliada->hpMax, GREEN);
        DrawText(TextFormat("HP %d/%d  ATK %d  DEF %d  VEL %d", aliada->hp, aliada->hpMax, aliada->ataque, aliada->defensa, aliada->velocidad), 125, 350, 19, LIGHTGRAY);
        DrawText(TextFormat("Pociones: %d  |  Pergaminos: %d", j->eventos.inventario.pociones, j->eventos.inventario.pergaminos), 125, 386, 19, SKYBLUE);
        DibujarCriaturaTextura(aliada->especie, aliada->variante, (Rectangle){ 425.0f, 298.0f, 130.0f, 130.0f }, true, WHITE);
    }

    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ (float)(screenWidth - 540), 275.0f, 440.0f, 265.0f }, 18.0f, WHITE);
    if (!cb->eligiendoCambio)
    {
        for (int i = 0; i < NUM_ACCIONES_COMBATE; i++)
        {
            bool sel = (i == cb->cursorAccion);
            int y = 294 + i * 46;
            DibujarPanelUI(sel ? UI_BOTON_AZUL_SEL : UI_BOTON_AZUL, (Rectangle){ (float)(screenWidth - 516), (float)y, 392.0f, 40.0f }, 10.0f, WHITE);
            DrawText(TextFormat("%s %s", sel ? ">" : " ", ACCIONES_COMBATE[i]), screenWidth - 498, y + 9, 21, sel ? GOLD : WHITE);
        }
    }
    else
    {
        DrawText("Elige criatura para cambiar:", screenWidth - 510, 294, 22, GOLD);
        for (int i = 0; i < MAX_EQUIPO; i++)
        {
            bool sel = (i == cb->cursorCambio);
            int idx = col->equipo[i];
            int y = 336 + i * 58;
            DibujarPanelUI(sel ? UI_BOTON_AZUL_SEL : UI_BOTON_AZUL, (Rectangle){ (float)(screenWidth - 516), (float)y, 392.0f, 48.0f }, 10.0f, WHITE);
            if (idx >= 0 && idx < col->total)
            {
                const Criatura *c = &col->lista[idx];
                const char *marca = (idx == cb->idxCriaturaJugador) ? " [ACTIVA]" : "";
                DrawText(TextFormat("%s Slot %d: %s (%d/%d)%s", sel ? ">" : " ", i + 1, ESPECIES[c->especie].nombre, c->hp, c->hpMax, marca), screenWidth - 500, y + 13, 19, sel ? GOLD : WHITE);
            }
            else
            {
                DrawText(TextFormat("%s Slot %d: (Vacio)", sel ? ">" : " ", i + 1), screenWidth - 500, y + 13, 19, sel ? GOLD : LIGHTGRAY);
            }
        }
    }

    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ 100.0f, (float)(screenHeight - 185), (float)(screenWidth - 200), 135.0f }, 16.0f, WHITE);
    DrawText(cb->mensaje, 128, screenHeight - 164, 22, GOLD);
    DrawText(cb->detalleTurno, 128, screenHeight - 124, 22, SKYBLUE);
    DrawText("ARRIBA/ABAJO: Elegir  |  C / ENTER: Confirmar  |  ESC: Cancelar / Huir", 128, screenHeight - 82, 19, LIGHTGRAY);
}

/* Dibuja la interfaz de la tienda para comprar objetos o vender drops. */
void DibujarTiendaJuego(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    const Inventario *inv = &j->eventos.inventario;
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.85f));
    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ 190.0f, 80.0f, (float)(screenWidth - 380), (float)(screenHeight - 160) }, 22.0f, WHITE);

    DibujarCintaUI(4, (Rectangle){ 230.0f, 100.0f, (float)(screenWidth - 460), 48.0f }, WHITE);
    DrawText("TIENDA DEL GREMIO - INVOCADOR", 265, 111, 26, WHITE);
    DrawText(TextFormat("Monedas: %d | Pergaminos: %d | Pociones: %d | Mana: %d | Drops: %d", inv->monedas, inv->pergaminos, inv->pociones, inv->fragmentosMana, inv->dropsVendibles), 240, 158, 20, GOLD);

    for (int i = 0; i < NUM_TIENDA_ITEMS; i++)
    {
        int y = 198 + i * 86;
        bool sel = (i == j->cursorTienda);
        DibujarPanelUI(sel ? UI_BOTON_AZUL_SEL : UI_PANEL_PAPEL_ESP, (Rectangle){ 240.0f, (float)y, (float)(screenWidth - 480), 76.0f }, 14.0f, WHITE);
        const char *verbo = (TIENDA_ITEMS[i].tipoItem == 4) ? "Vender por" : "Precio:";
        DrawText(TextFormat("%s %s  -  %s %d monedas", sel ? ">" : " ", TIENDA_ITEMS[i].nombre, verbo, TIENDA_ITEMS[i].precio), 264, y + 12, 22, sel ? GOLD : WHITE);
        DrawText(TIENDA_ITEMS[i].descripcion, 264, y + 42, 18, LIGHTGRAY);
    }

    DrawText("ARRIBA/ABAJO: Seleccionar  |  C / ENTER: Confirmar  |  ESC: Salir", 240, screenHeight - 125, 20, GOLD);
}

/* Calcula el primer indice visible de una lista desplazable segun el cursor. */
int CalcularInicioScroll(int cursor, int maxVisibles)
{
    if (maxVisibles < 1)
    {
        return 0;
    }
    return (cursor >= maxVisibles) ? (cursor - maxVisibles + 1) : 0;
}

/* Dibuja una fila seleccionable estandar dentro de las pestanias del menu. */
void DibujarFilaMenu(int x, int y, int ancho, int alto, bool sel, const char *texto, Color colorNormal)
{
    DibujarPanelUI(sel ? UI_BOTON_AZUL_SEL : UI_PANEL_PAPEL_ESP, (Rectangle){ (float)x, (float)y, (float)ancho, (float)alto }, 10.0f, WHITE);
    if (sel)
    {
        DrawText(">", x + 16, y + (alto - 20) / 2, 20, GOLD);
    }
    DrawText(texto, x + 38, y + (alto - 20) / 2, 20, sel ? GOLD : colorNormal);
}

/* Dibuja el menu completo del invocador con sus cinco pestanias. */
void DibujarMenuJuego(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    const char *nombresPestana[TOTAL_PESTANAS] = { "Equipo", "Coleccion", "Inventario", "Mejora", "Desarrollador" };
    const Coleccion *col = &j->eventos.coleccion;
    const Inventario *inv = &j->eventos.inventario;
    int mx = 140;
    int my = 70;
    int mw = screenWidth - 280;
    int mh = screenHeight - 140;

    DrawRectangle(0, 0, screenWidth, screenHeight, Fade((Color){ 12, 16, 22, 255 }, 0.88f));
    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ (float)mx, (float)my, (float)mw, (float)mh }, 22.0f, WHITE);
    DibujarCintaUI(0, (Rectangle){ (float)(mx + 18), (float)(my + 16), (float)(mw - 36), 54.0f }, WHITE);
    const char *tituloMenu = "SCROLLBOUND  |  MENU DE INVOCADOR";
    const char *resumenRecursos = TextFormat(
        "Oro: %d   Mana: %d/%dG   Pergaminos: %d   Pociones: %d",
        inv->monedas,
        inv->fragmentosMana,
        inv->fragmentosManaGrandes,
        inv->pergaminos,
        inv->pociones
    );
    int anchoTitulo = MeasureText(tituloMenu, 22);
    int anchoRecursos = MeasureText(resumenRecursos, 19);
    int xRecursos = mx + mw - 60 - anchoRecursos;
    if (xRecursos < mx + 52 + anchoTitulo + 18)
    {
        xRecursos = mx + 52 + anchoTitulo + 18;
    }
    DrawText(tituloMenu, mx + 52, my + 30, 22, GOLD);
    DrawText(resumenRecursos, xRecursos, my + 32, 19, WHITE);

    int anchoTab = (mw - 60 - (TOTAL_PESTANAS - 1) * 14) / TOTAL_PESTANAS;
    if (anchoTab > 210) anchoTab = 210;
    for (int p = 0; p < TOTAL_PESTANAS; p++)
    {
        int px = mx + 30 + p * (anchoTab + 14);
        int py = my + 84;
        bool activa = (p == (int)j->pestanaMenu);
        DibujarPanelUI(activa ? UI_BOTON_AZUL_SEL : UI_BOTON_AZUL, (Rectangle){ (float)px, (float)py, (float)anchoTab, 44.0f }, 12.0f, WHITE);
        int anchoTexto = MeasureText(nombresPestana[p], 20);
        DrawText(nombresPestana[p], px + (anchoTab - anchoTexto) / 2, py + 11, 20, activa ? GOLD : WHITE);
    }

    int contenidoY = my + 146;
    if (j->pestanaMenu == PESTANA_EQUIPO)
    {
        DrawText(TextFormat("Equipo Activo (%d / %d)  -  El Slot 1 lidera el combate", col->numEquipo, MAX_EQUIPO), mx + 30, contenidoY, 22, WHITE);
        for (int i = 0; i < MAX_EQUIPO; i++)
        {
            int idx = col->equipo[i];
            int y = contenidoY + 40 + i * 102;
            bool sel = (i == j->cursorMenu);
            bool marcadoSwap = (i == j->slotOrigenSwap);
            DibujarPanelUI(marcadoSwap ? UI_BOTON_ROJO_SEL : (sel ? UI_BOTON_AZUL_SEL : UI_PANEL_PAPEL_ESP), (Rectangle){ (float)(mx + 30), (float)y, (float)(mw - 60), 86.0f }, 12.0f, WHITE);

            if (idx >= 0 && idx < col->total)
            {
                const Criatura *c = &col->lista[idx];
                char rangoLetra = "EDCBAS"[ESPECIES[c->especie].rango];
                float fracHp = (c->hpMax > 0) ? ((float)c->hp / (float)c->hpMax) : 0.0f;
                DrawText(
                    TextFormat("%s SLOT %d: %s %s Nv.%d [Rango %c]%s", sel ? ">" : " ", i + 1, NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, c->nivel, rangoLetra, marcadoSwap ? "  [SELECCIONADO PARA MOVER]" : ""),
                    mx + 50,
                    y + 12,
                    22,
                    sel ? GOLD : WHITE
                );
                DibujarBarraHp(mx + 50, y + 44, 240, 14, c->hp, c->hpMax, (fracHp > 0.35f) ? GREEN : RED);
                DrawText(TextFormat("HP %d/%d   ATK %d   DEF %d   VEL %d", c->hp, c->hpMax, c->ataque, c->defensa, c->velocidad), mx + 310, y + 41, 20, LIGHTGRAY);
                DibujarCriaturaTextura(c->especie, c->variante, (Rectangle){ (float)(mx + mw - 122), (float)(y + 10), 66.0f, 66.0f }, false, WHITE);
            }
            else
            {
                DrawText(TextFormat("%s SLOT %d: (Vacio)%s", sel ? ">" : " ", i + 1, marcadoSwap ? "  [SELECCIONADO PARA MOVER]" : ""), mx + 50, y + 30, 22, sel ? GOLD : GRAY);
            }
        }
    }
    else if (j->pestanaMenu == PESTANA_COLECCION)
    {
        DrawText(TextFormat("Criaturas en Coleccion (%d / %d)", col->total, MAX_COLECCION), mx + 30, contenidoY, 22, WHITE);
        int maxVisibles = (mh - 260) / 44;
        if (maxVisibles < 1) maxVisibles = 1;
        int inicio = CalcularInicioScroll(j->cursorMenu, maxVisibles);
        for (int i = inicio; i < col->total && (i - inicio) < maxVisibles; i++)
        {
            const Criatura *c = &col->lista[i];
            int y = contenidoY + 38 + (i - inicio) * 44;
            const char *textoFila = TextFormat(
                "#%d %s %s Nv.%d  |  HP %d/%d  |  ATK %d  DEF %d  VEL %d  %s",
                i + 1,
                NOMBRE_VARIANTE[c->variante],
                ESPECIES[c->especie].nombre,
                c->nivel,
                c->hp,
                c->hpMax,
                c->ataque,
                c->defensa,
                c->velocidad,
                ColeccionEnEquipo(col, i) ? "[EN EQUIPO]" : ""
            );
            DibujarFilaMenu(mx + 30, y, mw - 60, 38, i == j->cursorMenu, textoFila, WHITE);
        }
    }
    else if (j->pestanaMenu == PESTANA_INVENTARIO)
    {
        DrawText("Bolsa de Objetos y Recursos", mx + 30, contenidoY, 24, GOLD);
        DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)(mx + 30), (float)(contenidoY + 42), (float)(mw - 60), 270.0f }, 16.0f, WHITE);
        DrawText(TextFormat("Monedas de oro: %d", inv->monedas), mx + 52, contenidoY + 62, 24, GOLD);
        DrawText(TextFormat("Pergaminos de Captura: %d", inv->pergaminos), mx + 52, contenidoY + 104, 24, WHITE);
        DrawText(TextFormat("Pociones Basicas (+20 HP): %d", inv->pociones), mx + 52, contenidoY + 146, 24, WHITE);
        DrawText(TextFormat("Pergaminos de Defensa: %d", inv->pergaminosDefensa), mx + 52, contenidoY + 188, 24, SKYBLUE);
        DrawText(TextFormat("Fragmentos de Mana (Pequenios / Grandes): %d / %d", inv->fragmentosMana, inv->fragmentosManaGrandes), mx + 52, contenidoY + 230, 22, SKYBLUE);
        DrawText(TextFormat("Drops vendibles: %d", inv->dropsVendibles), mx + 52, contenidoY + 268, 22, LIGHTGRAY);
    }
    else if (j->pestanaMenu == PESTANA_MEJORA)
    {
        DrawText(
            TextFormat("Mejora de Criaturas  |  Fragmentos pequenios: %d  |  Fragmentos grandes (puntos): %d", inv->fragmentosMana, inv->fragmentosManaGrandes),
            mx + 30,
            contenidoY,
            22,
            SKYBLUE
        );

        if (j->criaturaMejora >= 0 && j->criaturaMejora < col->total)
        {
            const Criatura *c = &col->lista[j->criaturaMejora];
            DrawText(
                TextFormat("Mejorando a: %s %s (Nv.%d)", NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, c->nivel),
                mx + 30,
                contenidoY + 38,
                22,
                GOLD
            );
            const char *nombresStat[5] = {
                "Subir HP Max (+5)",
                "Subir Ataque (+2)",
                "Subir Defensa (+2)",
                "Subir Velocidad (+2)",
                "Volver a la lista de criaturas"
            };
            for (int i = 0; i < 5; i++)
            {
                int y = contenidoY + 80 + i * 52;
                bool sel = (i == j->cursorMenu);
                const char *textoStat = nombresStat[i];
                if (i == 0)
                {
                    textoStat = TextFormat("%s  [Actual: %d/%d]", nombresStat[i], c->hp, c->hpMax);
                }
                else if (i < 4)
                {
                    int val = (i == 1) ? c->ataque : ((i == 2) ? c->defensa : c->velocidad);
                    textoStat = TextFormat("%s  [Actual: %d]", nombresStat[i], val);
                }
                DibujarFilaMenu(mx + 30, y, mw - 60, 42, sel, textoStat, WHITE);
            }
        }
        else
        {
            int maxVisibles = (mh - 260) / 44;
            if (maxVisibles < 1) maxVisibles = 1;
            int totalOpciones = 1 + col->total;
            int inicio = CalcularInicioScroll(j->cursorMenu, maxVisibles);
            for (int i = inicio; i < totalOpciones && (i - inicio) < maxVisibles; i++)
            {
                int y = contenidoY + 38 + (i - inicio) * 44;
                bool sel = (i == j->cursorMenu);
                if (i == 0)
                {
                    DibujarFilaMenu(
                        mx + 30,
                        y,
                        mw - 60,
                        38,
                        sel,
                        TextFormat("Combinar 4 fragmentos pequenios -> 1 fragmento grande (%d disponibles)", inv->fragmentosMana),
                        GREEN
                    );
                }
                else
                {
                    const Criatura *c = &col->lista[i - 1];
                    DibujarFilaMenu(
                        mx + 30,
                        y,
                        mw - 60,
                        38,
                        sel,
                        TextFormat("#%d %s %s Nv.%d  |  HP %d/%d  ATK %d  DEF %d  VEL %d", i, NOMBRE_VARIANTE[c->variante], ESPECIES[c->especie].nombre, c->nivel, c->hp, c->hpMax, c->ataque, c->defensa, c->velocidad),
                        WHITE
                    );
                }
            }
        }
    }
    else
    {
        if (!j->modoDesarrollador)
        {
            DrawText("Modo Desarrollador", mx + 30, contenidoY, 24, GOLD);
            DibujarPanelUI(UI_BOTON_ROJO, (Rectangle){ (float)(mx + 30), (float)(contenidoY + 44), (float)(mw - 60), 48.0f }, 12.0f, WHITE);
            DrawText("> Modo Desarrollador: DESACTIVADO  (C / ENTER: Activar)", mx + 50, contenidoY + 56, 22, GOLD);
            DrawText("Cuando esta desactivado, F1, el teletransporte y el panel de pruebas no funcionan.", mx + 30, contenidoY + 114, 20, LIGHTGRAY);
        }
        else if (j->devEligiendoCriatura)
        {
            DrawText(TextFormat("Dar Criatura  (Casillero: %d / %d)", col->total, MAX_COLECCION), mx + 30, contenidoY, 22, GOLD);
            int maxVisibles = (mh - 260) / 42;
            if (maxVisibles < 1) maxVisibles = 1;
            int totalOpciones = TOTAL_ESPECIES + 1;
            int inicio = CalcularInicioScroll(j->cursorMenu, maxVisibles);
            for (int i = inicio; i < totalOpciones && (i - inicio) < maxVisibles; i++)
            {
                int y = contenidoY + 38 + (i - inicio) * 42;
                bool sel = (i == j->cursorMenu);
                if (i == TOTAL_ESPECIES)
                {
                    DibujarFilaMenu(mx + 30, y, mw - 60, 36, sel, "Volver", SKYBLUE);
                }
                else
                {
                    const EspecieInfo *sp = &ESPECIES[i];
                    DibujarFilaMenu(
                        mx + 30,
                        y,
                        mw - 60,
                        36,
                        sel,
                        TextFormat("%s  |  HP %d  ATK %d  DEF %d  VEL %d", sp->nombre, sp->hpBase, sp->ataqueBase, sp->defensaBase, sp->velocidadBase),
                        WHITE
                    );
                }
            }
        }
        else
        {
            DrawText("Panel Desarrollador  (F1: Hitboxes | ESPACIO: Teletransporte a Casa)", mx + 30, contenidoY, 22, GOLD);
            const char *nombresDev[11] = {
                "Modo Desarrollador: ACTIVADO (C / ENTER: Desactivar)",
                "Agregar Oro (+100)",
                "Agregar Fragmentos de Mana Pequenios (+4)",
                "Agregar Fragmentos de Mana Grandes (+1)",
                "Agregar Drops Vendibles (+1)",
                "Agregar Pociones Basicas (+1)",
                "Agregar Pergaminos de Captura (+1)",
                "Agregar Pergaminos de Defensa (+1)",
                "Dar Criatura (Equipo o Casillero)",
                "Alternar Permiso del Gremio",
                "Forzar Encuentro Salvaje (en zona con encuentros)"
            };
            int valoresDev[11] = {
                0,
                inv->monedas,
                inv->fragmentosMana,
                inv->fragmentosManaGrandes,
                inv->dropsVendibles,
                inv->pociones,
                inv->pergaminos,
                inv->pergaminosDefensa,
                col->total,
                j->eventos.banderas[BANDERA_PERMISO_GREMIO],
                0
            };
            int maxVisibles = (mh - 260) / 42;
            if (maxVisibles < 1) maxVisibles = 1;
            int inicio = CalcularInicioScroll(j->cursorMenu, maxVisibles);
            for (int i = inicio; i < 11 && (i - inicio) < maxVisibles; i++)
            {
                int y = contenidoY + 38 + (i - inicio) * 42;
                bool sel = (i == j->cursorMenu);
                const char *textoFila = nombresDev[i];
                if (i >= 1 && i <= 7)
                {
                    textoFila = TextFormat("%s  [Actual: %d]", nombresDev[i], valoresDev[i]);
                }
                else if (i == 8)
                {
                    textoFila = TextFormat("%s  [Total: %d/%d]", nombresDev[i], valoresDev[i], MAX_COLECCION);
                }
                else if (i == 9)
                {
                    textoFila = TextFormat("%s  [%s]", nombresDev[i], (valoresDev[i] != 0) ? "ACTIVO" : "INACTIVO");
                }
                DibujarFilaMenu(mx + 30, y, mw - 60, 36, sel, textoFila, WHITE);
            }
        }
    }

    DibujarPanelUI(UI_PANEL_PAPEL_ESP, (Rectangle){ (float)(mx + 16), (float)(my + mh - 62), (float)(mw - 32), 46.0f }, 12.0f, WHITE);
    const char *ayudaPie = "IZQ/DER: Pestana  |  F5: Guardar  |  F9: Cargar  |  M / ESC: Cerrar";
    if (j->pestanaMenu == PESTANA_EQUIPO)
    {
        ayudaPie = "ARRIBA/ABAJO: Slot  |  C/ENTER: Intercambiar slots  |  U: Curar slot (+20 HP)  |  M/ESC: Cerrar";
    }
    else if (j->pestanaMenu == PESTANA_COLECCION)
    {
        ayudaPie = "ARRIBA/ABAJO: Elegir  |  C/ENTER: Alternar equipo  |  U: Curar elegida (+20 HP)  |  M/ESC: Cerrar";
    }
    else if (j->pestanaMenu == PESTANA_MEJORA)
    {
        ayudaPie = (j->criaturaMejora >= 0)
            ? "ARRIBA/ABAJO: Elegir stat  |  C/ENTER: Gastar 1 fragmento grande  |  ESC: Volver"
            : "ARRIBA/ABAJO: Elegir  |  C/ENTER: Combinar fragmentos o elegir criatura  |  M/ESC: Cerrar";
    }
    else if (j->pestanaMenu == PESTANA_DESARROLLADOR)
    {
        ayudaPie = j->devEligiendoCriatura
            ? "ARRIBA/ABAJO: Especie  |  C/ENTER: Agregar criatura  |  ESC: Volver"
            : "ARRIBA/ABAJO: Opcion  |  C/ENTER: Ejecutar / Activar  |  M/ESC: Cerrar";
    }
    DrawText(ayudaPie, mx + 28, my + mh - 48, 19, GREEN);
}

/* Limita un valor flotante al intervalo [0, 1]. */
float LimitarCeroUno(float v)
{
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

/* Calcula una transicion suave entre 0 y 1 en el intervalo [inicio, fin]. */
float SuavizarPaso(float inicio, float fin, float x)
{
    float t = LimitarCeroUno((x - inicio) / (fin - inicio));
    return t * t * (3.0f - 2.0f * t);
}

/* Interpola linealmente dos vectores 2D segun el factor t en [0, 1]. */
Vector2 InterpVec2(Vector2 a, Vector2 b, float t)
{
    float s = LimitarCeroUno(t);
    return (Vector2){
        a.x + (b.x - a.x) * s,
        a.y + (b.y - a.y) * s
    };
}

/* Dibuja una criatura animada con rebote sencillo para las cinematicas. */
void DibujarCriatura2DCinematica(int especie, float piesX, float piesY, float tam, bool invertido, float fase)
{
    float salto = fabsf(sinf(fase)) * (tam * 0.14f);
    DrawEllipse((int)piesX, (int)piesY, tam * 0.42f, tam * 0.12f, Fade(BLACK, 0.35f));
    DibujarCriaturaTextura(especie, 0, (Rectangle){ piesX - tam * 0.5f, piesY - tam - salto, tam, tam }, invertido, WHITE);
}

/* Construye la camara fija base de 1280x720 escalada a la ventana actual. */
Camera2D ObtenerCamaraEstaticaCinematica(int screenWidth, int screenHeight)
{
    float escalaX = (float)screenWidth / 1280.0f;
    float escalaY = (float)screenHeight / 720.0f;
    Camera2D cam = { 0 };
    cam.offset = (Vector2){ (float)screenWidth * 0.5f, (float)screenHeight * 0.5f };
    cam.target = (Vector2){ 640.0f, 360.0f };
    cam.zoom = (escalaX > escalaY) ? escalaX : escalaY;
    return cam;
}

/* Dibuja la cinematica de inicio sobre el fondo estatico del gremio. */
void DibujarCinematicaInicio(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    float t = j->intro.tiempo;

    Texture2D texStone = ObtenerTexturaEntorno(TEX_ENT_STONE);
    Texture2D texWall = ObtenerTexturaEntorno(TEX_ENT_WALL);
    Texture2D texInvAtras = ObtenerTexturaJugador(SPRITE_DIR_ATRAS);
    Texture2D texInvDer = ObtenerTexturaJugador(SPRITE_DIR_DERECHA);
    Texture2D texGremio = ObtenerTexturaNpc(NPC_TEX_GREMIO);
    Texture2D texGuardia = ObtenerTexturaNpc(NPC_TEX_GUARDIA);

    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 20, 26, 38, 255 });

    Camera2D cam = ObtenerCamaraEstaticaCinematica(screenWidth, screenHeight);
    BeginMode2D(cam);

    /* Fondo unico y estatico del gremio (sin desplazamiento, zoom ni cortes de escena) */
    if (texStone.id != 0)
    {
        DibujarTexturaMosaico(texStone, (Rectangle){ 160, 0, 96, 96 }, (Rectangle){ -80.0f, 240.0f, 1440.0f, 520.0f }, 96.0f, (Color){ 215, 210, 205, 255 });
    }
    if (texWall.id != 0)
    {
        DibujarTexturaMosaico(texWall, (Rectangle){ 32, 192, 128, 64 }, (Rectangle){ -80.0f, -40.0f, 1440.0f, 295.0f }, 96.0f, (Color){ 200, 196, 204, 255 });
        DibujarTexturaMosaico(texWall, (Rectangle){ 32, 192, 128, 64 }, (Rectangle){ -80.0f, -40.0f, 150.0f, 800.0f }, 64.0f, (Color){ 175, 170, 180, 255 });
    }

    /* Vigas de madera fijas */
    Color vigaMadera = (Color){ 116, 72, 38, 255 };
    int pilaresX[4] = { 96, 450, 800, 1140 };
    for (int i = 0; i < 4; i++)
    {
        DrawRectangle(pilaresX[i], 72, 28, 185, vigaMadera);
        DrawRectangleLinesEx((Rectangle){ (float)pilaresX[i], 72.0f, 28.0f, 185.0f }, 2, DARKBROWN);
    }
    DrawRectangle(60, 90, 1160, 26, vigaMadera);
    DrawRectangleLinesEx((Rectangle){ 60.0f, 90.0f, 1160.0f, 26.0f }, 2, DARKBROWN);

    /* Salida derecha fija del gremio */
    DrawRectangle(1168, 250, 96, 175, (Color){ 24, 28, 36, 255 });
    DrawRectangleLinesEx((Rectangle){ 1168.0f, 250.0f, 96.0f, 175.0f }, 4, vigaMadera);

    /* Mostrador fijo a la izquierda y casillero fijo */
    if (texGremio.id != 0)
    {
        DibujarSpriteEnEscena2D(texGremio, (Rectangle){ 0, 0, (float)texGremio.width, (float)texGremio.height }, 255.0f, 345.0f, 56.0f, 84.0f, true, WHITE);
    }
    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ 135.0f, 330.0f, 240.0f, 58.0f }, 12.0f, WHITE);

    DibujarPanelUI(UI_PANEL_MADERA, (Rectangle){ 740.0f, 215.0f, 108.0f, 128.0f }, 12.0f, WHITE);
    DrawRectangle(756, 230, 76, 98, (Color){ 28, 22, 18, 255 });

    /* Solo los personajes cambian o se mueven sobre el fondo estatico */
    Texture2D texInv = (t < 3.6f) ? texInvAtras : texInvDer;
    float bobInv = (t < 4.4f) ? fabsf(sinf(t * 5.0f)) * 4.0f : 0.0f;
    DibujarSpriteEnEscena2D(texInv, (Rectangle){ 0, 0, (float)texInv.width, (float)texInv.height }, 265.0f, 455.0f - bobInv, 56.0f, 84.0f, true, WHITE);

    float vilX = 785.0f;
    float vilY = 122.0f;
    if (t >= 2.8f && t < 3.8f)
    {
        float pSalto = SuavizarPaso(2.8f, 3.8f, t);
        vilX = 785.0f + pSalto * 15.0f;
        vilY = 122.0f + pSalto * 246.0f - sinf(pSalto * PI) * 42.0f;
    }
    else if (t >= 3.8f && t < 8.8f)
    {
        vilX = 800.0f;
        vilY = 368.0f;
    }
    else if (t >= 8.8f)
    {
        float pHuye = SuavizarPaso(8.8f, 11.6f, t);
        vilX = 800.0f + pHuye * 560.0f;
        vilY = 368.0f;
    }
    DrawEllipse((int)vilX, (int)vilY, 26.0f, 9.0f, Fade(BLACK, 0.35f));
    DibujarVillanoEnCombate((int)(vilX - 38.0f), (int)(vilY - 102.0f), 76, 104);

    if (t >= 3.3f)
    {
        int tipos[5] = { ESPECIE_SLIME, ESPECIE_GOBLIN, ESPECIE_SABUESO, ESPECIE_SLIME, ESPECIE_GOBLIN };
        float sx[5] = { 794.0f, 804.0f, 810.0f, 788.0f, 818.0f };
        float sy[5] = { 338.0f, 344.0f, 340.0f, 348.0f, 346.0f };
        float cx[5] = { 540.0f, 650.0f, 820.0f, 600.0f, 895.0f };
        float cy[5] = { 500.0f, 445.0f, 535.0f, 420.0f, 470.0f };

        for (int i = 0; i < 5; i++)
        {
            float ret = (float)i * 0.18f;
            float pSuelta = SuavizarPaso(3.3f + ret, 5.4f + ret, t);
            float pHuye = SuavizarPaso(6.2f + ret, 9.2f + ret, t);
            Vector2 p = InterpVec2((Vector2){ sx[i], sy[i] }, (Vector2){ cx[i], cy[i] }, pSuelta);
            p = InterpVec2(p, (Vector2){ 1360.0f + (float)i * 40.0f, 370.0f + (float)i * 18.0f }, pHuye);
            if (pSuelta > 0.0f && pHuye < 0.99f)
            {
                DibujarCriatura2DCinematica(tipos[i], p.x, p.y, 44.0f, pHuye > 0.05f ? false : (i % 2 == 0), t * 8.0f + (float)i);
            }
        }
    }

    if (t >= 5.6f && texGuardia.id != 0)
    {
        float pGuard = SuavizarPaso(5.6f, 7.6f, t);
        Vector2 g1 = InterpVec2((Vector2){ -40.0f, 490.0f }, (Vector2){ 395.0f, 480.0f }, pGuard);
        Vector2 g2 = InterpVec2((Vector2){ -40.0f, 575.0f }, (Vector2){ 365.0f, 560.0f }, pGuard);
        float paso = (pGuard < 0.98f) ? fabsf(sinf(t * 9.0f)) * 5.0f : 0.0f;
        DibujarSpriteEnEscena2D(texGuardia, (Rectangle){ 0, 0, (float)texGuardia.width, (float)texGuardia.height }, g1.x, g1.y - paso, 56.0f, 84.0f, true, WHITE);
        DibujarSpriteEnEscena2D(texGuardia, (Rectangle){ 0, 0, (float)texGuardia.width, (float)texGuardia.height }, g2.x, g2.y - paso, 56.0f, 84.0f, true, WHITE);
    }

    if (t >= 8.7f)
    {
        float pIn = SuavizarPaso(8.7f, 10.2f, t);
        float pOut = SuavizarPaso(10.5f, 12.2f, t);
        Vector2 drag = InterpVec2((Vector2){ 880.0f, -120.0f }, (Vector2){ 860.0f, 235.0f }, pIn);
        drag = InterpVec2(drag, (Vector2){ 1440.0f, 110.0f }, pOut);
        float flota = sinf(t * 9.0f) * 8.0f;
        DibujarCriaturaTextura(ESPECIE_DRAGON, 0, (Rectangle){ drag.x - 115.0f, drag.y - 115.0f + flota, 230.0f, 230.0f }, pOut > 0.05f, WHITE);
    }

    EndMode2D();
}

/* Dibuja la cinematica final sobre el fondo estatico de la plaza y el gremio. */
void DibujarCinematicaFinal(const EstadoJuego *j, int screenWidth, int screenHeight)
{
    float t = j->intro.tiempo;

    Texture2D texStone = ObtenerTexturaEntorno(TEX_ENT_STONE);
    Texture2D texProps = ObtenerTexturaEntorno(TEX_ENT_PROPS);
    Texture2D texGremioEdif = ObtenerTexturaEdificio(EDIF_TEX_GREMIO);
    Texture2D texArbol = ObtenerTexturaTerreno(TERR_TEX_ARBOL1);
    Texture2D texArbusto = ObtenerTexturaTerreno(TERR_TEX_ARBUSTO);
    Texture2D texInvDer = ObtenerTexturaJugador(SPRITE_DIR_DERECHA);

    DrawRectangleGradientV(0, 0, screenWidth, screenHeight, (Color){ 24, 32, 56, 255 }, (Color){ 96, 70, 82, 255 });

    /* Fondo completamente estatico (sin desplazamiento ni zoom de camara) */
    Camera2D cam = ObtenerCamaraEstaticaCinematica(screenWidth, screenHeight);
    BeginMode2D(cam);

    if (texStone.id != 0)
    {
        DibujarTexturaMosaico(texStone, (Rectangle){ 160, 0, 96, 96 }, (Rectangle){ -220.0f, 285.0f, 1720.0f, 640.0f }, 96.0f, (Color){ 210, 206, 214, 255 });
    }
    if (texGremioEdif.id != 0)
    {
        DibujarSpriteEnEscena2D(texGremioEdif, (Rectangle){ 0, 0, (float)texGremioEdif.width, (float)texGremioEdif.height }, 640.0f, 320.0f, 320.0f, 256.0f, false, WHITE);
    }
    if (texArbol.id != 0)
    {
        DibujarSpriteEnEscena2D(texArbol, (Rectangle){ 0, 0, 192, 256 }, 250.0f, 320.0f, 150.0f, 200.0f, false, WHITE);
        DibujarSpriteEnEscena2D(texArbol, (Rectangle){ 0, 0, 192, 256 }, 1030.0f, 320.0f, 150.0f, 200.0f, false, WHITE);
    }
    if (texArbusto.id != 0)
    {
        DibujarSpriteEnEscena2D(texArbusto, (Rectangle){ 0, 0, 128, 128 }, 360.0f, 324.0f, 80.0f, 80.0f, false, WHITE);
        DibujarSpriteEnEscena2D(texArbusto, (Rectangle){ 0, 0, 128, 128 }, 920.0f, 324.0f, 80.0f, 80.0f, false, WHITE);
    }
    if (texProps.id != 0)
    {
        DibujarSpriteEnEscena2D(texProps, (Rectangle){ 353, 269, 97, 72 }, 640.0f, 410.0f, 118.0f, 88.0f, true, (Color){ 220, 220, 230, 255 });
    }

    /* Solo los personajes se mueven frente al fondo estatico */
    float dudaX = sinf(t * 1.4f) * 8.0f;
    DibujarSpriteEnEscena2D(texInvDer, (Rectangle){ 0, 0, (float)texInvDer.width, (float)texInvDer.height }, 475.0f + dudaX, 468.0f, 60.0f, 90.0f, true, WHITE);
    DibujarCriatura2DCinematica(ESPECIE_SLIME, 365.0f, 492.0f, 42.0f, false, t * 2.4f);
    DibujarCriatura2DCinematica(ESPECIE_GOBLIN, 395.0f, 442.0f, 44.0f, false, t * 1.5f);
    DibujarCriatura2DCinematica(ESPECIE_SABUESO, 340.0f, 456.0f, 46.0f, false, t * 1.2f);

    float vilPaso = sinf(t * 1.1f) * 5.0f;
    DrawEllipse((int)(815.0f - vilPaso), 468, 28.0f, 10.0f, Fade(BLACK, 0.35f));
    DibujarVillanoEnCombate((int)(774.0f - vilPaso), 356, 82, 112);

    EndMode2D();
}