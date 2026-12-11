#include "Zonas.h"
#include "MundoEventos.h"
#include <string.h>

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

// Elementos visuales sin colisión de la ciudad
Edificio decoracion[] = {
    { { 1100,    0,  200, 1600 }, (Color){ 232, 220, 186, 255 }, NULL },
    { {    0,  700, 2400,  200 }, (Color){ 232, 220, 186, 255 }, NULL },
    { {  820,  300,  220,  140 }, (Color){ 170, 190, 120, 255 }, NULL },
    { { 1360,  300,  220,  140 }, (Color){ 170, 190, 120, 255 }, NULL },
    { {  120,  930,  150,   90 }, (Color){ 150, 170, 150, 255 }, NULL },
};

// NPCs de entorno y apoyo repartidos por la ciudad
const NpcMundo npcsCiudad[] = {
    {
        { 1020, 675, 40, 40 },
        "Guardia de la Plaza",
        {
            "Para salir de la ciudad debes hablar primero en el gremio.",
            "Te pediran comprar un pergamino en la tienda y volver a registrarte.",
            "Solo con el permiso de aventurero podras cruzar las murallas."
        },
        3,
        NPC_NORMAL
    },
    {
        { 1330, 675, 40, 40 },
        "Ciudadana Clara",
        {
            "Algunos dicen que el villano no busca destruir el pueblo.",
            "Critica los pergaminos y el control del gremio, aunque muchos temen sus metodos.",
            "Dicen que su dragon nunca fue capturado."
        },
        3,
        NPC_NORMAL
    },
    {
        { 1180, 910, 40, 40 },
        "Aventurero Mateo",
        {
            "Con fragmentos de mana y drops puedes fortalecerte y ganar monedas.",
            "En la tienda venden pergaminos de defensa y pociones basicas.",
            "Si tu equipo cae, descansa en la posada o en la cama de tu casa."
        },
        3,
        NPC_NORMAL
    },
    {
        { 920, 745, 40, 40 },
        "Mensajero Raul",
        {
            "Al norte esta el bosque y mas arriba el refugio del investigador.",
            "Al este queda la ruta volcanica rumbo a la cueva del jefe."
        },
        2,
        NPC_NORMAL
    },
    {
        { 1440, 745, 40, 40 },
        "Artesana Sofia",
        {
            "Los pergaminos son utiles en combate, pero administrar tu equipo es clave.",
            "Revisa tu coleccion con M y acomoda tus criaturas activas."
        },
        2,
        NPC_NORMAL
    }
};

// Puertas y salidas conectadas desde la ciudad (ajustadas a las puertas reales de cada casa)
ZonaIn zonasin[] = {
    { {  450,  510, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta del Gremio",  ZONA_GREMIO,  { 580, 560 } },
    { { 1915,  510, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Tienda", ZONA_TIENDA, { 580, 560 } },
    { {  485, 1350, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Posada", ZONA_POSADA, { 580, 560 } },
    { { 1885, 1350, 60, 40 }, (Color){ 255, 255, 0, 255 }, "Puerta de la Casa",   ZONA_CASA, { 580, 560 } },

    { { 1100,    0, 200,  60 }, ORANGE, "Salida norte: Bosque",    ZONA_NORTE, { 750, 955 } },
    { { 1100, 1540, 200,  60 }, ORANGE, "Salida sur: Zona nevada", ZONA_SUR, { 780, 85 } },
    { { 2340,  700,  60, 200 }, ORANGE, "Salida este: Volcan",     ZONA_ESTE, { 75, 790 } },
    { {    0,  700,  60, 200 }, ORANGE, "Salida oeste: Puerto",    ZONA_OESTE, { 1075, 730 } },
};

// Obstáculos sólidos y muros del interior del gremio (1200x700)
Edificio edificiosGremio[] = {
    { {    0,   0, 1200,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Gremio Norte" },
    { {    0,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Gremio Oeste" },
    { { 1160,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Gremio Este" },
    { {   40, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Gremio Sur Izq" },
    { {  650, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Gremio Sur Der" },

    { {   40,  40,  340, 150 }, DARKBROWN, "Bloque Izquierdo" },
    { {  820,  40,  340, 150 }, DARKBROWN, "Bloque Derecho" },
    { {  380, 125,  340,  65 }, BROWN,     "Mostrador Gremio" },
    { {  210, 470,   90,  90 }, BROWN,     "Mesa Izquierda" },
    { {  235, 425,   40,  35 }, BEIGE,     "Silla Izq Arriba" },
    { {  235, 570,   40,  35 }, BEIGE,     "Silla Izq Abajo" },
    { {  160, 495,   40,  40 }, BEIGE,     "Silla Izq Izq" },
    { {  310, 495,   40,  40 }, BEIGE,     "Silla Izq Der" },
    { {  890, 470,  100, 100 }, BROWN,     "Mesa Derecha" },
    { {  918, 420,   44,  38 }, BEIGE,     "Silla Der Arriba" },
    { {  918, 582,   44,  38 }, BEIGE,     "Silla Der Abajo" },
    { {  835, 498,   42,  44 }, BEIGE,     "Silla Der Izq" },
    { { 1003, 498,   42,  44 }, BEIGE,     "Silla Der Der" },
};

// Decoración sin colisión del interior del gremio
Edificio decoracionGremio[] = {
    { { 450, 380, 300, 180 }, (Color){ 150, 70, 70, 255 }, NULL },
};

// NPCs ubicados detrás del mostrador y en la sala del gremio
const NpcMundo npcsGremio[] = {
    {
        { 530, 80, 40, 40 },
        "Encargado del Gremio",
        {
            "Saludos, aspirante. El gremio tramita el permiso de aventurero.",
            "Primero ve a la tienda y compra un pergamino de captura.",
            "Cuando tengas el pergamino, vuelve aqui para registrarte y recibir el permiso."
        },
        3,
        NPC_GREMIO_EVENTO
    },
    {
        { 235, 380, 40, 40 },
        "Informante del Gremio",
        {
            "Un sujeto misterioso aparecio en las vigas del gremio liberando criaturas.",
            "Dijo que los pergaminos encierran bestias y que el permiso es control.",
            "Aun asi, el gremio protege la ciudad y los caminos."
        },
        3,
        NPC_NORMAL
    },
    {
        { 760, 260, 40, 40 },
        "Archivera Helena",
        {
            "Cada criatura tiene afinidades y estadisticas distintas.",
            "Si te falta dinero, vender drops en la tienda es una buena opcion."
        },
        2,
        NPC_NORMAL
    }
};

// Obstáculos sólidos y muros del interior de la casa (1200x700)
Edificio edificiosCasa[] = {
    { {    0,   0, 1200,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Casa Norte" },
    { {    0,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Casa Oeste" },
    { { 1160,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Casa Este" },
    { {   40, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Casa Sur Izq" },
    { {  650, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Casa Sur Der" },

    { {   40,  40,  540,  45 }, DARKBROWN,                "Muebles cocina" },
    { {   40, 200,  400,  70 }, BROWN,                    "Barra" },
    { {  590,  40,   45, 245 }, DARKGRAY,                 "Pared" },
    { {  720, 215,  440,  55 }, DARKGRAY,                 "Pared" },
    { {  950,  50,  140,  90 }, (Color){ 170, 75, 75, 255 }, "Cama" },
    { {  155, 360,   80, 175 }, BROWN,                    "Mesa" },
    { {  100, 385,   40,  45 }, BEIGE,                    "Silla" },
    { {  100, 460,   40,  55 }, BEIGE,                    "Silla" },
    { {  250, 385,   40,  55 }, BEIGE,                    "Silla" },
    { {  250, 460,   40,  55 }, BEIGE,                    "Silla" },
    { {  640, 410,  280,  85 }, DARKBROWN,                "Mueble" },
};

// Decoración sin colisión del interior de la casa
Edificio decoracionCasa[] = {
    { { 670, 515, 220, 60 }, (Color){ 150, 70, 70, 255 }, NULL },
};

// Obstáculos sólidos y muros del interior de la posada (1200x700)
Edificio edificiosPosada[] = {
    { {    0,   0, 1200,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Posada Norte" },
    { {    0,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Posada Oeste" },
    { { 1160,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Posada Este" },
    { {   40, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Posada Sur Izq" },
    { {  650, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Posada Sur Der" },

    { {   40,  40,  340, 180 }, DARKGRAY,  "Muro Izquierdo" },
    { {  790,  40,  370, 180 }, DARKGRAY,  "Muro Derecho" },
    { {  380, 160,  330,  60 }, BROWN,     "Mostrador Posada" },
    { {   60, 360,  100, 220 }, DARKBROWN, "Sillon" },
    { {  840, 410,  100, 100 }, BROWN,     "Mesa Posada" },
    { {  865, 360,   50,  35 }, BEIGE,     "Silla Arriba" },
    { {  865, 525,   50,  35 }, BEIGE,     "Silla Abajo" },
    { {  955, 435,   35,  50 }, BEIGE,     "Silla Derecha" },
    { { 1070, 220,   90, 300 }, GRAY,      "Escaleras" },
};

// Decoración sin colisión del interior de la posada
Edificio decoracionPosada[] = {
    { {  410, 360, 300, 190 }, (Color){ 150, 70, 70, 255 }, NULL },
    { { 1070, 520,  90,  35 }, (Color){ 180, 40, 40, 255 }, NULL },
};

// NPCs de la posada
const NpcMundo npcsPosada[] = {
    {
        { 530, 115, 40, 40 },
        "Posadero",
        {
            "Bienvenido a la posada.",
            "Puedes descansar aqui para recuperar toda la salud de tu equipo.",
            "Quieres que cure a tus criaturas ahora?"
        },
        3,
        NPC_POSADA_CURAR
    },
    {
        { 870, 440, 40, 40 },
        "Huesped Lucas",
        {
            "Vengo de cruzar la zona volcanica y el calor es brutal.",
            "Asegurate de llevar pociones antes de adentrarte mas."
        },
        2,
        NPC_NORMAL
    }
};

// Obstáculos sólidos y muros del interior de la tienda (1200x700)
Edificio edificiosTienda[] = {
    { {    0,   0, 1200,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Tienda Norte" },
    { {    0,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Tienda Oeste" },
    { { 1160,  40,   40, 660 }, (Color){ 68, 56, 48, 255 }, "Muro Tienda Este" },
    { {   40, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Tienda Sur Izq" },
    { {  650, 660,  510,  40 }, (Color){ 68, 56, 48, 255 }, "Muro Tienda Sur Der" },

    { {  430,  40,   60, 150 }, DARKBROWN, "Bloque Superior" },
    { {  490, 110,  360,  80 }, BROWN,     "Mostrador Tienda" },
    { {   40, 240,   60, 420 }, DARKBROWN, "Estante Izquierdo" },
    { {  310, 270,   85, 250 }, BROWN,     "Estante Centro Izq" },
    { {  700, 270,  100, 250 }, BROWN,     "Estante Centro Der" },
    { { 1100, 240,   60, 420 }, DARKBROWN, "Estante Derecho" },
};

// Decoración sin colisión del interior de la tienda
Edificio decoracionTienda[] = {
    { { 480, 560, 240, 60 }, (Color){ 150, 70, 70, 255 }, NULL },
};

// NPCs de la tienda
const NpcMundo npcsTienda[] = {
    {
        { 650, 65, 40, 40 },
        "Tendero",
        {
            "Bienvenido a la tienda del gremio. Aqui compro drops y vendo pergaminos.",
            "A veces pienso que el villano tiene parte de razon sobre el comercio de bestias...",
            "Pero un invocador necesita pergaminos y pociones para sobrevivir."
        },
        3,
        NPC_TIENDA
    },
    {
        { 220, 420, 40, 40 },
        "Comprador Aurelio",
        {
            "El tendero paga bien por los drops que dejan las criaturas derrotadas.",
            "Sirve mucho para juntar monedas sin depender de la suerte."
        },
        2,
        NPC_NORMAL
    }
};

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

// NPCs ubicados en la Zona Este
const NpcMundo npcsZonaEste[] = {
    {
        { 560, 680, 40, 40 },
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
        "Entrenador de Combate",
        {
            "Listo para probar el combate por turnos?",
            "En guardia!"
        },
        2,
        NPC_PRUEBA_COMBATE
    },
    {
        { 430, 690, 40, 40 },
        "Guardia del Este",
        {
            "El calor de la lava se intensifica hacia el este.",
            "Asegurate de llevar curaciones antes de avanzar."
        },
        2,
        NPC_NORMAL
    },
    {
        { 760, 895, 40, 40 },
        "Geologo Dario",
        {
            "Las rocas de este sector guardan calor de siglos.",
            "Por la salida derecha comienza la ruta hacia la zona del jefe."
        },
        2,
        NPC_NORMAL
    }
};

// Obstáculos sólidos de la Zona Norte
Edificio edificiosZonaNorte[] = {
    { {  130, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  375, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  130, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  375, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 110, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 260, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  130, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  375, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  130, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { {  375, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 750, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1050, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
    { { 1295, 900, 175, 100 }, (Color){ 35, 165, 75, 255 }, NULL},
};

// Decoración sin colisión de la Zona Norte
Edificio decoracionZonaNorte[] = {
    { {  60, 420, 1480, 260 }, (Color){ 245, 130, 35, 255 }, "Camino Horizontal"},
    { { 660,  60,  220, 360 }, (Color){ 245, 130, 35, 255 }, "Camino Vertical Sup."},
    { { 660, 680,  220, 340 }, (Color){ 245, 130, 35, 255 }, "Camino Vertical Inf."},
};

// NPCs de zona segura en la Zona Norte
const NpcMundo npcsZonaNorte[] = {
    {
        { 710, 470, 40, 40 },
        "Aventurera del Bosque",
        {
            "Por este camino del norte se avanza hacia el sector del investigador.",
            "Los slimes y hadas suelen aparecer entre los arboles."
        },
        2,
        NPC_NORMAL
    },
    {
        { 800, 470, 40, 40 },
        "Botanica Iris",
        {
            "Las hierbas de este bosque crecen cerca de los senderos abiertos.",
            "Si sigues hacia arriba entraras en la zona intermedia del investigador."
        },
        2,
        NPC_NORMAL
    }
};

// Obstáculos sólidos de la Zona Oeste
Edificio edificiosZonaOeste[] = {
    { {   0,  240, 760, 250 }, (Color){ 15, 125, 195, 255 }, "Agua Arriba"},
    { {   0,  490, 170, 145 }, (Color){ 15, 125, 195, 255 }, "Agua Izq Muelle Sup"},
    { {   0,  635, 760, 235 }, (Color){ 15, 125, 195, 255 }, "Agua Medio"},
    { {   0,  870, 170, 145 }, (Color){ 15, 125, 195, 255 }, "Agua Izq Muelle Inf"},
    { {   0, 1015, 760, 345 }, (Color){ 15, 125, 195, 255 }, "Agua Abajo"},
    { { 170,  600, 590,  35 }, (Color){ 85,  52,  30, 255 }, "Patas Superior"},
    { { 170,  980, 590,  35 }, (Color){ 85,  52,  30, 255 }, "Patas Inferior"},
    { { 540,  340, 220, 150 }, (Color){ 145, 25,  30, 255 }, "Almacen Norte"},
    { { 600,  720, 160, 150 }, (Color){ 145, 25,  30, 255 }, "Almacen Sur"},
    { { 230,  515,  45,  45 }, (Color){ 111, 78,  55, 255 }, "Barril Muelle Sup."},
    { { 230,  895,  45,  45 }, (Color){ 111, 78,  55, 255 }, "Barril Muelle Inf 1"},
    { { 340,  895,  45,  45 }, (Color){ 111, 78,  55, 255 }, "Barril Muelle Inf 2"},
};

// Decoración sin colisión de la Zona Oeste
Edificio decoracionZonaOeste[] = {
    { { 760,   0, 440, 1600 }, (Color){ 120, 122, 126, 255 }, "Suelo de Ladrillo"},
    { {   0, 240, 760, 1120 }, (Color){  20, 155, 235, 255 }, "Agua sin colision"},
    { { 170, 490, 590,  110 }, (Color){ 165, 105,  65, 255 }, "Muelle Superior"},
    { { 170, 870, 590,  110 }, (Color){ 165, 105,  65, 255 }, "Muelle Inferior"},
};

// NPCs de entorno en el puerto de la Zona Oeste
const NpcMundo npcsZonaOeste[] = {
    {
        { 810, 680, 40, 40 },
        "Pescador del Puerto",
        {
            "En los muelles se ven criaturas rapidas y escurridizas.",
            "Ten cuidado con los cajones sospechosos cerca de los almacenes."
        },
        2,
        NPC_NORMAL
    },
    {
        { 900, 680, 40, 40 },
        "Vigía de Muelle",
        {
            "La brisa marina refresca el puerto, pero el agua es profunda.",
            "Mantente en los muelles y el camino de piedra."
        },
        2,
        NPC_NORMAL
    }
};

// Obstáculos sólidos de la Zona Sur
Edificio edificiosZonaSur[] = {
    { {  220, 120, 220, 110 }, (Color){  20, 145, 225, 255 }, "Carpa Oeste 1"},
    { {  140, 270,  90, 160 }, (Color){  20, 145, 225, 255 }, "Carpa Oeste 2"},
    { {  460, 270,  90, 160 }, (Color){  20, 145, 225, 255 }, "Carpa Oeste 3"},
    { { 1140, 120, 220, 110 }, (Color){  20, 145, 225, 255 }, "Carpa Este 1"},
    { { 1040, 220,  90, 150 }, (Color){  20, 145, 225, 255 }, "Carpa Este 2"},
    { { 1380, 270,  80,  80 }, (Color){  20, 145, 225, 255 }, "Carpa Este 3"},
    { {  320, 300,  80,  80 }, (Color){ 245, 125,  30, 255 }, "Hoguera 1"},
    { { 1180, 270,  80,  80 }, (Color){ 245, 125,  30, 255 }, "Hoguera 2"},
    { {  180, 760,  40,  60 }, (Color){ 215,  35,  35, 255 }, "Diana 1"},
    { {  180, 880,  40,  60 }, (Color){ 215,  35,  35, 255 }, "Diana 2"},
    { {  730, 840,  40,  40 }, (Color){   0,   0,   0, 255 }, "Muñeco 1"},
    { {  850, 840,  40,  40 }, (Color){   0,   0,   0, 255 }, "Muñeco 2"},
    { { 1020, 760,  90, 200 }, (Color){ 245, 165, 185, 255 }, "Armas"},
    { { 1140, 760,  90, 200 }, (Color){ 150,  65, 165, 255 }, "Escudos"},
    { { 1260, 760,  90, 200 }, (Color){ 165, 105,  65, 255 }, "Leños A"},
    { { 1380, 760,  80, 200 }, (Color){ 165, 105,  65, 255 }, "Leños B"},
};

// Decoración sin colisión de la Zona Sur
Edificio decoracionZonaSur[] = {
    { {  60, 440, 1480, 240 }, (Color){ 110, 112, 118, 255 }, "Camino Horizontal"},
    { { 680,  60,  240, 380 }, (Color){ 110, 112, 118, 255 }, "Camino Vertical"},
    { { 270, 760,  320, 210 }, (Color){ 195, 198, 204, 255 }, "Campo Tiro"},
    { { 650, 760,  320, 210 }, (Color){ 195, 198, 204, 255 }, "Campo Central"},
};

// NPCs de entorno en la Zona Sur
const NpcMundo npcsZonaSur[] = {
    {
        { 730, 500, 40, 40 },
        "Guardia del Sur",
        {
            "En la zona nevada aparecen criaturas resistentes como yetis y golems.",
            "La defensa alta absorbe golpes, aunque reduce la agilidad."
        },
        2,
        NPC_NORMAL
    },
    {
        { 830, 500, 40, 40 },
        "Instructor de Campo",
        {
            "Este campamento tiene blancos y maniquies de practica.",
            "Cambia de criatura en combate si el rival tiene ventaja de tipo."
        },
        2,
        NPC_NORMAL
    }
};

/* =========================================================================
   ZONA INTERMEDIA INVESTIGADOR (Bosque / Sendero de Montaña)
   ========================================================================= */
Edificio edificiosIntermediaInvestigador[] = {
    { {  120,  140, 240, 150 }, DARKGREEN, NULL },
    { {  440,  180, 160, 120 }, DARKGREEN, NULL },
    { {  980,  140, 220, 150 }, DARKGREEN, NULL },
    { { 1280,  190, 180, 130 }, DARKGREEN, NULL },
    { {  140,  520, 210, 140 }, DARKGREEN, NULL },
    { {  420,  620, 160, 100 }, GRAY,      "Roca" },
    { { 1030,  520, 220, 140 }, DARKGREEN, NULL },
    { { 1320,  640, 160, 110 }, GRAY,      "Roca" },
    { {  140,  940, 240, 150 }, DARKGREEN, NULL },
    { {  450, 1020, 160, 110 }, DARKGREEN, NULL },
    { {  980,  960, 240, 150 }, DARKGREEN, NULL },
    { { 1280, 1040, 180, 120 }, DARKGREEN, NULL },
};

Edificio decoracionIntermediaInvestigador[] = {
    { {  680,   60, 240, 1280 }, (Color){ 214, 178, 122, 255 }, NULL },
    { {  360,  380, 880,  120 }, (Color){ 214, 178, 122, 255 }, NULL },
    { {  360,  820, 880,  120 }, (Color){ 214, 178, 122, 255 }, NULL },
    { {  650,  420,  20,   40 }, DARKBROWN, NULL },
    { {  930,  860,  20,   40 }, DARKBROWN, NULL },
};

const NpcMundo npcsIntermediaInvestigador[] = {
    {
        { 730, 860, 40, 40 },
        "Rastreador del Sendero",
        {
            "Este tramo conecta el bosque con el refugio del investigador.",
            "Las criaturas aqui ya son mas exigentes, pero el camino es claro."
        },
        2,
        NPC_NORMAL
    },
    {
        { 820, 420, 40, 40 },
        "Guardia de Paso",
        {
            "Si buscas respuestas sobre el villano y sus criaturas, el investigador ha estudiado sus huellas."
        },
        1,
        NPC_NORMAL
    }
};

/* =========================================================================
   ZONA INVESTIGADOR (Mini Pueblo con Curación y Cabaña del Investigador)
   ========================================================================= */
Edificio edificiosInvestigador[] = {
    { {  430, 130, 340, 210 }, BROWN,                    "Cabana Investigador" },
    { {  110, 190, 210, 150 }, (Color){ 135, 92, 62, 255 }, "Casa Oeste" },
    { {  880, 190, 210, 150 }, (Color){ 135, 92, 62, 255 }, "Casa Este" },
    { {  160, 500, 180, 120 }, DARKGREEN,                "Arboleda" },
    { {  860, 500, 180, 120 }, DARKGREEN,                "Arboleda" },
    { {  545, 515, 110,  90 }, SKYBLUE,                  "Fuente Curativa" },
};

Edificio decoracionInvestigador[] = {
    { {  500, 340, 200, 500 }, (Color){ 224, 210, 178, 255 }, NULL },
    { {  180, 380, 840, 100 }, (Color){ 224, 210, 178, 255 }, NULL },
    { {  510, 485, 180, 150 }, (Color){ 170, 205, 225, 255 }, NULL },
};

const NpcMundo npcsInvestigador[] = {
    {
        { 580, 355, 40, 40 },
        "Investigador",
        {
            "El villano se opone a encerrar criaturas en pergaminos y habla con franqueza, aunque sus metodos ponen en riesgo a otros.",
            "Su dragon nunca fue sellado; camina libre a su lado. Si vas al este, preparate bien."
        },
        2,
        NPC_NORMAL
    },
    {
        { 650, 415, 40, 40 },
        "Asistente del Investigador",
        {
            "Aqui puedes consultar notas de campo y descansar antes de dirigirte hacia la ruta del este."
        },
        1,
        NPC_NORMAL
    },
    {
        { 490, 540, 40, 40 },
        "Curandera del Pueblo",
        {
            "Esta fuente tiene aguas restauradoras.",
            "Quieres que cure por completo a todo tu equipo?"
        },
        2,
        NPC_POSADA_CURAR
    }
};

/* =========================================================================
   ZONA INTERMEDIA JEFE (Paso Volcánico y Rocoso)
   ========================================================================= */
Edificio edificiosIntermediaJefe[] = {
    { {  160,  140, 260, 160 }, DARKGRAY, "Roca Volcanica" },
    { {  560,  180, 220, 150 }, DARKGRAY, NULL },
    { { 1040,  140, 280, 170 }, DARKGRAY, "Roca Volcanica" },
    { { 1440,  220, 220, 150 }, DARKGRAY, NULL },
    { {  200,  980, 260, 180 }, DARKGRAY, NULL },
    { {  640, 1020, 240, 160 }, DARKGRAY, "Roca Volcanica" },
    { { 1100,  960, 280, 190 }, DARKGRAY, NULL },
    { { 1480, 1020, 200, 150 }, DARKGRAY, NULL },
};

Edificio decoracionIntermediaJefe[] = {
    { {   60, 580, 1680, 240 }, (Color){ 115, 105, 105, 255 }, NULL },
    { {  420, 340,  180, 240 }, (Color){ 200,  45,  30, 255 }, NULL },
    { { 1260, 820,  200, 220 }, (Color){ 200,  45,  30, 255 }, NULL },
    { {  820, 380,  160, 200 }, (Color){ 200,  45,  30, 255 }, NULL },
};

const NpcMundo npcsIntermediaJefe[] = {
    {
        { 460, 600, 40, 40 },
        "Vigia de Ceniza",
        {
            "Mas adelante se siente el poder del dragon. Revisa tu equipo, tus pociones y tus pergaminos antes de avanzar."
        },
        1,
        NPC_NORMAL
    },
    {
        { 1180, 745, 40, 40 },
        "Aventurero Cansado",
        {
            "Intente detenerlo antes; su velocidad y ataques son implacables si no te adaptas."
        },
        1,
        NPC_NORMAL
    }
};

/* =========================================================================
   ZONA JEFE (Cueva Oscura / Arena del Jefe)
   ========================================================================= */
Edificio edificiosJefe[] = {
    { {    0,   0, 1400,  110 }, (Color){ 42, 38, 44, 255 }, "Muro Cueva Norte" },
    { {    0, 890, 1400,  110 }, (Color){ 42, 38, 44, 255 }, "Muro Cueva Sur" },
    { { 1290,   0,  110, 1000 }, (Color){ 42, 38, 44, 255 }, "Muro Cueva Este" },
    { {  340, 240,   80,   80 }, (Color){ 68, 62, 74, 255 }, "Pilar" },
    { {  340, 680,   80,   80 }, (Color){ 68, 62, 74, 255 }, "Pilar" },
    { {  940, 240,   80,   80 }, (Color){ 68, 62, 74, 255 }, "Pilar" },
    { {  940, 680,   80,   80 }, (Color){ 68, 62, 74, 255 }, "Pilar" },
};

Edificio decoracionJefe[] = {
    { { 120, 380, 1080, 240 }, (Color){ 72, 62, 78, 255 }, NULL },
    { { 540, 280,  360, 440 }, (Color){ 88, 68, 96, 255 }, NULL },
};

const NpcMundo npcsJefe[] = {
    {
        { 860, 480, 44, 44 },
        "El Villano",
        {
            "Los pergaminos son jaulas y el permiso es solo una cadena. Mira a mi dragon y dime si aun estas seguro de tu postura."
        },
        1,
        NPC_NORMAL
    },
    {
        { 1060, 476, 52, 52 },
        "Dragon Ancestral",
        {
            "..."
        },
        1,
        NPC_JEFE
    }
};

// Salidas del interior del gremio
ZonaIn zonasinGremio[] = {
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida del Gremio", ZONA_CIUDAD, { 460, 536 } },
};

// Salidas y puntos interactivos (cama en cuarto superior derecho) del interior de la casa
ZonaIn zonasinCasa[] = {
    { { 940, 145, 160, 40 }, (Color){ 120, 220, 255, 255 }, "Cama de la Casa", ZONA_NINGUNA, { 0, 0 } },
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida de la Casa", ZONA_CIUDAD, { 1895, 1376 } },
};

// Salidas del interior de la posada
ZonaIn zonasinPosada[] = {
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida de la Posada", ZONA_CIUDAD, { 495, 1376 } },
};

// Salidas del interior de la tienda
ZonaIn zonasinTienda[] = {
    { { 550, 640, 100, 60 }, (Color){ 255, 255, 0, 255 }, "Salida de la Tienda", ZONA_CIUDAD, { 1925, 536 } },
};

// Conexiones de salida de la Zona Este
ZonaIn zonasinZonaEste[] = {
    { {  480,    0, 240,  60 }, YELLOW, "Salida Norte",           ZONA_NORTE,           { 1475, 530 } },
    { {  480, 1540, 240,  60 }, YELLOW, "Salida Sur",             ZONA_SUR,             { 1475, 540 } },
    { {    0,  740,  60, 140 }, YELLOW, "Salida Ciudad",          ZONA_CIUDAD,          { 2280, 785 } },
    { { 1140,  740,  60, 140 }, YELLOW, "Salida Intermedia Jefe", ZONA_INTERMEDIA_JEFE, {   80, 680 } },
};

// Conexiones de salida de la Zona Norte
ZonaIn zonasinZonaNorte[] = {
    { {  660,    0, 220,  60 }, YELLOW, "Salida Intermedia Inv.", ZONA_INTERMEDIA_INVESTIGADOR, {  780, 1280 } },
    { {  660, 1020, 220,  60 }, YELLOW, "Salida Ciudad",          ZONA_CIUDAD,                  { 1180,   85 } },
    { {    0,  420,  60, 260 }, YELLOW, "Salida Oeste",           ZONA_OESTE,                   {  870,   85 } },
    { { 1540,  420,  60, 260 }, YELLOW, "Salida Este",            ZONA_ESTE,                    {  580,   85 } },
};

// Conexiones de salida de la Zona Oeste
ZonaIn zonasinZonaOeste[] = {
    { {  760,    0, 260,  60 }, YELLOW, "Salida Norte",  ZONA_NORTE,  {  85, 530 } },
    { { 1140,  620,  60, 260 }, YELLOW, "Salida Ciudad", ZONA_CIUDAD, {  85, 780 } },
    { {  760, 1540, 260,  60 }, YELLOW, "Salida Sur",    ZONA_SUR,    {  85, 540 } },
};

// Conexiones de salida de la Zona Sur
ZonaIn zonasinZonaSur[] = {
    { {  680,   0, 240,  60 }, YELLOW, "Salida Ciudad", ZONA_CIUDAD, { 1180, 1475 } },
    { {    0, 440,  60, 240 }, YELLOW, "Salida Oeste",  ZONA_OESTE,  {  870, 1475 } },
    { { 1540, 440,  60, 240 }, YELLOW, "Salida Este",   ZONA_ESTE,   {  580, 1475 } },
};

// Conexiones de las 4 zonas nuevas
ZonaIn zonasinIntermediaInvestigador[] = {
    { { 680,    0, 240, 60 }, YELLOW, "Entrada Pueblo Investigador", ZONA_INVESTIGADOR, { 580, 780 } },
    { { 680, 1340, 240, 60 }, YELLOW, "Regreso a Zona Norte",        ZONA_NORTE,        { 750,  90 } },
};

ZonaIn zonasinInvestigador[] = {
    { { 540, 605, 120, 35 }, SKYBLUE, "Fuente Curativa",              ZONA_NINGUNA,                 {   0,   0 } },
    { { 500, 840, 200, 60 }, YELLOW,  "Salida a Zona Intermedia Inv.", ZONA_INTERMEDIA_INVESTIGADOR, { 780,  90 } },
};

ZonaIn zonasinIntermediaJefe[] = {
    { {    0, 580, 60, 240 }, YELLOW, "Regreso a Zona Este", ZONA_ESTE, { 1040, 790 } },
    { { 1740, 580, 60, 240 }, YELLOW, "Entrada Cueva Jefe",  ZONA_JEFE, {   80, 480 } },
};

ZonaIn zonasinJefe[] = {
    { { 0, 380, 60, 240 }, YELLOW, "Salida de la Cueva", ZONA_INTERMEDIA_JEFE, { 1640, 680 } },
};

// Tablas de aparición de criaturas
const EntradaAparicion ENTRADAS_ESTE[] = {
    { ESPECIE_GOLEM,    30 },
    { ESPECIE_SABUESO,  30 },
    { ESPECIE_WYVERN,   20 },
    { ESPECIE_FENIX,    20 }
};

const EntradaAparicion ENTRADAS_NORTE[] = {
    { ESPECIE_SLIME,    40 },
    { ESPECIE_GOBLIN,   35 },
    { ESPECIE_HADA,     25 }
};

const EntradaAparicion ENTRADAS_OESTE[] = {
    { ESPECIE_SLIME,    40 },
    { ESPECIE_GOBLIN,   30 },
    { ESPECIE_GRIFO,    30 }
};

const EntradaAparicion ENTRADAS_SUR[] = {
    { ESPECIE_YETI,     40 },
    { ESPECIE_GOLEM,    35 },
    { ESPECIE_HADA,     25 }
};

const EntradaAparicion ENTRADAS_INTERMEDIA_INV[] = {
    { ESPECIE_SLIME,    30 },
    { ESPECIE_GOBLIN,   30 },
    { ESPECIE_HADA,     25 },
    { ESPECIE_GRIFO,    15 }
};

const EntradaAparicion ENTRADAS_INTERMEDIA_JEFE[] = {
    { ESPECIE_GOLEM,    25 },
    { ESPECIE_SABUESO,  30 },
    { ESPECIE_WYVERN,   25 },
    { ESPECIE_FENIX,    20 }
};

// Áreas seguras donde no ocurren encuentros aleatorios
const Rectangle CAMINOS_ESTE[] = {
    { 480,  60, 240, 680 },
    { 480, 880, 240, 660 },
    {  60, 740, 420, 140 },
    { 480, 740, 240, 140 },
    { 720, 740, 420, 140 }
};

const Rectangle CAMINOS_NORTE[] = {
    {  60, 420, 1480, 260 },
    { 660,  60,  220, 360 },
    { 660, 680,  220, 340 }
};

const Rectangle CAMINOS_OESTE[] = {
    { 760,   0, 440, 1600 },
    { 170, 490, 590,  110 },
    { 170, 870, 590,  110 }
};

const Rectangle CAMINOS_SUR[] = {
    {  60, 440, 1480, 240 },
    { 680,  60,  240, 380 },
    { 270, 760,  320, 210 },
    { 650, 760,  320, 210 }
};

const Rectangle CAMINOS_INTERMEDIA_INV[] = {
    { 680,  60, 240, 1280 },
    { 360, 380, 880,  120 },
    { 360, 820, 880,  120 }
};

const Rectangle CAMINOS_INTERMEDIA_JEFE[] = {
    { 60, 580, 1680, 240 }
};

// Arreglo global de nodos que conforma el grafo de zonas
NodoMapa mapa[TOTAL_ZONAS] = { 0 };

#define CONTAR(a) (int)(sizeof(a) / sizeof((a)[0]))

// Carga en mapa[] la configuración completa de cada zona del juego
void InicializarMapa(void)
{
    mapa[ZONA_CIUDAD] = (NodoMapa){
        "Ciudad", 2400, 1600, (Color){ 214, 200, 160, 255 },
        edificios, CONTAR(edificios), decoracion, CONTAR(decoracion), zonasin, CONTAR(zonasin), npcsCiudad, CONTAR(npcsCiudad),
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_GREMIO] = (NodoMapa){
        "Interior del Gremio", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosGremio, CONTAR(edificiosGremio), decoracionGremio, CONTAR(decoracionGremio), zonasinGremio, CONTAR(zonasinGremio), npcsGremio, CONTAR(npcsGremio),
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_CASA] = (NodoMapa){
        "Interior de la Casa", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosCasa, CONTAR(edificiosCasa), decoracionCasa, CONTAR(decoracionCasa), zonasinCasa, CONTAR(zonasinCasa), NULL, 0,
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_POSADA] = (NodoMapa){
        "Interior de la Posada", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosPosada, CONTAR(edificiosPosada), decoracionPosada, CONTAR(decoracionPosada), zonasinPosada, CONTAR(zonasinPosada), npcsPosada, CONTAR(npcsPosada),
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_TIENDA] = (NodoMapa){
        "Interior de la Tienda", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosTienda, CONTAR(edificiosTienda), decoracionTienda, CONTAR(decoracionTienda), zonasinTienda, CONTAR(zonasinTienda), npcsTienda, CONTAR(npcsTienda),
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_ESTE] = (NodoMapa){
        "Zona Este", 1200, 1600, (Color){ 185, 185, 185, 255 },
        edificiosZonaEste, CONTAR(edificiosZonaEste), decoracionZonaEste, CONTAR(decoracionZonaEste), zonasinZonaEste, CONTAR(zonasinZonaEste), npcsZonaEste, CONTAR(npcsZonaEste),
        true, { ENTRADAS_ESTE, CONTAR(ENTRADAS_ESTE) }, CAMINOS_ESTE, CONTAR(CAMINOS_ESTE)
    };
    mapa[ZONA_NORTE] = (NodoMapa){
        "Zona Norte", 1600, 1080, (Color){ 170, 225, 45, 255 },
        edificiosZonaNorte, CONTAR(edificiosZonaNorte), decoracionZonaNorte, CONTAR(decoracionZonaNorte), zonasinZonaNorte, CONTAR(zonasinZonaNorte), npcsZonaNorte, CONTAR(npcsZonaNorte),
        true, { ENTRADAS_NORTE, CONTAR(ENTRADAS_NORTE) }, CAMINOS_NORTE, CONTAR(CAMINOS_NORTE)
    };
    mapa[ZONA_OESTE] = (NodoMapa){
        "Zona Oeste", 1200, 1600, (Color){ 235, 222, 168, 255 },
        edificiosZonaOeste, CONTAR(edificiosZonaOeste), decoracionZonaOeste, CONTAR(decoracionZonaOeste), zonasinZonaOeste, CONTAR(zonasinZonaOeste), npcsZonaOeste, CONTAR(npcsZonaOeste),
        true, { ENTRADAS_OESTE, CONTAR(ENTRADAS_OESTE) }, CAMINOS_OESTE, CONTAR(CAMINOS_OESTE)
    };
    mapa[ZONA_SUR] = (NodoMapa){
        "Zona Sur", 1600, 1200, WHITE,
        edificiosZonaSur, CONTAR(edificiosZonaSur), decoracionZonaSur, CONTAR(decoracionZonaSur), zonasinZonaSur, CONTAR(zonasinZonaSur), npcsZonaSur, CONTAR(npcsZonaSur),
        true, { ENTRADAS_SUR, CONTAR(ENTRADAS_SUR) }, CAMINOS_SUR, CONTAR(CAMINOS_SUR)
    };
    mapa[ZONA_INTERMEDIA_INVESTIGADOR] = (NodoMapa){
        "Zona Intermedia Investigador", 1600, 1400, (Color){ 112, 178, 86, 255 },
        edificiosIntermediaInvestigador, CONTAR(edificiosIntermediaInvestigador), decoracionIntermediaInvestigador, CONTAR(decoracionIntermediaInvestigador),
        zonasinIntermediaInvestigador, CONTAR(zonasinIntermediaInvestigador), npcsIntermediaInvestigador, CONTAR(npcsIntermediaInvestigador),
        true, { ENTRADAS_INTERMEDIA_INV, CONTAR(ENTRADAS_INTERMEDIA_INV) }, CAMINOS_INTERMEDIA_INV, CONTAR(CAMINOS_INTERMEDIA_INV)
    };
    mapa[ZONA_INVESTIGADOR] = (NodoMapa){
        "Pueblo del Investigador", 1200, 900, (Color){ 198, 212, 148, 255 },
        edificiosInvestigador, CONTAR(edificiosInvestigador), decoracionInvestigador, CONTAR(decoracionInvestigador),
        zonasinInvestigador, CONTAR(zonasinInvestigador), npcsInvestigador, CONTAR(npcsInvestigador),
        false, { NULL, 0 }, NULL, 0
    };
    mapa[ZONA_INTERMEDIA_JEFE] = (NodoMapa){
        "Zona Intermedia Jefe", 1800, 1400, (Color){ 142, 74, 68, 255 },
        edificiosIntermediaJefe, CONTAR(edificiosIntermediaJefe), decoracionIntermediaJefe, CONTAR(decoracionIntermediaJefe),
        zonasinIntermediaJefe, CONTAR(zonasinIntermediaJefe), npcsIntermediaJefe, CONTAR(npcsIntermediaJefe),
        true, { ENTRADAS_INTERMEDIA_JEFE, CONTAR(ENTRADAS_INTERMEDIA_JEFE) }, CAMINOS_INTERMEDIA_JEFE, CONTAR(CAMINOS_INTERMEDIA_JEFE)
    };
    mapa[ZONA_JEFE] = (NodoMapa){
        "Cueva del Jefe", 1400, 1000, (Color){ 54, 48, 60, 255 },
        edificiosJefe, CONTAR(edificiosJefe), decoracionJefe, CONTAR(decoracionJefe),
        zonasinJefe, CONTAR(zonasinJefe), npcsJefe, CONTAR(npcsJefe),
        false, { NULL, 0 }, NULL, 0
    };
}

// Renderiza en el espacio de mundo las capas de una zona recibida en nodo
void DibujarZonaMapa(const NodoMapa *nodo, bool verHitbox)
{
    if (nodo == NULL)
    {
        return;
    }

    if (!DibujarSueloZonaTextura(nodo))
    {
        DrawRectangle(0, 0, nodo->ancho, nodo->alto, nodo->suelo);

        Color colorRejilla = { 190, 175, 135, 255 };
        for (int x = 0; x <= nodo->ancho; x += 100)
        {
            DrawLine(x, 0, x, nodo->alto, colorRejilla);
        }
        for (int y = 0; y <= nodo->alto; y += 100)
        {
            DrawLine(0, y, nodo->ancho, y, colorRejilla);
        }
    }

    // Dibuja primero la decoración para que quede por debajo de entidades y obstáculos
    for (int i = 0; i < nodo->numDecoracion; i++)
    {
        if (!DibujarElementoEntorno(&nodo->decoracion[i], true))
        {
            DrawRectangleRec(nodo->decoracion[i].rect, nodo->decoracion[i].color);
        }
    }

    // Dibuja los edificios/obstáculos sólidos y sus etiquetas centradas si tienen nombre
    for (int i = 0; i < nodo->numObstaculos; i++)
    {
        Rectangle r = nodo->obstaculos[i].rect;
        const char *nom = nodo->obstaculos[i].nombre;
        bool dibujado = DibujarElementoEntorno(&nodo->obstaculos[i], false);
        if (!dibujado)
        {
            DrawRectangleRec(r, nodo->obstaculos[i].color);
            DrawRectangleLinesEx(r, 3, BLACK);
        }

        bool etiquetaVisible = (nom != NULL);
        if (etiquetaVisible && dibujado)
        {
            etiquetaVisible = (r.width >= 110.0f && r.height >= 90.0f);
            const char *omitir[7] = { "Roca", "Muro", "Bloque", "Estante", "Pared", "Arboleda", "Escaleras" };
            for (int k = 0; k < 7 && etiquetaVisible; k++)
            {
                if (strncmp(nom, omitir[k], strlen(omitir[k])) == 0)
                {
                    etiquetaVisible = false;
                }
            }
        }
        if (etiquetaVisible)
        {
            int anchoTexto = MeasureText(nom, 24);
            int tx = (int)(r.x + (r.width - anchoTexto) / 2);
            int ty = (int)(r.y + r.height / 2 - 12);
            if (dibujado)
            {
                DrawText(nom, tx + 2, ty + 2, 24, BLACK);
            }
            DrawText(nom, tx, ty, 24, WHITE);
        }

        if (verHitbox)
        {
            DrawRectangleLinesEx(r, 2, ORANGE);
        }
    }

    // Dibuja los rectángulos de transición y zonas interactivas de la zona
    for (int i = 0; i < nodo->numZonasInteraccion; i++)
    {
        if (!DibujarZonaInteraccionTextura(&nodo->zonasInteraccion[i]))
        {
            DrawRectangleRec(nodo->zonasInteraccion[i].rect, nodo->zonasInteraccion[i].color);
        }
        if (verHitbox)
        {
            DrawRectangleLinesEx(nodo->zonasInteraccion[i].rect, 2, SKYBLUE);
        }
    }
}