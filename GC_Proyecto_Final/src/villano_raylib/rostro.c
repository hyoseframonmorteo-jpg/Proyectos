#include "rostro.h"
#include "rlgl.h"
#include "grafo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DIST_CAMARA_VILLANO 3.95f
#define FOV_VILLANO 45.0f

typedef struct Punto3D {
    double x;
    double y;
    double z;
} Punto3D;

NodoPunto *contorno_villano = NULL;
Expresion *expresiones_villano = NULL;
Expresion *expresion_villano_actual = NULL;
Expresion *expresion_seria = NULL;
Expresion *expresion_feliz = NULL;
Expresion *expresion_enojado = NULL;
Expresion *expresion_triste = NULL;
Punto3D puntos_interp[60] = { 0 };

Texture2D textura_piel = { 0 };
Texture2D textura_labios = { 0 };
Texture2D textura_ojos = { 0 };
RenderTexture2D rt_villano = { 0 };
bool villano_cargado = false;

int modo_alambrico_villano = 0;
float tiempo_cine_villano = 0.0f;
float rot_cine_villano_y = 0.0f;
float frac_dragon_visual = 1.0f;
char expresion_texto_actual[32] = "Seria";

/* Restringe un valor flotante dentro del rango [minimo, maximo]. */
float limitar_valor(float v, float minimo, float maximo)
{
    if (v < minimo) return minimo;
    if (v > maximo) return maximo;
    return v;
}

/* Normaliza un vector 3D para calculos de normales e iluminacion. */
void normalizar_vec3(float *x, float *y, float *z)
{
    float len = sqrtf((*x) * (*x) + (*y) * (*y) + (*z) * (*z));
    if (len > 1e-6f)
    {
        *x /= len;
        *y /= len;
        *z /= len;
    }
}

/* Genera una textura procedural con tono de piel para la malla del rostro. */
Texture2D crear_textura_piel(void)
{
    Image img = GenImageColor(64, 64, WHITE);
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Color *pixeles = (Color *)img.data;

    for (int i = 0; i < 64; i++)
    {
        for (int j = 0; j < 64; j++)
        {
            int ruido = ((i * 7 + j * 13) % 11) - 5;
            pixeles[i * 64 + j] = (Color){
                (unsigned char)(240 + ruido),
                (unsigned char)(190 + ruido),
                (unsigned char)(150 + ruido),
                255
            };
        }
    }

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    return tex;
}

/* Genera una textura cuadrada de color solido para labios u ojos. */
Texture2D crear_textura_solida(int tam, unsigned char r, unsigned char g, unsigned char b)
{
    Image img = GenImageColor(tam, tam, (Color){ r, g, b, 255 });
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    return tex;
}

/* Interpola linealmente los vertices entre dos expresiones faciales. */
void interpolar_morfismo(Expresion *origen, Expresion *destino, float t)
{
    if (origen == NULL || destino == NULL)
    {
        return;
    }

    NodoPunto *act_orig = origen->lista_puntos;
    while (act_orig != NULL)
    {
        NodoPunto *act_dest = buscar_punto_por_id(destino->lista_puntos, act_orig->id_punto);
        if (act_dest != NULL)
        {
            puntos_interp[act_orig->id_punto].x = act_orig->x * (1.0 - t) + act_dest->x * t;
            puntos_interp[act_orig->id_punto].y = act_orig->y * (1.0 - t) + act_dest->y * t;
            puntos_interp[act_orig->id_punto].z = act_orig->z * (1.0 - t) + act_dest->z * t;
        }
        act_orig = act_orig->sig;
    }
}

/* Copia directamente los puntos de una expresion al arreglo de dibujo. */
void inicializar_interp_desde_expresion(Expresion *e)
{
    if (e == NULL)
    {
        return;
    }

    NodoPunto *act = e->lista_puntos;
    while (act != NULL)
    {
        puntos_interp[act->id_punto].x = act->x;
        puntos_interp[act->id_punto].y = act->y;
        puntos_interp[act->id_punto].z = act->z;
        act = act->sig;
    }
}

/* Calcula la normal unitaria del triangulo formado por tres vertices. */
void calcular_normal(
    float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3,
    float *nx, float *ny, float *nz
)
{
    float v1x = x2 - x1;
    float v1y = y2 - y1;
    float v1z = z2 - z1;
    float v2x = x3 - x1;
    float v2y = y3 - y1;
    float v2z = z3 - z1;

    *nx = v1y * v2z - v1z * v2y;
    *ny = v1z * v2x - v1x * v2z;
    *nz = v1x * v2y - v1y * v2x;
    normalizar_vec3(nx, ny, nz);
}

/* Evalua la iluminacion difusa y especular de tres luces sobre un vertice. */
Color calcular_color_iluminado(
    float vx, float vy, float vz,
    float nx, float ny, float nz,
    float rotYGrados,
    float mr, float mg, float mb,
    int es_ojo
)
{
    float rad = rotYGrados * (float)M_PI / 180.0f;
    float c = cosf(rad);
    float s = sinf(rad);

    float wx = vx * c + vz * s;
    float wy = vy;
    float wz = -vx * s + vz * c;

    float wnx = nx * c + nz * s;
    float wny = ny;
    float wnz = -nx * s + nz * c;

    float posLuces[3][3] = {
        {  2.0f,  3.0f,  4.0f },
        { -3.0f, -1.0f,  2.0f },
        {  0.0f,  2.0f, -4.0f }
    };
    float difLuces[3][3] = {
        { 1.00f, 0.95f, 0.85f },
        { 0.45f, 0.55f, 0.75f },
        { 0.35f, 0.35f, 0.50f }
    };

    float camX = 0.0f - wx;
    float camY = -0.80f - wy;
    float camZ = DIST_CAMARA_VILLANO - wz;
    normalizar_vec3(&camX, &camY, &camZ);

    float r = mr * 0.25f;
    float g = mg * 0.25f;
    float b = mb * 0.28f;

    float specMat = es_ojo ? 0.0f : 0.6f;
    float brillo = es_ojo ? 1.0f : 40.0f;

    for (int l = 0; l < 3; l++)
    {
        float lx = posLuces[l][0] - wx;
        float ly = posLuces[l][1] - wy;
        float lz = posLuces[l][2] - wz;
        normalizar_vec3(&lx, &ly, &lz);

        float ndotl = wnx * lx + wny * ly + wnz * lz;
        if (ndotl < 0.0f) ndotl = 0.0f;

        r += mr * difLuces[l][0] * ndotl;
        g += mg * difLuces[l][1] * ndotl;
        b += mb * difLuces[l][2] * ndotl;

        if (!es_ojo && ndotl > 0.0f)
        {
            float hx = lx + camX;
            float hy = ly + camY;
            float hz = lz + camZ;
            normalizar_vec3(&hx, &hy, &hz);
            float ndoth = wnx * hx + wny * hy + wnz * hz;
            if (ndoth > 0.0f)
            {
                float spec = specMat * powf(ndoth, brillo);
                r += difLuces[l][0] * spec;
                g += difLuces[l][1] * spec;
                b += difLuces[l][2] * spec;
            }
        }
    }

    r = limitar_valor(r, 0.0f, 1.0f);
    g = limitar_valor(g, 0.0f, 1.0f);
    b = limitar_valor(b, 0.0f, 1.0f);

    return (Color){
        (unsigned char)(r * 255.0f),
        (unsigned char)(g * 255.0f),
        (unsigned char)(b * 255.0f),
        255
    };
}

/* Triangula y dibuja una region poligonal del rostro con textura e iluminacion. */
void dibujar_poligono_con_profundidad(
    int *ids,
    int num_ids,
    Texture2D textura,
    float r,
    float g,
    float b,
    int es_ojo,
    float rotIlum
)
{
    if (num_ids < 3)
    {
        return;
    }

    double minx = 1e9, maxx = -1e9, miny = 1e9, maxy = -1e9;
    for (int i = 0; i < num_ids; i++)
    {
        double x = puntos_interp[ids[i]].x;
        double y = puntos_interp[ids[i]].y;
        if (x < minx) minx = x;
        if (x > maxx) maxx = x;
        if (y < miny) miny = y;
        if (y > maxy) maxy = y;
    }
    double rangox = maxx - minx;
    double rangoy = maxy - miny;
    if (rangox < 1e-6) rangox = 1.0;
    if (rangoy < 1e-6) rangoy = 1.0;

    rlDrawRenderBatchActive();
    rlDisableBackfaceCulling();
    rlSetTexture(textura.id);
    rlBegin(RL_TRIANGLES);

    for (int i = 1; i < num_ids - 1; i++)
    {
        int tri[3] = { ids[0], ids[i], ids[i + 1] };
        float nx = 0.0f, ny = 0.0f, nz = 1.0f;
        calcular_normal(
            (float)puntos_interp[tri[0]].x, (float)puntos_interp[tri[0]].y, (float)puntos_interp[tri[0]].z,
            (float)puntos_interp[tri[1]].x, (float)puntos_interp[tri[1]].y, (float)puntos_interp[tri[1]].z,
            (float)puntos_interp[tri[2]].x, (float)puntos_interp[tri[2]].y, (float)puntos_interp[tri[2]].z,
            &nx, &ny, &nz
        );

        /* Asegura normal frontal (+Z) sin importar el orden horario/antihorario en puntos.txt */
        if (nz < 0.0f)
        {
            nx = -nx;
            ny = -ny;
            nz = -nz;
        }

        rlNormal3f(nx, ny, nz);

        for (int v = 0; v < 3; v++)
        {
            float vx = (float)puntos_interp[tri[v]].x;
            float vy = (float)puntos_interp[tri[v]].y;
            float vz = (float)puntos_interp[tri[v]].z;
            float u = (float)((puntos_interp[tri[v]].x - minx) / rangox);
            float tv = (float)((puntos_interp[tri[v]].y - miny) / rangoy);
            Color col = calcular_color_iluminado(vx, vy, vz, nx, ny, nz, rotIlum, r, g, b, es_ojo);

            rlColor4ub(col.r, col.g, col.b, col.a);
            rlTexCoord2f(u, tv);
            rlVertex3f(vx, vy, vz);
        }
    }

    rlEnd();
    rlDrawRenderBatchActive();
    rlSetTexture(0);
    rlEnableBackfaceCulling();
}

/* Dibuja las aristas de la malla facial en modo alambrico. */
void dibujar_malla_alambrica(void)
{
    if (expresion_villano_actual == NULL)
    {
        return;
    }

    rlBegin(RL_LINES);
    rlColor4ub(102, 230, 255, 255);

    NodoPunto *actual = expresion_villano_actual->lista_puntos;
    while (actual != NULL)
    {
        NodoArco *arco = actual->lista_arcos;
        while (arco != NULL)
        {
            int id1 = actual->id_punto;
            int id2 = arco->nodo_destino->id_punto;
            rlVertex3f((float)puntos_interp[id1].x, (float)puntos_interp[id1].y, (float)puntos_interp[id1].z);
            rlVertex3f((float)puntos_interp[id2].x, (float)puntos_interp[id2].y, (float)puntos_interp[id2].z);
            arco = arco->sig;
        }
        actual = actual->sig;
    }

    rlEnd();
}

/* Dibuja el cuerpo geometrico del villano unido a la cabeza. */
void dibujar_cuerpo_villano(void)
{
    Color colorCapucha  = { 44, 34, 54, 255 };
    Color colorPiel     = { 205, 162, 130, 255 };
    Color colorTunica   = { 128, 30, 42, 255 };
    Color colorCapa     = { 68, 22, 36, 255 };
    Color colorHombrera = { 76, 70, 92, 255 };
    Color colorBota     = { 40, 36, 48, 255 };

    if (modo_alambrico_villano)
    {
        rlPushMatrix();
        rlTranslatef(0.0f, -0.06f, -0.22f);
        rlScalef(0.56f, 0.78f, 0.16f);
        DrawSphereWires((Vector3){ 0.0f, 0.0f, 0.0f }, 1.0f, 8, 8, SKYBLUE);
        rlPopMatrix();

        DrawCylinderWires((Vector3){ 0.0f, -0.98f, -0.05f }, 0.15f, 0.17f, 0.24f, 8, SKYBLUE);
        DrawCylinderWires((Vector3){ 0.0f, -1.56f, -0.05f }, 0.50f, 0.36f, 0.74f, 10, SKYBLUE);
        DrawCylinderWires((Vector3){ 0.0f, -2.02f, -0.05f }, 0.36f, 0.54f, 0.46f, 10, SKYBLUE);
        DrawCylinderWiresEx((Vector3){ -0.56f, -1.04f, -0.03f }, (Vector3){ -0.68f, -1.66f, 0.10f }, 0.11f, 0.09f, 6, SKYBLUE);
        DrawCylinderWiresEx((Vector3){  0.56f, -1.04f, -0.03f }, (Vector3){  0.68f, -1.66f, 0.10f }, 0.11f, 0.09f, 6, SKYBLUE);
        DrawCylinderWiresEx((Vector3){ -0.21f, -1.96f, -0.03f }, (Vector3){ -0.22f, -2.32f, 0.03f }, 0.13f, 0.13f, 6, SKYBLUE);
        DrawCylinderWiresEx((Vector3){  0.21f, -1.96f, -0.03f }, (Vector3){  0.22f, -2.32f, 0.03f }, 0.13f, 0.13f, 6, SKYBLUE);
        return;
    }

    /* Capucha trasera aplanada estrictamente detras de z = 0 para no tapar el rostro */
    rlPushMatrix();
    rlTranslatef(0.0f, -0.06f, -0.22f);
    rlScalef(0.56f, 0.78f, 0.16f);
    DrawSphere((Vector3){ 0.0f, 0.0f, 0.0f }, 1.0f, colorCapucha);
    rlPopMatrix();

    /* Cuello unido directamente debajo del menton (Punto 20 en y = -0.80) */
    DrawCylinder((Vector3){ 0.0f, -0.98f, -0.05f }, 0.15f, 0.17f, 0.24f, 12, colorPiel);

    /* Torso, cuello de capa y falda de la tunica proporcionados con la cabeza */
    DrawCylinder((Vector3){ 0.0f, -1.03f, -0.06f }, 0.34f, 0.44f, 0.14f, 12, colorCapa);
    DrawCylinder((Vector3){ 0.0f, -1.56f, -0.05f }, 0.50f, 0.36f, 0.74f, 14, colorTunica);
    DrawCylinder((Vector3){ 0.0f, -2.02f, -0.05f }, 0.36f, 0.54f, 0.46f, 14, colorCapa);

    /* Hombreras */
    DrawSphere((Vector3){ -0.56f, -1.03f, -0.03f }, 0.19f, colorHombrera);
    DrawSphere((Vector3){  0.56f, -1.03f, -0.03f }, 0.19f, colorHombrera);

    /* Brazos y manos */
    DrawCylinderEx((Vector3){ -0.56f, -1.04f, -0.03f }, (Vector3){ -0.68f, -1.66f, 0.10f }, 0.11f, 0.09f, 8, colorTunica);
    DrawCylinderEx((Vector3){  0.56f, -1.04f, -0.03f }, (Vector3){  0.68f, -1.66f, 0.10f }, 0.11f, 0.09f, 8, colorTunica);
    DrawSphere((Vector3){ -0.68f, -1.69f, 0.12f }, 0.11f, colorPiel);
    DrawSphere((Vector3){  0.68f, -1.69f, 0.12f }, 0.11f, colorPiel);

    /* Piernas y botas */
    DrawCylinderEx((Vector3){ -0.21f, -1.96f, -0.03f }, (Vector3){ -0.22f, -2.32f, 0.03f }, 0.13f, 0.13f, 8, colorBota);
    DrawCylinderEx((Vector3){  0.21f, -1.96f, -0.03f }, (Vector3){  0.22f, -2.32f, 0.03f }, 0.13f, 0.13f, 8, colorBota);
}

/* Carga el grafo facial, las expresiones principales y las texturas del villano. */
void CargarVillanoRostro(const char *rutaPuntos)
{
    if (villano_cargado)
    {
        return;
    }

    const char *candidatas[6] = {
        rutaPuntos,
        "src/villano_raylib/puntos.txt",
        "../src/villano_raylib/puntos.txt",
        "villano_raylib/puntos.txt",
        "puntos.txt",
        "../villano_raylib/puntos.txt"
    };

    char rutaEncontrada[260] = { 0 };
    for (int i = 0; i < 6; i++)
    {
        if (candidatas[i] != NULL && FileExists(candidatas[i]))
        {
            snprintf(rutaEncontrada, sizeof(rutaEncontrada), "%s", candidatas[i]);
            break;
        }
    }

    if (rutaEncontrada[0] != '\0')
    {
        if (leer_expresiones(rutaEncontrada, &contorno_villano, &expresiones_villano) == TRUE)
        {
            leer_adyacencias_multiexpresion(rutaEncontrada, expresiones_villano);
        }
    }

    char nSeria[16] = "Seria";
    char nFeliz[16] = "Feliz";
    char nEnojado[16] = "Enojado";
    char nTriste[16] = "Triste";

    expresion_seria = buscar_expresion_por_nombre(expresiones_villano, nSeria);
    expresion_feliz = buscar_expresion_por_nombre(expresiones_villano, nFeliz);
    expresion_enojado = buscar_expresion_por_nombre(expresiones_villano, nEnojado);
    expresion_triste = buscar_expresion_por_nombre(expresiones_villano, nTriste);

    expresion_villano_actual = (expresion_seria != NULL) ? expresion_seria : expresiones_villano;
    inicializar_interp_desde_expresion(expresion_villano_actual);

    textura_piel = crear_textura_piel();
    textura_labios = crear_textura_solida(32, 220, 60, 70);
    textura_ojos = crear_textura_solida(32, 255, 255, 255);
    rt_villano = LoadRenderTexture(512, 704);
    SetTextureFilter(rt_villano.texture, TEXTURE_FILTER_BILINEAR);

    villano_cargado = true;
}

/* Libera las texturas, el render target y las listas de puntos del villano. */
void DescargarVillanoRostro(void)
{
    if (!villano_cargado)
    {
        return;
    }

    if (textura_piel.id != 0) UnloadTexture(textura_piel);
    if (textura_labios.id != 0) UnloadTexture(textura_labios);
    if (textura_ojos.id != 0) UnloadTexture(textura_ojos);
    if (rt_villano.id != 0) UnloadRenderTexture(rt_villano);

    liberar_memoria_expresiones(expresiones_villano);
    liberar_memoria(contorno_villano);
    expresiones_villano = NULL;
    contorno_villano = NULL;
    expresion_villano_actual = NULL;
    expresion_seria = NULL;
    expresion_feliz = NULL;
    expresion_enojado = NULL;
    expresion_triste = NULL;
    villano_cargado = false;
}

/* Alterna entre vista solida y alambrica del modelo 3D. */
void AlternarMallaVillano(void)
{
    modo_alambrico_villano = !modo_alambrico_villano;
}

/* Actualiza la rotacion y el morfismo de expresion segun el HP del dragon jefe. */
void ActualizarVillanoRostro(float dt, bool enCombateJefe, float fraccionHpDragon)
{
    if (!villano_cargado || expresiones_villano == NULL)
    {
        return;
    }

    tiempo_cine_villano += dt;

    if (enCombateJefe && expresion_feliz != NULL && expresion_enojado != NULL && expresion_triste != NULL)
    {
        float objetivo = limitar_valor(fraccionHpDragon, 0.0f, 1.0f);
        float paso = dt * 4.0f;
        if (paso > 1.0f) paso = 1.0f;
        frac_dragon_visual += (objetivo - frac_dragon_visual) * paso;

        if (frac_dragon_visual > 0.5f)
        {
            float t = (1.0f - frac_dragon_visual) * 2.0f;
            interpolar_morfismo(expresion_feliz, expresion_enojado, t);
            snprintf(expresion_texto_actual, sizeof(expresion_texto_actual), (t < 0.5f) ? "Feliz" : "Enojado");
        }
        else
        {
            float t = (0.5f - frac_dragon_visual) * 2.0f;
            interpolar_morfismo(expresion_enojado, expresion_triste, t);
            snprintf(expresion_texto_actual, sizeof(expresion_texto_actual), (t < 0.5f) ? "Enojado" : "Triste");
        }

        rot_cine_villano_y = 8.0f * sinf(tiempo_cine_villano * 1.6f);
    }
    else if (expresion_seria != NULL)
    {
        frac_dragon_visual = 1.0f;
        if (strcmp(expresion_texto_actual, "Seria") != 0)
        {
            inicializar_interp_desde_expresion(expresion_seria);
            snprintf(expresion_texto_actual, sizeof(expresion_texto_actual), "Seria");
        }
        rot_cine_villano_y = 4.0f * sinf(tiempo_cine_villano * 1.2f);
    }
}

/* Fija manualmente una expresion facial por nombre para las cinematicas. */
void EstablecerExpresionVillano(const char *nombre)
{
    if (!villano_cargado || expresiones_villano == NULL || nombre == NULL)
    {
        return;
    }

    if (strcmp(expresion_texto_actual, nombre) == 0)
    {
        return;
    }

    char copia[32] = { 0 };
    snprintf(copia, sizeof(copia), "%s", nombre);
    Expresion *exp = buscar_expresion_por_nombre(expresiones_villano, copia);
    if (exp != NULL)
    {
        inicializar_interp_desde_expresion(exp);
        snprintf(expresion_texto_actual, sizeof(expresion_texto_actual), "%s", copia);
    }
}

/* Renderiza la cabeza 3D y el cuerpo completo del villano en el origen local. */
void DibujarVillanoModelo3D(float rotY)
{
    if (!villano_cargado)
    {
        return;
    }

    rlPushMatrix();
    rlRotatef(rotY, 0.0f, 1.0f, 0.0f);

    dibujar_cuerpo_villano();

    if (modo_alambrico_villano)
    {
        dibujar_malla_alambrica();
    }
    else
    {
        int ids_contorno[23] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23 };
        int ids_boca[9]      = { 24,25,26,27,28,29,30,31,32 };
        int ids_ojo_izq[9]   = { 41,42,43,53,54,55,56,57,58 };
        int ids_ojo_der[9]   = { 44,45,46,47,48,49,50,51,52 };

        dibujar_poligono_con_profundidad(ids_contorno, 23, textura_piel,   0.95f, 0.78f, 0.62f, 0, rotY);
        dibujar_poligono_con_profundidad(ids_boca,      9, textura_labios, 0.85f, 0.25f, 0.30f, 0, rotY);
        dibujar_poligono_con_profundidad(ids_ojo_izq,   9, textura_ojos,   1.00f, 1.00f, 1.00f, 1, rotY);
        dibujar_poligono_con_profundidad(ids_ojo_der,   9, textura_ojos,   1.00f, 1.00f, 1.00f, 1, rotY);
    }

    rlPopMatrix();
}

/* Dibuja el modelo 3D del villano en su RenderTexture para usarlo en 2D. */
void RenderizarTexturaVillano(void)
{
    if (!villano_cargado || rt_villano.id == 0)
    {
        return;
    }

    Camera3D cam = { 0 };
    cam.position = (Vector3){ 0.0f, -0.78f, DIST_CAMARA_VILLANO };
    cam.target = (Vector3){ 0.0f, -0.82f, 0.0f };
    cam.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    cam.fovy = FOV_VILLANO;
    cam.projection = CAMERA_PERSPECTIVE;

    BeginTextureMode(rt_villano);
    ClearBackground(BLANK);
    BeginMode3D(cam);

    DibujarVillanoModelo3D(rot_cine_villano_y);

    EndMode3D();
    EndTextureMode();
}

/* Dibuja al villano en el mapa con tamano mayor al de un NPC normal. */
Rectangle DibujarVillanoEnMapa(Rectangle rectNpc)
{
    if (!villano_cargado || rt_villano.id == 0)
    {
        return (Rectangle){ 0 };
    }

    float alto = 104.0f;
    float ancho = alto * ((float)rt_villano.texture.width / (float)rt_villano.texture.height);
    Rectangle destino = {
        rectNpc.x + (rectNpc.width - ancho) * 0.5f,
        rectNpc.y + rectNpc.height - alto,
        ancho,
        alto
    };

    DibujarVillanoEnCombate((int)destino.x, (int)destino.y, (int)destino.width, (int)destino.height);
    return destino;
}

/* Dibuja la textura del villano en un rectangulo 2D de interfaz o escena. */
void DibujarVillanoEnCombate(int x, int y, int ancho, int alto)
{
    if (!villano_cargado || rt_villano.id == 0)
    {
        return;
    }

    Rectangle origen = { 0.0f, 0.0f, (float)rt_villano.texture.width, -(float)rt_villano.texture.height };
    Rectangle destino = { (float)x, (float)y, (float)ancho, (float)alto };
    DrawTexturePro(rt_villano.texture, origen, destino, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

/* Devuelve el nombre de la expresion actual del villano para la interfaz. */
const char *ObtenerExpresionVillanoActual(void)
{
    return expresion_texto_actual;
}
