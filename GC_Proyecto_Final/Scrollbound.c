#include "raylib.h"
#include <math.h>
#include <stddef.h>   // para NULL
 
//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
typedef enum ActionType {
    NO_ACTION = 0,
    ACTION_UP,
    ACTION_DOWN,
    ACTION_LEFT,
    ACTION_RIGHT,
    ACTION_FIRE,
    ACTION_INTERACCION,
    MAX_ACTION
} ActionType;
 
// Key and button inputs - tecla y boton de entrada
typedef struct ActionInput {
    int key;
    int button;
} ActionInput;
 
typedef struct Edificio {
    Rectangle rect;
    Color color;
    const char *nombre;
} Edificio;

// Numero de cada zona = su posicion en el arreglo mapa[] (los NODOS del grafo).
// Para agregar una zona nueva, ponla antes de TOTAL_ZONAS.
typedef enum IdZona {
    ZONA_NINGUNA = -1,   // "sin destino": una zona de interaccion que todavia no lleva a ningun lado
    ZONA_CIUDAD,
    ZONA_GREMIO,
    ZONA_CASA,
    ZONA_POSADA,
    ZONA_TIENDA,
    ZONA_ESTE,
    ZONA_NORTE,
    ZONA_OESTE,
    ZONA_SUR,
    TOTAL_ZONAS          // siempre al final: como cuenta desde 0, su valor es la cantidad de zonas
} IdZona;

// Zona de interaccion: NO bloquea al jugador (no es una pared), solo sirve para saber si la esta tocando.
// Ademas es una ARISTA del grafo: sabe a que zona lleva y donde aparece el jugador alli.
typedef struct ZonaIn {
    Rectangle rect;
    Color color;
    const char *nombre;
    int zonaDestino;    // numero de la zona a la que lleva (ZONA_NINGUNA si no cambia de zona)
    Vector2 spawnPos;   // donde aparece el jugador en la zona destino (esquina superior izquierda del jugador)
} ZonaIn;

// Una zona completa del juego = un NODO del grafo
typedef struct NodoMapa {
    int id;                           // numero de la zona; coincide con su posicion en mapa[]
    const char *nombre;
    int ancho, alto;                  // tamaño de esta zona (cada zona tiene su propio mundo)
    Color suelo;
    const Edificio *obstaculos;       int numObstaculos;          // objetos SOLIDOS
    const Edificio *decoracion;       int numDecoracion;          // objetos sin colision
    const ZonaIn *zonasInteraccion;   int numZonasInteraccion;    // las aristas que salen de esta zona
} NodoMapa;
 
//----------------------------------------------------------------------------------
// Constants
//----------------------------------------------------------------------------------
#define CIUDAD_ANCHO       2400     // tamaño de la ciudad (mas grande que la pantalla)
#define CIUDAD_ALTO        1600
#define VELOCIDAD          220.0f   // pixeles por segundo
#define SUAVIZADO_CAMARA   6.0f     // mientras mas alto, mas rapido alcanza la camara al jugador
 
//----------------------------------------------------------------------------------
// Global Variables Definition
//----------------------------------------------------------------------------------
static int gamepadIndex = 0; // Gamepad default index
static ActionInput actionInputs[MAX_ACTION] = { 0 };
 
//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
static bool IsActionPressed(int action);    // Check action key/button pressed
static bool IsActionReleased(int action);   // Check action key/button released
static bool IsActionDown(int action);       // Check action key/button down
 
static void SetActionsDefault(void);        // Set the "default" keyset
static void SetActionsCursor(void);         // Set the "alternate" keyset
 
static Rectangle HitboxPies(Rectangle cuerpo);  // caja de colision en los pies del jugador
static void ResolverEjeX(Rectangle *cuerpo, float dx, const Edificio *edificios, int n);
static void ResolverEjeY(Rectangle *cuerpo, float dy, const Edificio *edificios, int n);
static void LimitarCamara(Camera2D *camara, const NodoMapa *nodo);   // mantiene la camara dentro de la zona actual

 
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 1800; // ancho de la pantallla
    const int screenHeight = 900; // altura de la pantalla
 
    InitWindow(screenWidth, screenHeight, "Scrollbound - Alpha V."); //inicializacion del lienzo de raylib

    int zonaColision = -1;       // -1 si no colisiona con ninguna zona
    bool mostrarInteraccion = false;
 
    // Set default actions
    char actionSet = 0;
    SetActionsDefault();
    bool releaseAction = false;
 
    const Vector2 inicio = { 1180.0f, 1000.0f };                     // punto de aparicion (al sur de la fuente)
    Rectangle jugador = { inicio.x, inicio.y, 40.0f, 40.0f };        // posicion del jugador (x, y) y tamaño del jugador (ancho, alto)
    bool verHitbox = false;                                          // F1 muestra/oculta la caja de colision
 
    // Camara 2D: offset = donde aparece el objetivo en pantalla (el centro), target = a que punto del mundo mira
    Camera2D camara = { 0 };
    camara.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    camara.target = (Vector2){ jugador.x + jugador.width / 2, jugador.y + jugador.height / 2 };
    camara.zoom = 1.0f;
 
    SetTargetFPS(60);        // Set our game to run at 60 frames-per-second - definimos a cuantos frames por segundo va a ejecutarse el juego
    //--------------------------------------------------------------------------------------
 
    // ===== ZONA 1: LA CIUDAD =====
    // Objetos SOLIDOS: se dibujan y bloquean al jugador. Si el nombre es NULL, el objeto no lleva letrero.
    // Los dos caminos principales quedan libres: la avenida norte-sur ocupa x entre 1100 y 1300,
    // y la este-oeste ocupa y entre 700 y 900. Todo lo que pongas debe quedar fuera de esas franjas.
    Edificio edificios[] = {
        // --- Edificios principales ---
        { { 300,  250, 360, 260 }, BROWN,   "Gremio" },
        { { 1740, 250, 360, 260 }, BROWN,   "Tienda" },
        { { 300, 1090, 360, 260 }, BROWN,   "Posada" },
        { { 1740, 1090, 360, 260 }, BROWN,  "Casa"   },
        { { 1120, 720, 160, 160 }, SKYBLUE, "Fuente" },
 
        // --- Plaza: bancos en las cuatro esquinas de la fuente ---
        { { 1010,  640, 80, 24 }, DARKBROWN, NULL },
        { { 1310,  640, 80, 24 }, DARKBROWN, NULL },
        { { 1010,  936, 80, 24 }, DARKBROWN, NULL },
        { { 1310,  936, 80, 24 }, DARKBROWN, NULL },
 
        // --- Jardineras a los lados de las avenidas ---
        { { 1040,  440, 40, 90 }, DARKGREEN, NULL },
        { { 1320,  440, 40, 90 }, DARKGREEN, NULL },
        { { 1040, 1070, 40, 90 }, DARKGREEN, NULL },
        { { 1320, 1070, 40, 90 }, DARKGREEN, NULL },
        { {  810,  640, 90, 40 }, DARKGREEN, NULL },
        { { 1500,  640, 90, 40 }, DARKGREEN, NULL },
        { {  810,  920, 90, 40 }, DARKGREEN, NULL },
        { { 1500,  920, 90, 40 }, DARKGREEN, NULL },
 
        // --- Zona norte: carretas con cultivos (la carreta y, encima, los cultivos) ---
        { {  840,  330, 180, 80 }, DARKBROWN, NULL },
        { {  855,  335, 150, 35 }, GREEN,     NULL },
        { { 1380,  330, 180, 80 }, DARKBROWN, NULL },
        { { 1395,  335, 150, 35 }, GREEN,     NULL },
 
        // --- Zona este: minerales (carreta con mineral y pilas de rocas) ---
        { { 1700,  580, 170, 80 }, DARKBROWN, NULL },
        { { 1715,  585, 140, 35 }, GRAY,      NULL },
        { { 1790,  590,  40, 25 }, GOLD,      NULL },
        { { 1900,  960, 110, 70 }, GRAY,      NULL },
        { { 1930,  970,  35, 25 }, GOLD,      NULL },
        { { 1820,  985,  60, 50 }, DARKGRAY,  NULL },
 
        // --- Zona sur: armas (puestos con letrero, rack de armas y poste de practica) ---
        { {  840, 1190, 180, 90 }, DARKGRAY, "Armas"   },
        { { 1380, 1190, 180, 90 }, GRAY,     "Escudos" },
        { {  880, 1330, 120, 30 }, MAROON,   NULL },
        { { 1450, 1330,  40, 70 }, BEIGE,    NULL },
 
        // --- Zona oeste: puerto (cajones de carga, barriles, ancla y puesto de pescado) ---
        { {  250,  580, 70, 70 }, (Color){ 181, 126, 74, 255 }, NULL },
        { {  330,  580, 70, 70 }, (Color){ 181, 126, 74, 255 }, NULL },
        { {  410,  580, 70, 70 }, (Color){ 181, 126, 74, 255 }, NULL },
        { {  510,  600, 40, 40 }, DARKBROWN, NULL },
        { {  560,  600, 40, 40 }, DARKBROWN, NULL },
        { {  300,  950, 60, 50 }, DARKGRAY,  NULL },
        { {  420,  950, 170, 80 }, (Color){ 90, 140, 170, 255 }, NULL },
    };
    const int n = sizeof(edificios) / sizeof(edificios[0]);
 
    // Decoracion SIN colision: solo se dibuja (el jugador pasa por encima). Va debajo de todo lo demas.
    Edificio decoracion[] = {
        { { 1100,    0,  200, 1600 }, (Color){ 232, 220, 186, 255 }, NULL },   // avenida norte-sur
        { {    0,  700, 2400,  200 }, (Color){ 232, 220, 186, 255 }, NULL },   // avenida este-oeste
        { {  820,  300,  220,  140 }, (Color){ 170, 190, 120, 255 }, NULL },   // pasto bajo la carreta norte izquierda
        { { 1360,  300,  220,  140 }, (Color){ 170, 190, 120, 255 }, NULL },   // pasto bajo la carreta norte derecha
        { {  120,  930,  150,   90 }, (Color){ 150, 170, 150, 255 }, NULL },   // red de pesca tendida
    };
    const int nDeco = sizeof(decoracion) / sizeof(decoracion[0]);
    
    // Zonas de interaccion. Las coordenadas son del MUNDO (no de la pantalla): (x, y) es la esquina superior izquierda,
    // medida desde la esquina superior izquierda del mundo, que es (0, 0). X crece a la derecha e Y crece hacia abajo.
    // Campos de cada una: { rectangulo }, color, nombre, zona destino, { spawn x, spawn y }
    // IMPORTANTE: en C, los campos que no escribes se rellenan con 0, y 0 es un numero de zona valido (ZONA_CIUDAD).
    // Por eso las zonas que todavia no llevan a ningun lado llevan escrito ZONA_NINGUNA de forma explicita.
    ZonaIn zonasin[] = {
        // --- Puertas de los edificios (60 x 40). Cada una va pegada al borde inferior del edificio y centrada:
        //     y de la puerta = y del edificio + alto del edificio
        //     x de la puerta = x del edificio + ancho del edificio / 2 - ancho de la puerta / 2
        //     El spawn de la puerta del Gremio es la entrada del interior, un poco arriba de su salida
        { {  450,  510, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta del Gremio",  ZONA_GREMIO,  { 580, 560 } },   // x = 300 + 360/2 - 30,  y = 250 + 260
        { { 1890,  510, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Tienda", ZONA_TIENDA, { 580, 560 } },       // x = 1740 + 360/2 - 30, y = 250 + 260
        { {  450, 1350, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Posada", ZONA_POSADA, { 580, 560 } },       // x = 300 + 360/2 - 30,  y = 1090 + 260
        { { 1890, 1350, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Casa",   ZONA_CASA, { 580, 560 } },       // x = 1740 + 360/2 - 30, y = 1090 + 260

        // --- Entradas de la ciudad: al final de cada avenida, pegadas al borde del mundo.
        //     El jugador no puede pasar de los limites del mundo, asi que al llegar al borde siempre toca la zona.
        { { 1100,    0, 200,  60 }, ORANGE, "Salida norte: Bosque",    ZONA_NORTE, { 750, 955 } },
        { { 1100, 1540, 200,  60 }, ORANGE, "Salida sur: Zona nevada", ZONA_SUR, { 780, 85 } },
        { { 2340,  700,  60, 200 }, ORANGE, "Salida este: Volcan",     ZONA_ESTE, { 75, 790 } },
        { {    0,  700,  60, 200 }, ORANGE, "Salida oeste: Puerto",    ZONA_OESTE, { 1075, 730 } },
    };
    const int nz = sizeof(zonasin) / sizeof(zonasin[0]);

    // ===== ZONA 2: INTERIOR DEL GREMIO (1200 x 700, mas chica que la ventana) =====
    Edificio edificiosGremio[] = {
        // Bloques superiores (izquierda y derecha)
        { {  0,   0, 380, 190 }, DARKBROWN, "Bloque Izquierdo" },
        { { 820,   0, 380, 190 }, DARKBROWN, "Bloque Derecho" },

        // Barra / mostrador central superior
        { { 380, 125, 340,  65 }, BROWN,     "Mostrador Gremio" },

        // Conjunto de mesa y sillas (abajo izquierda)
        { { 210, 470,  90,  90 }, BROWN,     "Mesa Izquierda" },
        { { 235, 425,  40,  35 }, BEIGE,     "Silla Izq Arriba" },
        { { 235, 570,  40,  35 }, BEIGE,     "Silla Izq Abajo" },
        { { 160, 495,  40,  40 }, BEIGE,     "Silla Izq Izq" },
        { { 310, 495,  40,  40 }, BEIGE,     "Silla Izq Der" },

        // Conjunto de mesa y sillas (abajo derecha)
        { { 890, 470, 100, 100 }, BROWN,     "Mesa Derecha" },
        { { 918, 420,  44,  38 }, BEIGE,     "Silla Der Arriba" },
        { { 918, 582,  44,  38 }, BEIGE,     "Silla Der Abajo" },
        { { 835, 498,  42,  44 }, BEIGE,     "Silla Der Izq" },
        { { 1003, 498, 42,  44 }, BEIGE,     "Silla Der Der" },
    };
    const int nGremio = sizeof(edificiosGremio) / sizeof(edificiosGremio[0]);

    Edificio decoracionGremio[] = {
        { { 450, 380, 300, 180 }, (Color){ 150, 70, 70, 255 }, NULL },   // alfombra
    };
    const int nDecoGremio = sizeof(decoracionGremio) / sizeof(decoracionGremio[0]);

    // ===== ZONA 3: INTERIOR DE LA Casa (1200 x 700, mas chica que la ventana) =====
    Edificio edificiosCasa[] = {
        // Parte superior e izquierda (Cocina)
        { {  0,   0, 580,  85 }, DARKBROWN, "Muebles cocina" },
        { {  0, 200, 440,  70 }, BROWN,     "Barra" },

        // Divisiones interiores (Paredes)
        { { 590,   0,  45, 285 }, DARKGRAY,  "Pared" },
        { { 720, 215, 480,  55 }, DARKGRAY,  "Pared" },

        // Comedor (Abajo izquierda)
        { { 155, 360,  80, 175 }, BROWN,     "Mesa" },
        { { 100, 385,  40,  45 }, BEIGE,     "Silla" },
        { { 100, 460,  40,  55 }, BEIGE,     "Silla" },
        { { 250, 385,  40,  55 }, BEIGE,     "Silla" },
        { { 250, 460,  40,  55 }, BEIGE,     "Silla" },

        // Sala / Estar (Abajo derecha)
        { { 640, 410, 280,  85 }, DARKBROWN, "Mueble" },
    };
    const int nCasa = sizeof(edificiosCasa) / sizeof(edificiosCasa[0]);

    Edificio decoracionCasa[] = {
        { { 670, 515, 220, 60 }, (Color){ 150, 70, 70, 255 }, NULL }, // alfombra
    };
    const int nDecoCasa = sizeof(decoracionCasa) / sizeof(decoracionCasa[0]);

    // ===== ZONA 4: INTERIOR DE LA Posada (1200 x 700, mas chica que la ventana) =====
    Edificio edificiosPosada[] = {
        // Muros superiores (izquierda y derecha)
        { {   0,   0, 380, 220 }, DARKGRAY,  "Muro Izquierdo" },
        { { 790,   0, 410, 220 }, DARKGRAY,  "Muro Derecho" },

        // Mostrador central
        { { 380, 160, 330,  60 }, BROWN,     "Mostrador Posada" },

        // Sillon (abajo izquierda)
        { {  60, 360, 100, 220 }, DARKBROWN, "Sillon" },

        // Mesa y 3 sillas (arriba, abajo y derecha, como en tu plano)
        { { 840, 410, 100, 100 }, BROWN,     "Mesa Posada" },
        { { 865, 360,  50,  35 }, BEIGE,     "Silla Arriba" },
        { { 865, 525,  50,  35 }, BEIGE,     "Silla Abajo" },
        { { 955, 435,  35,  50 }, BEIGE,     "Silla Derecha" },

        // Escaleras con colision (borde derecho)
        { { 1110, 220, 90, 300 }, GRAY,      "Escaleras" },
    };
    const int nPosada = sizeof(edificiosPosada) / sizeof(edificiosPosada[0]);

    Edificio decoracionPosada[] = {
        { {  410, 360, 300, 190 }, (Color){ 150, 70, 70, 255 }, NULL }, // alfombra central
        { { 1090, 520,  90,  35 }, (Color){ 180, 40, 40, 255 }, NULL }, // senalizacion al inicio de escaleras
    };
    const int nDecoPosada = sizeof(decoracionPosada) / sizeof(decoracionPosada[0]);

    // ===== ZONA 5: INTERIOR DE LA Tienda (1200 x 700, mas chica que la ventana) =====
    Edificio edificiosTienda[] = {
        // Zona superior: bloque vertical y mostrador horizontal
        { {  430,   0,  60, 190 }, DARKBROWN, "Bloque Superior" },
        { {  490, 110, 360,  80 }, BROWN,     "Mostrador Tienda" },

        // Estantes verticales (de izquierda a derecha)
        { {   0, 240, 100, 460 }, DARKBROWN, "Estante Izquierdo" },
        { {  310, 270,  85, 250 }, BROWN,     "Estante Centro Izq" },
        { {  700, 270, 100, 250 }, BROWN,     "Estante Centro Der" },
        { { 1100, 240, 100, 460 }, DARKBROWN, "Estante Derecho" },
    };
    const int nTienda = sizeof(edificiosTienda) / sizeof(edificiosTienda[0]);

    Edificio decoracionTienda[] = {
        { { 480, 560, 240, 60 }, (Color){ 150, 70, 70, 255 }, NULL }, // tapete de entrada
    };
    const int nDecoTienda = sizeof(decoracionTienda) / sizeof(decoracionTienda[0]);

    // ===== ZONA ESTE (1200 x 1600, mas grande que la ventana) =====
    Edificio edificiosZonaEste[] = {

        { { 140, 160, 130, 90 }, DARKGRAY, "Roca Sup. Izq A" },
        { { 110, 200,  70, 90 }, DARKGRAY, "Roca Sup. Izq B" },

        { { 220, 430, 120,  80 }, DARKGRAY, "Roca Med. Izq A" },
        { { 260, 510,  80,  45 }, DARKGRAY, "Roca Med. Izq B" },

        { { 210,  940,  95,  85 }, DARKGRAY, "Roca Baja Izq 1A" },
        { { 180,  970,  50,  55 }, DARKGRAY, "Roca Baja Izq 1B" },

        { { 360,  940,  90, 160 }, DARKGRAY, "Roca Baja Izq 2A" },
        { { 335,  990,  45, 110 }, DARKGRAY, "Roca Baja Izq 2B" },

        { { 130, 1180, 130, 110 }, DARKGRAY, "Roca Baja Izq 3A" },
        { { 160, 1290, 100,  45 }, DARKGRAY, "Roca Baja Izq 3B" },

        { { 840,   0, 360, 260 }, DARKGRAY, "Roca Sup. Der A" },
        { { 880, 260, 320, 130 }, DARKGRAY, "Roca Sup. Der B" },
        { { 840, 440, 360, 170 }, DARKGRAY, "Roca Med. Der " },

        { { 800, 1060, 400, 320 }, DARKGRAY, "Roca Inf. Der A" },
        { { 760, 1140,  70, 240 }, DARKGRAY, "Roca Inf. Der B" },
    };
    const int nZonaEste = sizeof(edificiosZonaEste) / sizeof(edificiosZonaEste[0]);

    Edificio decoracionZonaEste[] = {
        // Caminos blancos en cruz (ancho de camino = 240 vertical, 140 horizontal)
        { { 480,  60, 240, 680 }, RAYWHITE, "Camino Norte" },
        { { 480, 880, 240, 660 }, RAYWHITE, "Camino Sur" },
        { {  60, 740, 420, 140 }, RAYWHITE, "Camino Oeste" },
        { { 480, 740, 240, 140 }, RAYWHITE, "Centro Cruce" },
        { { 720, 740, 420, 140 }, RAYWHITE, "Camino Este" },

        // Rios de lava (rojos)
        { {   0, 290, 220,  45 }, (Color){ 210,  35,  35, 255 }, "Lava Izq 1" },
        { { 220, 335, 210,  45 }, (Color){ 210,  35,  35, 255 }, "Lava Izq 2" },
        { { 720, 390, 480,  50 }, (Color){ 210,  35,  35, 255 }, "Lava Derecha" },
    };
    const int nDecoZonaEste = sizeof(decoracionZonaEste) / sizeof(decoracionZonaEste[0]);

    // ===== ZONA NORTE ( x , mas grande que la ventana) =====
    Edificio edificiosZonaNorte[] = {
        // ---Cuadrante Superior Izquierdo (4 parcelas 2x2)---
        { { 130, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Izq. 1
        { { 375, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Izq. 2
        { { 130, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Izq. 3
        { { 375, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Izq. 4

        // ---Cuadrante Superior Derecho (4 parcelas 2x2)---
        { { 1050, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Der. 1
        { { 1295, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Der. 2
        { { 1050, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Der. 3
        { { 1295, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Sup. Der. 4

        // ---Cuadrante Inferior Izquierdo (4 parcelas 2x2)---
        { { 130, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Izq. 1
        { { 375, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Izq. 2
        { { 130, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Izq. 3
        { { 375, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Izq. 4

        // ---Cuadrante Inferior Derecho (4 parcelas 2x2)---
        { { 1050, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Der. 1
        { { 1295, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Der. 2
        { { 1050, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Der. 3
        { { 1295, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL}, // Cultivos Inf. Der. 4
    };
    const int nZonaNorte = sizeof(edificiosZonaNorte) / sizeof(edificiosZonaNorte[0]);

    Edificio decoracionZonaNorte[] = {
        // Camino Horizontal central
        { { 60, 420, 1480, 260 }, (Color){ 245, 130, 35, 255 }, "Camino Horizontal"}, 

        // Camino vertical superior e inferior
        { { 660, 60, 220, 360 }, (Color){ 245, 130, 35, 255 }, "Camino Vertical Sup."},
        { { 660, 680, 220, 340 }, (Color){ 245, 130, 35, 255 }, "Camino Vertical Inf."},
    };
    const int nDecoZonaNorte = sizeof(decoracionZonaNorte) / sizeof(decoracionZonaNorte[0]);

    // ===== ZONA OESTE ( x , mas grande que la ventana) =====
    Edificio edificiosZonaOeste[] = {
        //Agua con colision
        { { 0,  240, 760, 250 }, (Color){ 15, 125, 195, 255 }, "Agua Arriba"},
        { { 0,  490, 170, 145 }, (Color){ 15, 125, 195, 255 }, "Agua Izq Muelle Sup"},
        { { 0,  635, 760, 235 }, (Color){ 15, 125, 195, 255 }, "Agua Medio"},
        { { 0,  870, 170, 145 }, (Color){ 15, 125, 195, 255 }, "Agua Izq Muelle Inf"},
        { { 0, 1015, 760, 345 }, (Color){ 15, 125, 195, 255 }, "Agua Abajo"}, 

        //Patas del muelle
        { { 170, 600, 590, 35 }, (Color){ 85, 52, 30, 255 }, "Patas Superior"}, 
        { { 170, 980, 590, 35 }, (Color){ 85, 52, 30, 255 }, "Patas Inferior"}, 

        //Almacenes del muelle
        { { 540, 340, 220, 150 }, (Color){ 145, 25, 30, 255 }, "Almacen Norte"}, 
        { { 600, 720, 160, 150 }, (Color){ 145, 25, 30, 255 }, "Almacen Sur"}, 

        //Barriles 
        { { 230, 515, 45, 45 }, (Color){ 111, 78, 55, 255 }, "Barril Muelle Sup."}, 
        { { 230, 895, 45, 45 }, (Color){ 111, 78, 55, 255 }, "Barril Muelle Inf 1"}, 
        { { 340, 895, 45, 45 }, (Color){ 111, 78, 55, 255 }, "Barril Muelle Inf 2"}, 
    };
    const int nZonaOeste = sizeof(edificiosZonaOeste) / sizeof(edificiosZonaOeste[0]);

    Edificio decoracionZonaOeste[] = {
        //Suelo de ladrillo del puerto
        { { 760, 0, 440, 1600 }, (Color){ 120, 122, 126, 255 }, "Suelo de Ladrillo"}, 

        //Agua sin colision 
        { { 0, 240, 760, 1120 }, (Color){ 20, 155, 235, 255 }, "Agua sin colision"},

        //Muelles
        { { 170, 490, 590, 110 }, (Color){ 165, 105, 65, 255 }, "Muelle Superior"},
        { { 170, 870, 590, 110 }, (Color){ 165, 105, 65, 255 }, "Muelle Inferior"},
    };
    const int nDecoZonaOeste = sizeof(decoracionZonaOeste) / sizeof(decoracionZonaOeste[0]);

    // ===== ZONA SUR ( x , mas grande que la ventana) =====
    Edificio edificiosZonaSur[] = {
        // Carpas
        { {  220, 120, 220, 110 }, (Color){ 20, 145, 225, 255}, "Carpa Oeste 1"},
        { {  140, 270,  90, 160 }, (Color){ 20, 145, 225, 255}, "Carpa Oeste 2"},
        { {  460, 270,  90, 160 }, (Color){ 20, 145, 225, 255}, "Carpa Oeste 3"},
        { { 1140, 120, 220, 110 }, (Color){ 20, 145, 225, 255}, "Carpa Este 1"},
        { { 1040, 220,  90, 150 }, (Color){ 20, 145, 225, 255}, "Carpa Este 2"},
        { { 1380, 270,  80,  80 }, (Color){ 20, 145, 225, 255}, "Carpa Este 3"},

        // Hogueras
        { {  320, 300, 80, 80 }, (Color){ 245, 125, 30, 255}, "Hoguera 1"},
        { { 1180, 270, 80, 80 }, (Color){ 245, 125, 30, 255}, "Hoguera 2"},

        // Dianas
        { { 180, 760, 40, 60 }, (Color){ 215,  35,  35, 255}, "Diana 1"},
        { { 180, 880, 40, 60 }, (Color){ 215,  35,  35, 255}, "Diana 2"},

        // Muñecos
        { { 730, 840, 40, 40 }, (Color)BLACK, "Muñeco 1"},
        { { 850, 840, 40, 40 }, (Color)BLACK, "Muñeco 2"},

        // Armas y Escudos
        { { 1020, 760, 90, 200 }, (Color){ 245, 165, 185, 255 }, "Armas"},
        { { 1140, 760, 90, 200 }, (Color){ 150,  65, 165, 255 }, "Escudos"},

        // Leños
        { { 1260, 760, 90, 200 }, (Color){ 165, 105,  65, 255}, "Leños A"},
        { { 1380, 760, 80, 200 }, (Color){ 165, 105,  65, 255}, "Leños B"},
    };
    const int nZonaSur = sizeof(edificiosZonaSur) / sizeof(edificiosZonaSur[0]);

    Edificio decoracionZonaSur[] = {
        // Camino Horizontal
        { { 60, 440, 1480, 240 }, (Color){ 110, 112, 118, 255}, "Camino Horizontal"},
        { { 680, 60, 240, 380 }, (Color){ 110, 112, 118, 255}, "Camino Vertical"},

        // Campos/Zonas de entrenamiento
        { { 270, 760, 320, 210 }, (Color){ 195, 198, 204, 255}, "Campo Tiro"},
        { { 650, 760, 320, 210 }, (Color){ 195, 198, 204, 255}, "Campo Central"},
    };
    const int nDecoZonaSur = sizeof(decoracionZonaSur) / sizeof(decoracionZonaSur[0]);

    //Zonas de Interaccion
    ZonaIn zonasinGremio[] = {
        // La salida va pegada al borde inferior de la zona. Al salir, el jugador aparece en la ciudad justo debajo de la puerta del gremio
        { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida del Gremio", ZONA_CIUDAD, { 460, 536 } },
    };
    const int nzGremio = sizeof(zonasinGremio) / sizeof(zonasinGremio[0]);

    ZonaIn zonasinCasa[] = {

        { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255}, "Salida de la Casa", ZONA_CIUDAD, { 1900,1376 } },
    };
    const int nzCasa = sizeof(zonasinCasa) / sizeof(zonasinCasa[0]);

    ZonaIn zonasinPosada[] = {

        { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255}, "Salida de la Posada", ZONA_CIUDAD, { 460, 1376 } },
    };
    const int nzPosada = sizeof(zonasinPosada) / sizeof(zonasinPosada[0]);

    ZonaIn zonasinTienda[] = {

        { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255}, "Salida de la Tienda", ZONA_CIUDAD, { 1900, 536 } },
    };
    const int nzTienda = sizeof(zonasinTienda) / sizeof(zonasinTienda[0]);

    ZonaIn zonasinZonaEste[] = {
        // Arriba -> Zona Norte
        { {  480,    0, 240,  60 }, YELLOW, "Salida Norte",  ZONA_NORTE,   {  1475, 530 } }, // ZONA_NORTE
        // Abajo -> Zona Sur
        { {  480, 1540, 240,  60 }, YELLOW, "Salida Sur",    ZONA_SUR,     {  1475,  540 } }, // ZONA_SUR
        // Izquierda -> Ciudad
        { {    0,  740,  60, 140 }, YELLOW, "Salida Ciudad", ZONA_CIUDAD,  { 2280,  785 } }, // ZONA_CIUDAD
        // Derecha -> Zona IJ
        { { 1140,  740,  60, 140 }, YELLOW, "Salida IJ",     ZONA_NINGUNA, {  120,  810 } }, // ZONA_IJ (LA ZONA ENTRE LA ZONA ESTE Y LA ZONA DEL JEFE)
    };
    const int nzZonaEste = sizeof(zonasinZonaEste) / sizeof(zonasinZonaEste[0]);

    ZonaIn zonasinZonaNorte[] = {
        // Arriba -> Zona II 
        { {  660,   0, 220, 60 }, YELLOW, "Salida II",       ZONA_NINGUNA,  {  750,  90 } }, // ZONA_II (LA ZONA ENTRE LA ZONA NORTE Y LA ZONA DEL INVESTIGADOR)

        // Abajo -> Ciudad
        { {  660, 1020, 220, 60}, YELLOW, "Salida Ciudad",   ZONA_CIUDAD,   {  1180, 85 } }, // ZONA_CIUDAD 

        // Izquierda -> Zona Oeste
        { {  0,  420,  60, 260}, YELLOW, "Salida Oeste",     ZONA_OESTE,    {   870, 85 } }, // ZONA_OESTE

        // Derecha -> Zona Este
        { { 1540, 420, 60, 260}, YELLOW, "Salida Este",      ZONA_ESTE,     { 580, 85 } }, // ZONA ESTE
    };
    const int nzZonaNorte = sizeof(zonasinZonaNorte) / sizeof(zonasinZonaNorte[0]);
        
    ZonaIn zonasinZonaOeste[] = {
        // Arriba -> Zona Norte
        { { 760, 0, 260, 60 }, YELLOW, "Salida Norte", ZONA_NORTE, { 85, 530 } },

        // Abajo -> Zona Ciudad
        { { 1140, 620, 60, 260 }, YELLOW, "Salida Ciudad", ZONA_CIUDAD, { 85, 780 } }, 

        // Derecha -> Zona Sur
        { { 760, 1540, 260, 60 }, YELLOW, "Salida Sur", ZONA_SUR, { 85, 540 } },
    };
    const int nzZonaOeste = sizeof(zonasinZonaOeste) / sizeof(zonasinZonaOeste[0]);

    ZonaIn zonasinZonaSur[] = {
        // Arriba -> Ciudad
        { {  680,   0, 240,  60}, YELLOW, "Salida Ciudad", ZONA_CIUDAD, { 1180, 1475 } },

        // Izquierda -> Zona Oeste
        { {    0, 440,  60, 240}, YELLOW, "Salida Oeste", ZONA_OESTE, { 870, 1475 } },

        // Derecha -> Zona Este
        { { 1540, 440,  60, 240}, YELLOW, "Salida Este", ZONA_ESTE, { 580, 1475 } },
    };
    const int nzZonaSur = sizeof(zonasinZonaSur) / sizeof(zonasinZonaSur[0]);




    // ===== EL GRAFO =====
    // Un arreglo con todas las zonas (los nodos). mapa[ZONA_GREMIO] es la zona del gremio, y asi con las demas.
    // Los arreglos de objetos estan declarados arriba, dentro de main: viven mientras main siga ejecutandose
    // (todo el juego), asi que los punteros de cada nodo siguen siendo validos.
    NodoMapa mapa[TOTAL_ZONAS] = {
        [ZONA_CIUDAD] = { ZONA_CIUDAD, "Ciudad", CIUDAD_ANCHO, CIUDAD_ALTO, (Color){ 214, 200, 160, 255 },
                          edificios, n, decoracion, nDeco, zonasin, nz },
        [ZONA_GREMIO] = { ZONA_GREMIO, "Interior del Gremio", 1200, 700, (Color){ 120, 90, 60, 255 },
                          edificiosGremio, nGremio, decoracionGremio, nDecoGremio, zonasinGremio, nzGremio },
        [ZONA_CASA] = { ZONA_CASA, "Interior de la Casa", 1200, 700, (Color){ 120, 90, 60, 255 },
                        edificiosCasa, nCasa, decoracionCasa, nDecoCasa, zonasinCasa, nzCasa}, 
        [ZONA_POSADA] = { ZONA_POSADA, "Interior de la Posada", 1200, 700, (Color){ 120, 90, 60, 255 },
                          edificiosPosada, nPosada, decoracionPosada, nDecoPosada, zonasinPosada, nzPosada},
        [ZONA_TIENDA] = { ZONA_TIENDA, "Interior de la Tienda", 1200, 700, (Color){ 120, 90, 60, 255 },
                          edificiosTienda, nTienda, decoracionTienda, nDecoTienda, zonasinTienda, nzTienda},
        [ZONA_ESTE] = { ZONA_ESTE, "Zona Este", 1200,  1600, (Color){ 185, 185, 185, 255},
                        edificiosZonaEste, nZonaEste, decoracionZonaEste, nDecoZonaEste, zonasinZonaEste, nzZonaEste},
        [ZONA_NORTE] = {ZONA_NORTE, "Zona Norte", 1600, 1080, (Color){ 170, 225, 45, 255},
                        edificiosZonaNorte, nZonaNorte, decoracionZonaNorte, nDecoZonaNorte, zonasinZonaNorte, nzZonaNorte},
        [ZONA_OESTE] = {ZONA_OESTE, "Zona Oeste", 1200, 1600, (Color){235, 222, 168, 255 },
                        edificiosZonaOeste, nZonaOeste, decoracionZonaOeste, nDecoZonaOeste, zonasinZonaOeste, nzZonaOeste},
        [ZONA_SUR] = {ZONA_SUR, "Zona Sur", 1600, 1200, (Color)WHITE,
                      edificiosZonaSur, nZonaSur, decoracionZonaSur, nDecoZonaSur, zonasinZonaSur, nzZonaSur},     
    };
    int zonaActual = ZONA_CIUDAD;                 // en que zona esta el jugador ahora
    const NodoMapa *nodo = &mapa[zonaActual];     // la zona actual: todo el Update y el Draw usan esto

    // Main game loop
    while (!WindowShouldClose())  // Detect window close button or ESC key - detecta el boton de ESC para cerrar la pantalla
    {
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        float dt = GetFrameTime();   // segundos que tardo el cuadro anterior
        gamepadIndex = 0; //  Set gamepad being checked
 
        // Direccion: -1, 0 o 1 en cada eje
        float dx = 0.0f, dy = 0.0f;
        if (IsActionDown(ACTION_UP)) dy -= 1.0f;
        if (IsActionDown(ACTION_DOWN)) dy += 1.0f;
        if (IsActionDown(ACTION_LEFT)) dx -= 1.0f;
        if (IsActionDown(ACTION_RIGHT)) dx += 1.0f;
        // 0.7071 es 1/raiz(2): con dos teclas a la vez, la direccion diagonal mide 1 y no 1.41
        if (dx != 0.0f && dy != 0.0f) { dx *= 0.7071f; dy *= 0.7071f; }   // en diagonal no va mas rapido
 
        if (IsActionPressed(ACTION_FIRE))
        {
            // Regresa a la ciudad, al punto de inicio
            zonaActual = ZONA_CIUDAD;
            nodo = &mapa[zonaActual];
            jugador.x = inicio.x;
            jugador.y = inicio.y;
            camara.target = (Vector2){ jugador.x + jugador.width / 2, jugador.y + jugador.height / 2 };
            LimitarCamara(&camara, nodo);
        }
 
        // Se mueve y se corrige un eje a la vez, asi desliza por las paredes
        // direccion (-1..1) * velocidad (pixeles por segundo) * tiempo del cuadro (segundos) = pixeles que avanza en este cuadro
        jugador.x += dx * VELOCIDAD * dt;
        ResolverEjeX(&jugador, dx, nodo->obstaculos, nodo->numObstaculos);
        // lo mismo en Y, ya con la posicion en X corregida
        jugador.y += dy * VELOCIDAD * dt;
        ResolverEjeY(&jugador, dy, nodo->obstaculos, nodo->numObstaculos);
    
        // Limites del mundo (ahora son los de la zona actual)
        // x e y son la esquina superior izquierda del jugador, por eso los limites derecho e inferior restan su ancho y su alto
        if (jugador.x < 0) jugador.x = 0;
        if (jugador.y < 0) jugador.y = 0;
        if (jugador.x > nodo->ancho - jugador.width) jugador.x = nodo->ancho - jugador.width;
        if (jugador.y > nodo->alto - jugador.height) jugador.y = nodo->alto - jugador.height;
 
        // Camara: se acerca al jugador una fraccion cada cuadro (se siente igual a cualquier FPS)
        Vector2 centro = { jugador.x + jugador.width / 2, jugador.y + jugador.height / 2 };
        // t es el porcentaje (entre 0 y 1) de la distancia que la camara recorre en este cuadro.
        // Con cuadros mas largos (dt mayor) t es mayor, asi la camara tarda lo mismo en alcanzar al jugador a cualquier FPS
        float t = 1.0f - expf(-SUAVIZADO_CAMARA * dt);
        // se mueve el target hacia el jugador: (distancia que los separa) * t
        camara.target.x += (centro.x - camara.target.x) * t;
        camara.target.y += (centro.y - camara.target.y) * t;
 
        // La camara no muestra nada fuera del mundo (el detalle esta en la funcion LimitarCamara, al final del archivo)
        LimitarCamara(&camara, nodo);
 
        if (IsKeyPressed(KEY_F1)) verHitbox = !verHitbox;
 
        // Register release action for one frame
        releaseAction = false;
        if (IsActionReleased(ACTION_FIRE)) releaseAction = true;
 
        // Switch control scheme by pressing TAB
        if (IsKeyPressed(KEY_TAB))
        {
            actionSet = !actionSet;
            if (actionSet == 0) SetActionsDefault();
            else SetActionsCursor();
        }

        // Aqui va lo de la interaccion 
        // Solo se decide aqui (en el Update) que zona toca el jugador y si esta interactuando; el texto se dibuja mas abajo, en el Draw
        zonaColision = -1;
        Rectangle caja = HitboxPies(jugador);

        for (int i = 0; i < nodo->numZonasInteraccion; i++)
        {
            if (CheckCollisionRecs(caja, nodo->zonasInteraccion[i].rect))
            {
                zonaColision = i;

                if (IsActionPressed(ACTION_INTERACCION))
                {
                    const ZonaIn *zi = &nodo->zonasInteraccion[i];   // la zona de interaccion (arista) que se esta usando

                    if (zi->zonaDestino != ZONA_NINGUNA)
                    {
                        // CAMBIO DE ZONA: se cambia el nodo actual, se coloca al jugador en el spawn de la arista
                        // y la camara salta de golpe hacia el (si no, se veria deslizarse desde la zona anterior)
                        zonaActual = zi->zonaDestino;
                        nodo = &mapa[zonaActual];
                        jugador.x = zi->spawnPos.x;
                        jugador.y = zi->spawnPos.y;
                        camara.target = (Vector2){ jugador.x + jugador.width / 2, jugador.y + jugador.height / 2 };
                        LimitarCamara(&camara, nodo);

                        zonaColision = -1;           // en la zona nueva todavia no esta tocando ninguna
                        mostrarInteraccion = false;
                    }
                    else
                    {
                        mostrarInteraccion = !mostrarInteraccion; // alterna o activa el mensaje/acción
                    }
                }
                break;   // despues del cambio de zona, este break tambien evita seguir recorriendo las zonas de la zona anterior
            }
        }

        // Si sales de la zona, apagas el mensaje de interacción
        if (zonaColision == -1)
        {
            mostrarInteraccion = false;
        }
        //----------------------------------------------------------------------------------
 
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
 
            ClearBackground(DARKGRAY);
 
            // Todo lo que esta entre BeginMode2D y EndMode2D se mueve con la camara
            BeginMode2D(camara);
 
                DrawRectangle(0, 0, nodo->ancho, nodo->alto, nodo->suelo);   // suelo
                for (int x = 0; x < nodo->ancho; x += 100)
                    for (int y = 0; y < nodo->alto; y += 100)
                        DrawRectangleLines(x, y, 100, 100, (Color){ 190, 175, 135, 255 });     // cuadricula para ver el movimiento
 
                // Decoracion sin colision (caminos, pasto, red): se dibuja primero para quedar debajo
                for (int i = 0; i < nodo->numDecoracion; i++)
                    DrawRectangleRec(nodo->decoracion[i].rect, nodo->decoracion[i].color);
 
                for (int i = 0; i < nodo->numObstaculos; i++)
                {
                    DrawRectangleRec(nodo->obstaculos[i].rect, nodo->obstaculos[i].color);
                    DrawRectangleLinesEx(nodo->obstaculos[i].rect, 3, BLACK);
 
                    // Los objetos pequeños no llevan letrero (nombre NULL); MeasureText con NULL daria error
                    if (nodo->obstaculos[i].nombre != NULL)
                    {
                        int ancho = MeasureText(nodo->obstaculos[i].nombre, 24);
                        DrawText(nodo->obstaculos[i].nombre,
                                 (int)(nodo->obstaculos[i].rect.x + (nodo->obstaculos[i].rect.width - ancho) / 2),
                                 (int)(nodo->obstaculos[i].rect.y + nodo->obstaculos[i].rect.height / 2 - 12),
                                 24, WHITE);
                    }
                }
                
                // Dibujamos la zona de interaccion
                for (int i = 0; i < nodo->numZonasInteraccion; i++)
                    DrawRectangleRec(nodo->zonasInteraccion[i].rect, nodo->zonasInteraccion[i].color);
 
                DrawRectangleRec(jugador, releaseAction? BLUE : RED);
                if (verHitbox) DrawRectangleLinesEx(HitboxPies(jugador), 2, ORANGE);
 
            EndMode2D();
 
            // Interfaz: se dibuja fuera de la camara, asi queda fija en pantalla
            // funcion para escribir texto en la pantalla 
            // los parametros son el texto, la posicion en X (mientras mas alto el numero mas a la derecha se pone), 
            // la posicion en Y (mientras mas alto el numero mas abajo se pone), el tamaño de la letra y el color
            DrawText((actionSet == 0)? "Current input set: WASD (default)" : "Current input set: Arrow keys", 10, 10, 20, WHITE);
            DrawText("Use TAB key to toggles Actions keyset", 10, 50, 20, GREEN);
            DrawText("F1: ver hitbox", 10, 90, 20, ORANGE);

            // %s en TextFormat se reemplaza por un texto: aqui, el nombre de la zona que toca el jugador
            if (zonaColision != -1)
            {
                const ZonaIn *tocada = &nodo->zonasInteraccion[zonaColision];
                DrawText(TextFormat("Colision con zona: %s", tocada->nombre), 10, 130, 20, RED);

                // Si la zona lleva a otra, se avisa a donde (el nombre sale del nodo destino)
                if (tocada->zonaDestino != ZONA_NINGUNA)
                    DrawText(TextFormat("C: ir a %s", mapa[tocada->zonaDestino].nombre), 10, 170, 20, GREEN);
            }

            if (mostrarInteraccion)
            {
                DrawText(TextFormat("Interactuando con zona: %s", nodo->zonasInteraccion[zonaColision].nombre), 10, 170, 20, DARKGREEN);
            }

            // En que zona esta el jugador
            DrawText(TextFormat("Zona: %s", nodo->nombre), 10, screenHeight - 30, 20, WHITE);
 
        EndDrawing();
        //----------------------------------------------------------------------------------
    }
 
    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context - cierra el lienzo
    //--------------------------------------------------------------------------------------
 
    return 0;
}
 
//----------------------------------------------------------------------------------
// Module Functions Definition
//----------------------------------------------------------------------------------
// Check action key/button pressed
// NOTE: Combines key pressed and gamepad button pressed in one action
static bool IsActionPressed(int action)
{
    bool result = false;
 
    if (action < MAX_ACTION) result = (IsKeyPressed(actionInputs[action].key) || IsGamepadButtonPressed(gamepadIndex, actionInputs[action].button));
 
    return result;
}
 
// Check action key/button released
// NOTE: Combines key released and gamepad button released in one action
static bool IsActionReleased(int action)
{
    bool result = false;
 
    if (action < MAX_ACTION) result = (IsKeyReleased(actionInputs[action].key) || IsGamepadButtonReleased(gamepadIndex, actionInputs[action].button));
 
    return result;
}
 
// Check action key/button down
// NOTE: Combines key down and gamepad button down in one action
static bool IsActionDown(int action)
{
    bool result = false;
 
    if (action < MAX_ACTION) result = (IsKeyDown(actionInputs[action].key) || IsGamepadButtonDown(gamepadIndex, actionInputs[action].button));
 
    return result;
}
 
// Set the "default" keyset
// NOTE: Here WASD and gamepad buttons on the left side for movement
static void SetActionsDefault(void)
{
    actionInputs[ACTION_UP].key = KEY_W;
    actionInputs[ACTION_DOWN].key = KEY_S;
    actionInputs[ACTION_LEFT].key = KEY_A;
    actionInputs[ACTION_RIGHT].key = KEY_D;
    actionInputs[ACTION_FIRE].key = KEY_SPACE;
 
    actionInputs[ACTION_UP].button = GAMEPAD_BUTTON_LEFT_FACE_UP;
    actionInputs[ACTION_DOWN].button = GAMEPAD_BUTTON_LEFT_FACE_DOWN;
    actionInputs[ACTION_LEFT].button = GAMEPAD_BUTTON_LEFT_FACE_LEFT;
    actionInputs[ACTION_RIGHT].button = GAMEPAD_BUTTON_LEFT_FACE_RIGHT;
    actionInputs[ACTION_FIRE].button = GAMEPAD_BUTTON_RIGHT_FACE_DOWN;

    actionInputs[ACTION_INTERACCION].key = KEY_C;
    actionInputs[ACTION_INTERACCION].button = GAMEPAD_BUTTON_RIGHT_FACE_LEFT;

}
 
// Set the "alternate" keyset
// NOTE: Here cursor keys and gamepad buttons on the right side for movement
static void SetActionsCursor(void)
{
    actionInputs[ACTION_UP].key = KEY_UP;
    actionInputs[ACTION_DOWN].key = KEY_DOWN;
    actionInputs[ACTION_LEFT].key = KEY_LEFT;
    actionInputs[ACTION_RIGHT].key = KEY_RIGHT;
    actionInputs[ACTION_FIRE].key = KEY_SPACE;
 
    actionInputs[ACTION_UP].button = GAMEPAD_BUTTON_RIGHT_FACE_UP;
    actionInputs[ACTION_DOWN].button = GAMEPAD_BUTTON_RIGHT_FACE_DOWN;
    actionInputs[ACTION_LEFT].button = GAMEPAD_BUTTON_RIGHT_FACE_LEFT;
    actionInputs[ACTION_RIGHT].button = GAMEPAD_BUTTON_RIGHT_FACE_RIGHT;
    actionInputs[ACTION_FIRE].button = GAMEPAD_BUTTON_LEFT_FACE_DOWN;

    actionInputs[ACTION_INTERACCION].key = KEY_C;
    actionInputs[ACTION_INTERACCION].button = GAMEPAD_BUTTON_LEFT_FACE_LEFT;
}
 
// Caja de colision del jugador: una franja baja en los pies, mas angosta que el cuerpo
static Rectangle HitboxPies(Rectangle cuerpo)
{
    // Un Rectangle se escribe { x, y, ancho, alto }, donde (x, y) es la esquina superior izquierda.
    // Y crece hacia abajo, asi que cuerpo.y + cuerpo.height es el borde inferior del jugador (sus pies).
    // Los numeros 6 y 16 se pueden cambiar para hacer la franja mas ancha o mas alta.
    return (Rectangle){
        cuerpo.x + 6,                    // empieza 6 px adentro del borde izquierdo
        cuerpo.y + cuerpo.height - 16,   // sube 16 px desde el borde inferior: ahi empieza la franja
        cuerpo.width - 12,               // 6 px menos por cada lado
        16                               // alto de la franja
    };
}
 
// Despues de mover en X: si la hitbox choca con un edificio, se retrocede lo que se metio en el
static void ResolverEjeX(Rectangle *cuerpo, float dx, const Edificio *edificios, int n)
{
    // cuerpo es un puntero (*) porque la funcion tiene que modificar el rectangulo del jugador original
    // y no una copia; por eso se escribe cuerpo->x en vez de cuerpo.x
 
    for (int i = 0; i < n; i++)
    {
        // La hitbox se calcula de nuevo en cada vuelta: si un edificio ya empujo al jugador, la caja cambio
        // de lugar, y el siguiente edificio hay que revisarlo con la posicion corregida
        Rectangle caja = HitboxPies(*cuerpo);
 
        if (CheckCollisionRecs(caja, edificios[i].rect))
        {
            // GetCollisionRec devuelve el rectangulo donde se superponen la hitbox y el edificio;
            // su ancho es cuanto se metio el jugador en el edificio en el eje X
            Rectangle solape = GetCollisionRec(caja, edificios[i].rect);
 
            // dx > 0: se movia a la derecha, asi que se paso hacia la derecha: se resta para retroceder.
            // dx < 0: se movia a la izquierda: se suma para retroceder hacia la derecha.
            // dx == 0: no se movio en este eje, asi que no se corrige nada (el choque vino del otro eje)
            if (dx > 0) cuerpo->x -= solape.width;
            else if (dx < 0) cuerpo->x += solape.width;
        }
    }
}
 
// Lo mismo para el eje Y
static void ResolverEjeY(Rectangle *cuerpo, float dy, const Edificio *edificios, int n)
{
    // Se llama despues de mover en Y y despues de ResolverEjeX. Hacerlo por separado es lo que permite
    // deslizar por una pared: si caminas en diagonal contra ella, solo se anula el eje que choca
 
    for (int i = 0; i < n; i++)
    {
        Rectangle caja = HitboxPies(*cuerpo);   // se recalcula en cada vuelta, igual que en X
 
        if (CheckCollisionRecs(caja, edificios[i].rect))
        {
            // aqui lo que importa es el alto del solape: cuanto se metio el jugador en el edificio en el eje Y
            Rectangle solape = GetCollisionRec(caja, edificios[i].rect);
 
            // dy > 0: bajaba (Y crece hacia abajo), se resta para subir de regreso.
            // dy < 0: subia, se suma para bajar de regreso
            if (dy > 0) cuerpo->y -= solape.height;
            else if (dy < 0) cuerpo->y += solape.height;
        }
    }
}

// Mantiene la camara dentro de la zona actual. Si la zona cabe completa en la ventana (como el interior del gremio),
// la camara se queda fija en el centro de la zona en lugar de seguir al jugador.
static void LimitarCamara(Camera2D *camara, const NodoMapa *nodo)
{
    // La camara no muestra nada fuera del mundo
    // mitad del area visible medida en el mundo: la camara se centra en target, asi que target no puede acercarse
    // a un borde del mundo mas que eso (con zoom 2 se ve la mitad del mundo, por eso se divide entre el zoom)
    float mitadX = camara->offset.x / camara->zoom;
    float mitadY = camara->offset.y / camara->zoom;

    if (nodo->ancho <= 2 * mitadX)
    {
        camara->target.x = nodo->ancho / 2.0f;          // la zona cabe de lado a lado: centrada
    }
    else
    {
        if (camara->target.x < mitadX) camara->target.x = mitadX;
        if (camara->target.x > nodo->ancho - mitadX) camara->target.x = nodo->ancho - mitadX;
    }

    if (nodo->alto <= 2 * mitadY)
    {
        camara->target.y = nodo->alto / 2.0f;           // la zona cabe de arriba a abajo: centrada
    }
    else
    {
        if (camara->target.y < mitadY) camara->target.y = mitadY;
        if (camara->target.y > nodo->alto - mitadY) camara->target.y = nodo->alto - mitadY;
    }
}


/*
    En raylib vector2 es para 2d, vector3 para 3d y vector4 para RGBA y llevan componentes, que conforman parametros
    si usas funciones sin v como por ejemplo DrawCircle tienes que definir x, y, radio y color pero si usas funciones
    con terminacion en V utilizas un vector como por ejemplo DrawCircleV y le pasas los componentes x,y en forma de 1 parametro
    y solo tienes que poner parametro, radio y color
    si usas vectores los parametros los ingresas cuando inicializas el vector como en position que se muestra en el main      


*/



