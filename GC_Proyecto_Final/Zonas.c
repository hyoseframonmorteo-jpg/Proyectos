#include "Zonas.h"

// Obstáculos sólidos de la ciudad
Edificio edificios[] = {
    { { 300,  250, 360, 260 }, BROWN,   "Gremio" },
    { { 1740, 250, 360, 260 }, BROWN,   "Tienda" },
    { { 300, 1090, 360, 260 }, BROWN,   "Posada" },
    { { 1740, 1090, 360, 260 }, BROWN,  "Casa"   },
    { { 1120, 720, 160, 160 }, SKYBLUE, "Fuente" },

    { { 1010,  640, 80, 24 }, DARKBROWN, NULL },
    { { 1310,  640, 80, 24 }, DARKBROWN, NULL },
    { { 1010,  936, 80, 24 }, DARKBROWN, NULL },
    { { 1310,  936, 80, 24 }, DARKBROWN, NULL },

    { { 1040,  440, 40, 90 }, DARKGREEN, NULL },
    { { 1320,  440, 40, 90 }, DARKGREEN, NULL },
    { { 1040, 1070, 40, 90 }, DARKGREEN, NULL },
    { { 1320, 1070, 40, 90 }, DARKGREEN, NULL },
    { {  810,  640, 90, 40 }, DARKGREEN, NULL },
    { { 1500,  640, 90, 40 }, DARKGREEN, NULL },
    { {  810,  920, 90, 40 }, DARKGREEN, NULL },
    { { 1500,  920, 90, 40 }, DARKGREEN, NULL },

    { {  840,  330, 180, 80 }, DARKBROWN, NULL },
    { {  855,  335, 150, 35 }, GREEN,     NULL },
    { { 1380,  330, 180, 80 }, DARKBROWN, NULL },
    { { 1395,  335, 150, 35 }, GREEN,     NULL },

    { { 1700,  580, 170, 80 }, DARKBROWN, NULL },
    { { 1715,  585, 140, 35 }, GRAY,      NULL },
    { { 1790,  590,  40, 25 }, GOLD,      NULL },
    { { 1900,  960, 110, 70 }, GRAY,      NULL },
    { { 1930,  970,  35, 25 }, GOLD,      NULL },
    { { 1820,  985,  60, 50 }, DARKGRAY,  NULL },

    { {  840, 1190, 180, 90 }, DARKGRAY, "Armas"   },
    { { 1380, 1190, 180, 90 }, GRAY,     "Escudos" },
    { {  880, 1330, 120, 30 }, MAROON,   NULL },
    { { 1450, 1330,  40, 70 }, BEIGE,    NULL },

    { {  250,  580, 70, 70 }, (Color){ 181, 126, 74, 255 }, NULL },
    { {  330,  580, 70, 70 }, (Color){ 181, 126, 74, 255 }, NULL },
    { {  410,  580, 70, 70 }, (Color){ 181, 126, 74, 255 }, NULL },
    { {  510,  600, 40, 40 }, DARKBROWN, NULL },
    { {  560,  600, 40, 40 }, DARKBROWN, NULL },
    { {  300,  950, 60, 50 }, DARKGRAY,  NULL },
    { {  420,  950, 170, 80 }, (Color){ 90, 140, 170, 255 }, NULL },
};
const int n = sizeof(edificios) / sizeof(edificios[0]);

// Elementos visuales sin colisión de la ciudad
Edificio decoracion[] = {
    { { 1100,    0,  200, 1600 }, (Color){ 232, 220, 186, 255 }, NULL },
    { {    0,  700, 2400,  200 }, (Color){ 232, 220, 186, 255 }, NULL },
    { {  820,  300,  220,  140 }, (Color){ 170, 190, 120, 255 }, NULL },
    { { 1360,  300,  220,  140 }, (Color){ 170, 190, 120, 255 }, NULL },
    { {  120,  930,  150,   90 }, (Color){ 150, 170, 150, 255 }, NULL },
};
const int nDeco = sizeof(decoracion) / sizeof(decoracion[0]);

// Puertas y salidas conectadas desde la ciudad
ZonaIn zonasin[] = {
    { {  450,  510, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta del Gremio",  ZONA_GREMIO,  { 580, 560 } },
    { { 1890,  510, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Tienda", ZONA_TIENDA, { 580, 560 } },
    { {  450, 1350, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Posada", ZONA_POSADA, { 580, 560 } },
    { { 1890, 1350, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Casa",   ZONA_CASA, { 580, 560 } },

    { { 1100,    0, 200,  60 }, ORANGE, "Salida norte: Bosque",    ZONA_NORTE, { 750, 955 } },
    { { 1100, 1540, 200,  60 }, ORANGE, "Salida sur: Zona nevada", ZONA_SUR, { 780, 85 } },
    { { 2340,  700,  60, 200 }, ORANGE, "Salida este: Volcan",     ZONA_ESTE, { 75, 790 } },
    { {    0,  700,  60, 200 }, ORANGE, "Salida oeste: Puerto",    ZONA_OESTE, { 1075, 730 } },
};
const int nz = sizeof(zonasin) / sizeof(zonasin[0]);

// Obstáculos sólidos del interior del gremio
Edificio edificiosGremio[] = {
    { {  0,   0, 380, 190 }, DARKBROWN, "Bloque Izquierdo" },
    { { 820,   0, 380, 190 }, DARKBROWN, "Bloque Derecho" },
    { { 380, 125, 340,  65 }, BROWN,     "Mostrador Gremio" },
    { { 210, 470,  90,  90 }, BROWN,     "Mesa Izquierda" },
    { { 235, 425,  40,  35 }, BEIGE,     "Silla Izq Arriba" },
    { { 235, 570,  40,  35 }, BEIGE,     "Silla Izq Abajo" },
    { { 160, 495,  40,  40 }, BEIGE,     "Silla Izq Izq" },
    { { 310, 495,  40,  40 }, BEIGE,     "Silla Izq Der" },
    { { 890, 470, 100, 100 }, BROWN,     "Mesa Derecha" },
    { { 918, 420,  44,  38 }, BEIGE,     "Silla Der Arriba" },
    { { 918, 582,  44,  38 }, BEIGE,     "Silla Der Abajo" },
    { { 835, 498,  42,  44 }, BEIGE,     "Silla Der Izq" },
    { { 1003, 498,  42,  44 }, BEIGE,     "Silla Der Der" },
};
const int nGremio = sizeof(edificiosGremio) / sizeof(edificiosGremio[0]);

// Decoración sin colisión del interior del gremio
Edificio decoracionGremio[] = {
    { { 450, 380, 300, 180 }, (Color){ 150, 70, 70, 255 }, NULL },
};
const int nDecoGremio = sizeof(decoracionGremio) / sizeof(decoracionGremio[0]);

// NPCs ubicados detrás del mostrador en el interior del gremio
static const NpcMundo npcsGremio[] = {
    {
        { 530, 80, 40, 40 },
        BLUE,
        "Encargado del Gremio",
        {
            "Bienvenido al gremio.",
            "Consigue tu primer pergamino en la tienda antes de salir de la ciudad.",
            "Afuera de la ciudad te esperan criaturas salvajes."
        },
        3,
        NPC_NORMAL
    }
};
static const int nNpcsGremio = sizeof(npcsGremio) / sizeof(npcsGremio[0]);

// Obstáculos sólidos del interior de la casa, incluyendo la cama arriba a la derecha
Edificio edificiosCasa[] = {
    { {  0,   0, 580,  85 }, DARKBROWN, "Muebles cocina" },
    { {  0, 200, 440,  70 }, BROWN,     "Barra" },
    { { 590,   0,  45, 285 }, DARKGRAY,  "Pared" },
    { { 720, 215, 480,  55 }, DARKGRAY,  "Pared" },
    { { 950,  50, 140,  90 }, (Color){ 170, 75, 75, 255 }, "Cama" },
    { { 155, 360,  80, 175 }, BROWN,     "Mesa" },
    { { 100, 385,  40,  45 }, BEIGE,     "Silla" },
    { { 100, 460,  40,  55 }, BEIGE,     "Silla" },
    { { 250, 385,  40,  55 }, BEIGE,     "Silla" },
    { { 250, 460,  40,  55 }, BEIGE,     "Silla" },
    { { 640, 410, 280,  85 }, DARKBROWN, "Mueble" },
};
const int nCasa = sizeof(edificiosCasa) / sizeof(edificiosCasa[0]);

// Decoración sin colisión del interior de la casa
Edificio decoracionCasa[] = {
    { { 670, 515, 220, 60 }, (Color){ 150, 70, 70, 255 }, NULL },
};
const int nDecoCasa = sizeof(decoracionCasa) / sizeof(decoracionCasa[0]);

// Obstáculos sólidos del interior de la posada
Edificio edificiosPosada[] = {
    { {   0,   0, 380, 220 }, DARKGRAY,  "Muro Izquierdo" },
    { { 790,   0, 410, 220 }, DARKGRAY,  "Muro Derecho" },
    { { 380, 160, 330,  60 }, BROWN,     "Mostrador Posada" },
    { {  60, 360, 100, 220 }, DARKBROWN, "Sillon" },
    { { 840, 410, 100, 100 }, BROWN,     "Mesa Posada" },
    { { 865, 360,  50,  35 }, BEIGE,     "Silla Arriba" },
    { { 865, 525,  50,  35 }, BEIGE,     "Silla Abajo" },
    { { 955, 435,  35,  50 }, BEIGE,     "Silla Derecha" },
    { { 1110, 220, 90, 300 }, GRAY,      "Escaleras" },
};
const int nPosada = sizeof(edificiosPosada) / sizeof(edificiosPosada[0]);

// Decoración sin colisión del interior de la posada
Edificio decoracionPosada[] = {
    { {  410, 360, 300, 190 }, (Color){ 150, 70, 70, 255 }, NULL },
    { { 1090, 520,  90,  35 }, (Color){ 180, 40, 40, 255 }, NULL },
};
const int nDecoPosada = sizeof(decoracionPosada) / sizeof(decoracionPosada[0]);

// NPC ubicado detrás del mostrador en el interior de la posada
static const NpcMundo npcsPosada[] = {
    {
        { 530, 115, 40, 40 },
        BLUE,
        "Posadero",
        {
            "Bienvenido a la posada.",
            "Puedes descansar aqui para recuperar toda la salud de tu equipo.",
            "Quieres que cure a tus criaturas ahora?"
        },
        3,
        NPC_POSADA_CURAR
    }
};
static const int nNpcsPosada = sizeof(npcsPosada) / sizeof(npcsPosada[0]);

// Obstáculos sólidos del interior de la tienda
Edificio edificiosTienda[] = {
    { {  430,   0,  60, 190 }, DARKBROWN, "Bloque Superior" },
    { {  490, 110, 360,  80 }, BROWN,     "Mostrador Tienda" },
    { {   0, 240, 100, 460 }, DARKBROWN, "Estante Izquierdo" },
    { {  310, 270,  85, 250 }, BROWN,     "Estante Centro Izq" },
    { {  700, 270, 100, 250 }, BROWN,     "Estante Centro Der" },
    { { 1100, 240, 100, 460 }, DARKBROWN, "Estante Derecho" },
};
const int nTienda = sizeof(edificiosTienda) / sizeof(edificiosTienda[0]);

// Decoración sin colisión del interior de la tienda
Edificio decoracionTienda[] = {
    { { 480, 560, 240, 60 }, (Color){ 150, 70, 70, 255 }, NULL },
};
const int nDecoTienda = sizeof(decoracionTienda) / sizeof(decoracionTienda[0]);

// NPCs ubicados detrás del mostrador en el interior de la tienda
static const NpcMundo npcsTienda[] = {
    {
        { 650, 65, 40, 40 },
        BLUE,
        "Tendero",
        {
            "Bienvenido a la tienda del gremio.",
            "Si vas a salir de la ciudad, necesitaras pergaminos.",
            "Mira lo que tengo."
        },
        3,
        NPC_TIENDA
    }
};
static const int nNpcsTienda = sizeof(npcsTienda) / sizeof(npcsTienda[0]);

// Obstáculos sólidos de la Zona Este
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

// Decoración sin colisión de la Zona Este
Edificio decoracionZonaEste[] = {
    { { 480,  60, 240, 680 }, RAYWHITE, "Camino Norte" },
    { { 480, 880, 240, 660 }, RAYWHITE, "Camino Sur" },
    { {  60, 740, 420, 140 }, RAYWHITE, "Camino Oeste" },
    { { 480, 740, 240, 140 }, RAYWHITE, "Centro Cruce" },
    { { 720, 740, 420, 140 }, RAYWHITE, "Camino Este" },
    { {   0, 290, 220,  45 }, (Color){ 210,  35,  35, 255 }, "Lava Izq 1" },
    { { 220, 335, 210,  45 }, (Color){ 210,  35,  35, 255 }, "Lava Izq 2" },
    { { 720, 390, 480,  50 }, (Color){ 210,  35,  35, 255 }, "Lava Derecha" },
};
const int nDecoZonaEste = sizeof(decoracionZonaEste) / sizeof(decoracionZonaEste[0]);

// NPCs ubicados en la Zona Este para probar encuentros y combate por turnos
static const NpcMundo npcsZonaEste[] = {
    {
        { 560, 680, 40, 40 },
        PURPLE,
        "Explorador de Encuentros",
        {
            "Este sendero es ideal para probar encuentros.",
            "Vamos a ver que sale por aqui."
        },
        2,
        NPC_PRUEBA_ENCUENTRO
    },
    {
        { 640, 680, 40, 40 },
        ORANGE,
        "Entrenador de Combate",
        {
            "Listo para probar el combate por turnos?",
            "En guardia!"
        },
        2,
        NPC_PRUEBA_COMBATE
    }
};
static const int nNpcsZonaEste = sizeof(npcsZonaEste) / sizeof(npcsZonaEste[0]);

// Obstáculos sólidos de la Zona Norte
Edificio edificiosZonaNorte[] = {
    { { 130, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 375, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 130, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 375, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 130, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 375, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 130, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 375, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
};
const int nZonaNorte = sizeof(edificiosZonaNorte) / sizeof(edificiosZonaNorte[0]);

// Decoración sin colisión de la Zona Norte
Edificio decoracionZonaNorte[] = {
    { { 60, 420, 1480, 260 }, (Color){ 245, 130, 35, 255 }, "Camino Horizontal"},
    { { 660, 60, 220, 360 }, (Color){ 245, 130, 35, 255 }, "Camino Vertical Sup."},
    { { 660, 680, 220, 340 }, (Color){ 245, 130, 35, 255 }, "Camino Vertical Inf."},
};
const int nDecoZonaNorte = sizeof(decoracionZonaNorte) / sizeof(decoracionZonaNorte[0]);

// Obstáculos sólidos de la Zona Oeste
Edificio edificiosZonaOeste[] = {
    { { 0,  240, 760, 250 }, (Color){ 15, 125, 195, 255 }, "Agua Arriba"},
    { { 0,  490, 170, 145 }, (Color){ 15, 125, 195, 255 }, "Agua Izq Muelle Sup"},
    { { 0,  635, 760, 235 }, (Color){ 15, 125, 195, 255 }, "Agua Medio"},
    { { 0,  870, 170, 145 }, (Color){ 15, 125, 195, 255 }, "Agua Izq Muelle Inf"},
    { { 0, 1015, 760, 345 }, (Color){ 15, 125, 195, 255 }, "Agua Abajo"},
    { { 170, 600, 590, 35 }, (Color){ 85, 52, 30, 255 }, "Patas Superior"},
    { { 170, 980, 590, 35 }, (Color){ 85, 52, 30, 255 }, "Patas Inferior"},
    { { 540, 340, 220, 150 }, (Color){ 145, 25, 30, 255 }, "Almacen Norte"},
    { { 600, 720, 160, 150 }, (Color){ 145, 25, 30, 255 }, "Almacen Sur"},
    { { 230, 515, 45, 45 }, (Color){ 111, 78, 55, 255 }, "Barril Muelle Sup."},
    { { 230, 895, 45, 45 }, (Color){ 111, 78, 55, 255 }, "Barril Muelle Inf 1"},
    { { 340, 895, 45, 45 }, (Color){ 111, 78, 55, 255 }, "Barril Muelle Inf 2"},
};
const int nZonaOeste = sizeof(edificiosZonaOeste) / sizeof(edificiosZonaOeste[0]);

// Decoración sin colisión de la Zona Oeste
Edificio decoracionZonaOeste[] = {
    { { 760, 0, 440, 1600 }, (Color){ 120, 122, 126, 255 }, "Suelo de Ladrillo"},
    { { 0, 240, 760, 1120 }, (Color){ 20, 155, 235, 255 }, "Agua sin colision"},
    { { 170, 490, 590, 110 }, (Color){ 165, 105, 65, 255 }, "Muelle Superior"},
    { { 170, 870, 590, 110 }, (Color){ 165, 105, 65, 255 }, "Muelle Inferior"},
};
const int nDecoZonaOeste = sizeof(decoracionZonaOeste) / sizeof(decoracionZonaOeste[0]);

// Obstáculos sólidos de la Zona Sur
Edificio edificiosZonaSur[] = {
    { {  220, 120, 220, 110 }, (Color){ 20, 145, 225, 255}, "Carpa Oeste 1"},
    { {  140, 270,  90, 160 }, (Color){ 20, 145, 225, 255}, "Carpa Oeste 2"},
    { {  460, 270,  90, 160 }, (Color){ 20, 145, 225, 255}, "Carpa Oeste 3"},
    { { 1140, 120, 220, 110 }, (Color){ 20, 145, 225, 255}, "Carpa Este 1"},
    { { 1040, 220,  90, 150 }, (Color){ 20, 145, 225, 255}, "Carpa Este 2"},
    { { 1380, 270,  80,  80 }, (Color){ 20, 145, 225, 255}, "Carpa Este 3"},
    { {  320, 300, 80, 80 }, (Color){ 245, 125, 30, 255}, "Hoguera 1"},
    { { 1180, 270, 80, 80 }, (Color){ 245, 125, 30, 255}, "Hoguera 2"},
    { { 180, 760, 40, 60 }, (Color){ 215,  35,  35, 255}, "Diana 1"},
    { { 180, 880, 40, 60 }, (Color){ 215,  35,  35, 255}, "Diana 2"},
    { { 730, 840, 40, 40 }, (Color){ 0, 0, 0, 255 }, "Muñeco 1"},
    { { 850, 840, 40, 40 }, (Color){ 0, 0, 0, 255 }, "Muñeco 2"},
    { { 1020, 760, 90, 200 }, (Color){ 245, 165, 185, 255 }, "Armas"},
    { { 1140, 760, 90, 200 }, (Color){ 150,  65, 165, 255 }, "Escudos"},
    { { 1260, 760, 90, 200 }, (Color){ 165, 105,  65, 255}, "Leños A"},
    { { 1380, 760, 80, 200 }, (Color){ 165, 105,  65, 255}, "Leños B"},
};
const int nZonaSur = sizeof(edificiosZonaSur) / sizeof(edificiosZonaSur[0]);

// Decoración sin colisión de la Zona Sur
Edificio decoracionZonaSur[] = {
    { { 60, 440, 1480, 240 }, (Color){ 110, 112, 118, 255}, "Camino Horizontal"},
    { { 680, 60, 240, 380 }, (Color){ 110, 112, 118, 255}, "Camino Vertical"},
    { { 270, 760, 320, 210 }, (Color){ 195, 198, 204, 255}, "Campo Tiro"},
    { { 650, 760, 320, 210 }, (Color){ 195, 198, 204, 255}, "Campo Central"},
};
const int nDecoZonaSur = sizeof(decoracionZonaSur) / sizeof(decoracionZonaSur[0]);

// Salidas del interior del gremio
ZonaIn zonasinGremio[] = {
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida del Gremio", ZONA_CIUDAD, { 460, 536 } },
};
const int nzGremio = sizeof(zonasinGremio) / sizeof(zonasinGremio[0]);

// Salidas y puntos interactivos (cama en cuarto superior derecho) del interior de la casa
ZonaIn zonasinCasa[] = {
    { { 940, 145, 160, 40 }, (Color){ 120, 220, 255, 255 }, "Cama de la Casa", ZONA_NINGUNA, { 0, 0 } },
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida de la Casa", ZONA_CIUDAD, { 1900, 1376 } },
};
const int nzCasa = sizeof(zonasinCasa) / sizeof(zonasinCasa[0]);

// Salidas del interior de la posada
ZonaIn zonasinPosada[] = {
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida de la Posada", ZONA_CIUDAD, { 460, 1376 } },
};
const int nzPosada = sizeof(zonasinPosada) / sizeof(zonasinPosada[0]);

// Salidas del interior de la tienda
ZonaIn zonasinTienda[] = {
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida de la Tienda", ZONA_CIUDAD, { 1900, 536 } },
};
const int nzTienda = sizeof(zonasinTienda) / sizeof(zonasinTienda[0]);

// Conexiones de salida de la Zona Este
ZonaIn zonasinZonaEste[] = {
    { {  480,    0, 240,  60 }, YELLOW, "Salida Norte",  ZONA_NORTE,   {  1475, 530 } },
    { {  480, 1540, 240,  60 }, YELLOW, "Salida Sur",    ZONA_SUR,     {  1475,  540 } },
    { {    0,  740,  60, 140 }, YELLOW, "Salida Ciudad", ZONA_CIUDAD,  { 2280,  785 } },
    { { 1140,  740,  60, 140 }, YELLOW, "Salida IJ",     ZONA_NINGUNA, {  120,  810 } },
};
const int nzZonaEste = sizeof(zonasinZonaEste) / sizeof(zonasinZonaEste[0]);

// Conexiones de salida de la Zona Norte
ZonaIn zonasinZonaNorte[] = {
    { {  660,   0, 220, 60 }, YELLOW, "Salida II",       ZONA_NINGUNA,  {  750,  90 } },
    { {  660, 1020, 220, 60}, YELLOW, "Salida Ciudad",   ZONA_CIUDAD,   {  1180, 85 } },
    { {  0,  420,  60, 260}, YELLOW, "Salida Oeste",     ZONA_OESTE,    {   870, 85 } },
    { { 1540, 420, 60, 260}, YELLOW, "Salida Este",      ZONA_ESTE,     { 580, 85 } },
};
const int nzZonaNorte = sizeof(zonasinZonaNorte) / sizeof(zonasinZonaNorte[0]);

// Conexiones de salida de la Zona Oeste
ZonaIn zonasinZonaOeste[] = {
    { { 760, 0, 260, 60 }, YELLOW, "Salida Norte", ZONA_NORTE, { 85, 530 } },
    { { 1140, 620, 60, 260 }, YELLOW, "Salida Ciudad", ZONA_CIUDAD, { 85, 780 } },
    { { 760, 1540, 260, 60 }, YELLOW, "Salida Sur", ZONA_SUR, { 85, 540 } },
};
const int nzZonaOeste = sizeof(zonasinZonaOeste) / sizeof(zonasinZonaOeste[0]);

// Conexiones de salida de la Zona Sur
ZonaIn zonasinZonaSur[] = {
    { {  680,   0, 240,  60}, YELLOW, "Salida Ciudad", ZONA_CIUDAD, { 1180, 1475 } },
    { {    0, 440,  60, 240}, YELLOW, "Salida Oeste", ZONA_OESTE, { 870, 1475 } },
    { { 1540, 440,  60, 240}, YELLOW, "Salida Este", ZONA_ESTE, { 580, 1475 } },
};
const int nzZonaSur = sizeof(zonasinZonaSur) / sizeof(zonasinZonaSur[0]);

// Tablas de aparición de criaturas por cada zona exterior
static const EntradaAparicion ENTRADAS_ESTE[] = {
    { ESPECIE_SLIME,  45 },
    { ESPECIE_GOBLIN, 40 },
    { ESPECIE_HADA,   15 }
};

static const EntradaAparicion ENTRADAS_NORTE[] = {
    { ESPECIE_SLIME,  60 },
    { ESPECIE_GOBLIN, 30 },
    { ESPECIE_HADA,   10 }
};

static const EntradaAparicion ENTRADAS_OESTE[] = {
    { ESPECIE_SLIME,  50 },
    { ESPECIE_GOBLIN, 35 },
    { ESPECIE_HADA,   15 }
};

static const EntradaAparicion ENTRADAS_SUR[] = {
    { ESPECIE_SLIME,  35 },
    { ESPECIE_GOBLIN, 45 },
    { ESPECIE_HADA,   20 }
};

// Áreas seguras (caminos y muelles) donde no ocurren encuentros aleatorios
static const Rectangle CAMINOS_ESTE[] = {
    { 480,  60, 240, 680 },
    { 480, 880, 240, 660 },
    {  60, 740, 420, 140 },
    { 480, 740, 240, 140 },
    { 720, 740, 420, 140 }
};
static const int nCaminosEste = sizeof(CAMINOS_ESTE) / sizeof(CAMINOS_ESTE[0]);

static const Rectangle CAMINOS_NORTE[] = {
    {  60, 420, 1480, 260 },
    { 660,  60,  220, 360 },
    { 660, 680,  220, 340 }
};
static const int nCaminosNorte = sizeof(CAMINOS_NORTE) / sizeof(CAMINOS_NORTE[0]);

static const Rectangle CAMINOS_OESTE[] = {
    { 760,   0, 440, 1600 },
    { 170, 490, 590,  110 },
    { 170, 870, 590,  110 }
};
static const int nCaminosOeste = sizeof(CAMINOS_OESTE) / sizeof(CAMINOS_OESTE[0]);

static const Rectangle CAMINOS_SUR[] = {
    {  60, 440, 1480, 240 },
    { 680,  60,  240, 380 },
    { 270, 760,  320, 210 },
    { 650, 760,  320, 210 }
};
static const int nCaminosSur = sizeof(CAMINOS_SUR) / sizeof(CAMINOS_SUR[0]);

// Arreglo global de nodos que conforma el grafo de zonas
NodoMapa mapa[TOTAL_ZONAS] = { 0 };

// Carga en mapa[] la configuración completa de cada zona del juego
void InicializarMapa(void)
{
    mapa[ZONA_CIUDAD] = (NodoMapa){
        ZONA_CIUDAD, "Ciudad", CIUDAD_ANCHO, CIUDAD_ALTO, (Color){ 214, 200, 160, 255 },
        edificios, n, decoracion, nDeco, zonasin, nz, NULL, 0,
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_GREMIO] = (NodoMapa){
        ZONA_GREMIO, "Interior del Gremio", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosGremio, nGremio, decoracionGremio, nDecoGremio, zonasinGremio, nzGremio, npcsGremio, nNpcsGremio,
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_CASA] = (NodoMapa){
        ZONA_CASA, "Interior de la Casa", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosCasa, nCasa, decoracionCasa, nDecoCasa, zonasinCasa, nzCasa, NULL, 0,
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_POSADA] = (NodoMapa){
        ZONA_POSADA, "Interior de la Posada", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosPosada, nPosada, decoracionPosada, nDecoPosada, zonasinPosada, nzPosada, npcsPosada, nNpcsPosada,
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_TIENDA] = (NodoMapa){
        ZONA_TIENDA, "Interior de la Tienda", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosTienda, nTienda, decoracionTienda, nDecoTienda, zonasinTienda, nzTienda, npcsTienda, nNpcsTienda,
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_ESTE] = (NodoMapa){
        ZONA_ESTE, "Zona Este", 1200, 1600, (Color){ 185, 185, 185, 255 },
        edificiosZonaEste, nZonaEste, decoracionZonaEste, nDecoZonaEste, zonasinZonaEste, nzZonaEste, npcsZonaEste, nNpcsZonaEste,
        true, { ENTRADAS_ESTE, 3 }, CAMINOS_ESTE, nCaminosEste
    };
    mapa[ZONA_NORTE] = (NodoMapa){
        ZONA_NORTE, "Zona Norte", 1600, 1080, (Color){ 170, 225, 45, 255 },
        edificiosZonaNorte, nZonaNorte, decoracionZonaNorte, nDecoZonaNorte, zonasinZonaNorte, nzZonaNorte, NULL, 0,
        true, { ENTRADAS_NORTE, 3 }, CAMINOS_NORTE, nCaminosNorte
    };
    mapa[ZONA_OESTE] = (NodoMapa){
        ZONA_OESTE, "Zona Oeste", 1200, 1600, (Color){ 235, 222, 168, 255 },
        edificiosZonaOeste, nZonaOeste, decoracionZonaOeste, nDecoZonaOeste, zonasinZonaOeste, nzZonaOeste, NULL, 0,
        true, { ENTRADAS_OESTE, 3 }, CAMINOS_OESTE, nCaminosOeste
    };
    mapa[ZONA_SUR] = (NodoMapa){
        ZONA_SUR, "Zona Sur", 1600, 1200, WHITE,
        edificiosZonaSur, nZonaSur, decoracionZonaSur, nDecoZonaSur, zonasinZonaSur, nzZonaSur, NULL, 0,
        true, { ENTRADAS_SUR, 3 }, CAMINOS_SUR, nCaminosSur
    };
}

// Renderiza en el espacio de mundo las capas de una zona recibida en nodo
void DibujarZonaMapa(const NodoMapa *nodo)
{
    if (nodo == NULL)
    {
        return;
    }

    DrawRectangle(0, 0, nodo->ancho, nodo->alto, nodo->suelo);

    for (int x = 0; x < nodo->ancho; x += 100)
    {
        for (int y = 0; y < nodo->alto; y += 100)
        {
            DrawRectangleLines(x, y, 100, 100, (Color){ 190, 175, 135, 255 });
        }
    }

    // Dibuja primero la decoración para que quede por debajo de entidades y obstáculos
    for (int i = 0; i < nodo->numDecoracion; i++)
    {
        DrawRectangleRec(nodo->decoracion[i].rect, nodo->decoracion[i].color);
    }

    // Dibuja los obstáculos sólidos y sus etiquetas centradas si tienen nombre
    for (int i = 0; i < nodo->numObstaculos; i++)
    {
        DrawRectangleRec(nodo->obstaculos[i].rect, nodo->obstaculos[i].color);
        DrawRectangleLinesEx(nodo->obstaculos[i].rect, 3, BLACK);

        if (nodo->obstaculos[i].nombre != NULL)
        {
            int anchoTexto = MeasureText(nodo->obstaculos[i].nombre, 24);
            DrawText(
                nodo->obstaculos[i].nombre,
                (int)(nodo->obstaculos[i].rect.x + (nodo->obstaculos[i].rect.width - anchoTexto) / 2),
                (int)(nodo->obstaculos[i].rect.y + nodo->obstaculos[i].rect.height / 2 - 12),
                24,
                WHITE
            );
        }
    }

    // Dibuja los NPCs presentes en la zona junto con su nombre superior
    for (int i = 0; i < nodo->numNpcs; i++)
    {
        DrawRectangleRec(nodo->npcs[i].rect, nodo->npcs[i].color);
        DrawRectangleLinesEx(nodo->npcs[i].rect, 2, BLACK);
        if (nodo->npcs[i].nombre != NULL)
        {
            DrawText(
                nodo->npcs[i].nombre,
                (int)nodo->npcs[i].rect.x - 10,
                (int)nodo->npcs[i].rect.y - 22,
                18,
                DARKBLUE
            );
        }
    }

    // Dibuja los rectángulos de transición y zonas interactivas de la zona
    for (int i = 0; i < nodo->numZonasInteraccion; i++)
    {
        DrawRectangleRec(nodo->zonasInteraccion[i].rect, nodo->zonasInteraccion[i].color);
    }
}