#include "raylib.h"
#include "Zonas.h"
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
 
//----------------------------------------------------------------------------------
// Constants
//----------------------------------------------------------------------------------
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

    InicializarMapa();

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
 
                DibujarZonaMapa(nodo);
 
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



