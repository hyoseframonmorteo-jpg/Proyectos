#include "MovimientoCamara.h"
#include <math.h>

// Índice del mando activo consultado por las funciones de entrada
int gamepadIndex = 0;

// Tabla de mapeo de teclas y botones por cada ActionType
ActionInput actionInputs[MAX_ACTION] = { 0 };

// Carga el esquema predeterminado (WASD) o alternativo (flechas)
void AplicarControles(bool usarFlechas)
{
    int teclas[MAX_ACTION] = {
        0,
        usarFlechas ? KEY_UP    : KEY_W,
        usarFlechas ? KEY_DOWN  : KEY_S,
        usarFlechas ? KEY_LEFT  : KEY_A,
        usarFlechas ? KEY_RIGHT : KEY_D,
        KEY_SPACE,
        KEY_C
    };
    int botones[MAX_ACTION] = {
        0,
        usarFlechas ? GAMEPAD_BUTTON_RIGHT_FACE_UP    : GAMEPAD_BUTTON_LEFT_FACE_UP,
        usarFlechas ? GAMEPAD_BUTTON_RIGHT_FACE_DOWN  : GAMEPAD_BUTTON_LEFT_FACE_DOWN,
        usarFlechas ? GAMEPAD_BUTTON_RIGHT_FACE_LEFT  : GAMEPAD_BUTTON_LEFT_FACE_LEFT,
        usarFlechas ? GAMEPAD_BUTTON_RIGHT_FACE_RIGHT : GAMEPAD_BUTTON_LEFT_FACE_RIGHT,
        usarFlechas ? GAMEPAD_BUTTON_LEFT_FACE_DOWN   : GAMEPAD_BUTTON_RIGHT_FACE_DOWN,
        usarFlechas ? GAMEPAD_BUTTON_LEFT_FACE_LEFT   : GAMEPAD_BUTTON_RIGHT_FACE_LEFT
    };

    for (int i = 1; i < MAX_ACTION; i++)
    {
        actionInputs[i].key = teclas[i];
        actionInputs[i].button = botones[i];
    }
}

// Inicializa el índice de gamepad y carga el esquema de controles por defecto
void InicializarControles(char *actionSet)
{
    gamepadIndex = 0;
    *actionSet = 0;
    AplicarControles(false);
}

// Cambia el valor de actionSet entre 0 y 1 y actualiza actionInputs
void AlternarControles(char *actionSet)
{
    *actionSet = !(*actionSet);
    AplicarControles(*actionSet != 0);
}

// Evalúa si action se activó en este fotograma por teclado o mando
bool IsActionPressed(int action)
{
    if (action < 0 || action >= MAX_ACTION)
    {
        return false;
    }
    return (IsKeyPressed(actionInputs[action].key) || IsGamepadButtonPressed(gamepadIndex, actionInputs[action].button));
}

// Evalúa si action permanece presionada en este fotograma por teclado o mando
bool IsActionDown(int action)
{
    if (action < 0 || action >= MAX_ACTION)
    {
        return false;
    }
    return (IsKeyDown(actionInputs[action].key) || IsGamepadButtonDown(gamepadIndex, actionInputs[action].button));
}

// Devuelve la subcaja de colisión situada en la base de cuerpo
Rectangle HitboxPies(Rectangle cuerpo)
{
    return (Rectangle){
        cuerpo.x + 6,
        cuerpo.y + cuerpo.height - 16,
        cuerpo.width - 12,
        16
    };
}

// Deshace el solape en un eje (horizontal = true para X, false para Y)
void ResolverEje(Rectangle *cuerpo, float delta, bool horizontal, const Edificio *edificios, int n)
{
    if (delta == 0.0f)
    {
        return;
    }

    for (int i = 0; i < n; i++)
    {
        Rectangle caja = HitboxPies(*cuerpo);

        if (CheckCollisionRecs(caja, edificios[i].rect))
        {
            Rectangle solape = GetCollisionRec(caja, edificios[i].rect);

            if (horizontal)
            {
                if (delta > 0) cuerpo->x -= solape.width;
                else cuerpo->x += solape.width;
            }
            else
            {
                if (delta > 0) cuerpo->y -= solape.height;
                else cuerpo->y += solape.height;
            }
        }
    }
}

// Ubica a jugador en nuevaPos y ajusta la cámara a los límites de nodo
void ReposicionarJugadorYCamara(Rectangle *jugador, Camera2D *camara, const NodoMapa *nodo, Vector2 nuevaPos)
{
    jugador->x = nuevaPos.x;
    jugador->y = nuevaPos.y;
    camara->target = (Vector2){ jugador->x + jugador->width / 2.0f, jugador->y + jugador->height / 2.0f };
    LimitarCamara(camara, nodo);
}

// Avanza el jugador según dt, resuelve colisiones y actualiza camara y distanciaRecorrida
void ActualizarJugadorYCamara(Rectangle *jugador, Camera2D *camara, const NodoMapa *nodo, float dt, float *distanciaRecorrida)
{
    gamepadIndex = 0;

    float xAntes = jugador->x;
    float yAntes = jugador->y;

    float dx = 0.0f;
    float dy = 0.0f;
    if (IsActionDown(ACTION_UP))
    {
        dy -= 1.0f;
    }
    if (IsActionDown(ACTION_DOWN))
    {
        dy += 1.0f;
    }
    if (IsActionDown(ACTION_LEFT))
    {
        dx -= 1.0f;
    }
    if (IsActionDown(ACTION_RIGHT))
    {
        dx += 1.0f;
    }
    if (dx != 0.0f && dy != 0.0f)
    {
        dx *= 0.7071f;
        dy *= 0.7071f;
    }

    jugador->x += dx * VELOCIDAD * dt;
    ResolverEje(jugador, dx, true, nodo->obstaculos, nodo->numObstaculos);

    jugador->y += dy * VELOCIDAD * dt;
    ResolverEje(jugador, dy, false, nodo->obstaculos, nodo->numObstaculos);

    if (jugador->x < 0)
    {
        jugador->x = 0;
    }
    if (jugador->y < 0)
    {
        jugador->y = 0;
    }
    if (jugador->x > nodo->ancho - jugador->width)
    {
        jugador->x = nodo->ancho - jugador->width;
    }
    if (jugador->y > nodo->alto - jugador->height)
    {
        jugador->y = nodo->alto - jugador->height;
    }

    if (distanciaRecorrida != NULL)
    {
        *distanciaRecorrida = hypotf(jugador->x - xAntes, jugador->y - yAntes);
    }

    Vector2 centro = { jugador->x + jugador->width / 2.0f, jugador->y + jugador->height / 2.0f };
    float t = 1.0f - expf(-SUAVIZADO_CAMARA * dt);
    camara->target.x += (centro.x - camara->target.x) * t;
    camara->target.y += (centro.y - camara->target.y) * t;

    LimitarCamara(camara, nodo);
}

// Restringe una coordenada del target de cámara dentro del tamaño de la zona
void LimitarEjeCamara(float *target, float mitad, int limite)
{
    if (limite <= 2 * mitad)
    {
        *target = limite / 2.0f;
        return;
    }
    if (*target < mitad)
    {
        *target = mitad;
    }
    if (*target > limite - mitad)
    {
        *target = limite - mitad;
    }
}

// Limita camara->target para que el encuadre permanezca dentro del área de nodo
void LimitarCamara(Camera2D *camara, const NodoMapa *nodo)
{
    float mitadX = camara->offset.x / camara->zoom;
    float mitadY = camara->offset.y / camara->zoom;

    LimitarEjeCamara(&camara->target.x, mitadX, nodo->ancho);
    LimitarEjeCamara(&camara->target.y, mitadY, nodo->alto);
}