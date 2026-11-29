#include "Zonas.h"

    // Definicion de Arreglos por Zona(Edificios, Decoraciones y  Zonas de Interaccion)

    // ===== ZONA 1: LA CIUDAD =====
    // Objetos SOLIDOS: se dibujan y bloquean al jugador. Si el nombre es NULL, el objeto no lleva letrero.
    // Los dos caminos principales quedan libres: la avenida norte-sur ocupa x entre 1100 y 1300,
    // y la este-oeste ocupa y entre 700 y 900. 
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
        { { 730, 840, 40, 40 }, (Color){ 0, 0, 0, 255 }, "Muñeco 1"},
        { { 850, 840, 40, 40 }, (Color){ 0, 0, 0, 255 }, "Muñeco 2"},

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
NodoMapa mapa[TOTAL_ZONAS] = { 0 };

void InicializarMapa(void)
{
    mapa[ZONA_CIUDAD] = (NodoMapa){ ZONA_CIUDAD, "Ciudad", CIUDAD_ANCHO, CIUDAD_ALTO, (Color){ 214, 200, 160, 255 },
        edificios, n, decoracion, nDeco, zonasin, nz};
    mapa[ZONA_GREMIO] = (NodoMapa){ ZONA_GREMIO, "Interior del Gremio", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosGremio, nGremio, decoracionGremio, nDecoGremio, zonasinGremio, nzGremio};
    mapa[ZONA_CASA] = (NodoMapa){ ZONA_CASA, "Interior de la Casa", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosCasa, nCasa, decoracionCasa, nDecoCasa, zonasinCasa, nzCasa};
    mapa[ZONA_POSADA] = (NodoMapa){ ZONA_POSADA, "Interior de la Posada", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosPosada, nPosada, decoracionPosada, nDecoPosada, zonasinPosada, nzPosada};
    mapa[ZONA_TIENDA] = (NodoMapa){ ZONA_TIENDA, "Interior de la Tienda", 1200, 700, (Color){ 120, 90, 60, 255 },
        edificiosTienda, nTienda, decoracionTienda, nDecoTienda, zonasinTienda, nzTienda};
    mapa[ZONA_ESTE] = (NodoMapa){ ZONA_ESTE, "Zona Este", 1200, 1600, (Color){ 185, 185, 185, 255 },
        edificiosZonaEste, nZonaEste, decoracionZonaEste, nDecoZonaEste, zonasinZonaEste, nzZonaEste};
    mapa[ZONA_NORTE] = (NodoMapa){ ZONA_NORTE, "Zona Norte", 1600, 1080, (Color){ 170, 225, 45, 255 },
        edificiosZonaNorte, nZonaNorte, decoracionZonaNorte, nDecoZonaNorte, zonasinZonaNorte, nzZonaNorte};
    mapa[ZONA_OESTE] = (NodoMapa){ ZONA_OESTE, "Zona Oeste", 1200, 1600, (Color){ 235, 222, 168, 255 },
        edificiosZonaOeste, nZonaOeste, decoracionZonaOeste, nDecoZonaOeste, zonasinZonaOeste, nzZonaOeste};
    mapa[ZONA_SUR] = (NodoMapa){ ZONA_SUR, "Zona Sur", 1600, 1200, WHITE,
        edificiosZonaSur, nZonaSur, decoracionZonaSur, nDecoZonaSur, zonasinZonaSur, nzZonaSur};
}

// Dibujado de suelo, cuadricula, decoracion, edificios (obstaculos) y zonasIn

void DibujarZonaMapa(const NodoMapa *nodo)
{
    if (nodo == NULL) return;

    DrawRectangle(0, 0, nodo->ancho, nodo->alto, nodo->suelo);

    for (int x = 0; x < nodo->ancho; x += 100)
    {
        for (int y = 0; y < nodo->alto; y += 100)
        {
            DrawRectangleLines(x, y, 100, 100, (Color){ 190, 175, 135, 255 });
        }
    }

    // Decoracion sin colision (caminos, pasto, red): se dibuja primero para quedar debajo
    for (int i = 0; i < nodo->numDecoracion; i++)
    {
        DrawRectangleRec(nodo->decoracion[i].rect, nodo->decoracion[i].color);
    }

    // Edificios / obstaculos solidos
    for (int i = 0; i < nodo->numObstaculos; i++)
    {
        DrawRectangleRec(nodo->obstaculos[i].rect, nodo->obstaculos[i].color);
        DrawRectangleLinesEx(nodo->obstaculos[i].rect, 3, BLACK);

        if (nodo->obstaculos[i].nombre != NULL)
        {
            int anchoTexto = MeasureText(nodo->obstaculos[i].nombre, 24);
            DrawText(nodo->obstaculos[i].nombre,
                     (int)(nodo->obstaculos[i].rect.x + (nodo->obstaculos[i].rect.width - anchoTexto) / 2),
                     (int)(nodo->obstaculos[i].rect.y + nodo->obstaculos[i].rect.height / 2 - 12),
                     24, WHITE);
        }
    }

    // Zonas de interaccion
    for (int i = 0; i < nodo->numZonasInteraccion; i++)
    {
        DrawRectangleRec(nodo->zonasInteraccion[i].rect, nodo->zonasInteraccion[i].color);
    }
}