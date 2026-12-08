#include "MovimientoCamara.h"
#include <math.h>

// Índice del mando activo consultado por las funciones de entrada
int gamepadIndex = 0;

// Tabla de mapeo de teclas y botones por cada ActionType
ActionInput actionInputs[MAX_ACTION] = { 0 };

// Asigna el mapeo predeterminado con WASD y botón de interacción C
void SetActionsDefault(void)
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

// Asigna el mapeo alternativo con teclas de flecha
void SetActionsCursor(void)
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

// Inicializa el índice de gamepad y carga el esquema de controles por defecto
void InicializarControles(char *actionSet)
{
    gamepadIndex = 0;
    *actionSet = 0;
    SetActionsDefault();
}

// Cambia el valor de actionSet entre 0 y 1 y actualiza actionInputs
void AlternarControles(char *actionSet)
{
    *actionSet = !(*actionSet);
    if (*actionSet == 0)
    {
        SetActionsDefault();
    }
    else
    {
        SetActionsCursor();
    }
}

// Evalúa si action se activó en este fotograma por teclado o mando
bool IsActionPressed(int action)
{
    bool result = false;
    if (action < MAX_ACTION)
    {
        result = (IsKeyPressed(actionInputs[action].key) || IsGamepadButtonPressed(gamepadIndex, actionInputs[action].button));
    }
    return result;
}

// Evalúa si action se liberó en este fotograma por teclado o mando
bool IsActionReleased(int action)
{
    bool result = false;
    if (action < MAX_ACTION)
    {
        result = (IsKeyReleased(actionInputs[action].key) || IsGamepadButtonReleased(gamepadIndex, actionInputs[action].button));
    }
    return result;
}

// Evalúa si action permanece presionada en este fotograma por teclado o mando
bool IsActionDown(int action)
{
    bool result = false;
    if (action < MAX_ACTION)
    {
        result = (IsKeyDown(actionInputs[action].key) || IsGamepadButtonDown(gamepadIndex, actionInputs[action].button));
    }
    return result;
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

// Deshace el solape horizontal de cuerpo respecto a los n edificios
void ResolverEjeX(Rectangle *cuerpo, float dx, const Edificio *edificios, int n)
{
    for (int i = 0; i < n; i++)
    {
        Rectangle caja = HitboxPies(*cuerpo);

        if (CheckCollisionRecs(caja, edificios[i].rect))
        {
            Rectangle solape = GetCollisionRec(caja, edificios[i].rect);

            if (dx > 0)
            {
                cuerpo->x -= solape.width;
            }
            else if (dx < 0)
            {
                cuerpo->x += solape.width;
            }
        }
    }
}

// Deshace el solape vertical de cuerpo respecto a los n edificios
void ResolverEjeY(Rectangle *cuerpo, float dy, const Edificio *edificios, int n)
{
    for (int i = 0; i < n; i++)
    {
        Rectangle caja = HitboxPies(*cuerpo);

        if (CheckCollisionRecs(caja, edificios[i].rect))
        {
            Rectangle solape = GetCollisionRec(caja, edificios[i].rect);

            if (dy > 0)
            {
                cuerpo->y -= solape.height;
            }
            else if (dy < 0)
            {
                cuerpo->y += solape.height;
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

// Avanza el jugador según dt, resuelve colisiones y actualiza camara, releaseAction y distanciaRecorrida
void ActualizarJugadorYCamara(Rectangle *jugador, Camera2D *camara, const NodoMapa *nodo, float dt, bool *releaseAction, float *distanciaRecorrida)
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
    ResolverEjeX(jugador, dx, nodo->obstaculos, nodo->numObstaculos);

    jugador->y += dy * VELOCIDAD * dt;
    ResolverEjeY(jugador, dy, nodo->obstaculos, nodo->numObstaculos);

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

    *releaseAction = false;
    if (IsActionReleased(ACTION_FIRE))
    {
        *releaseAction = true;
    }
}

// Limita camara->target para que el encuadre permanezca dentro del área de nodo
void LimitarCamara(Camera2D *camara, const NodoMapa *nodo)
{
    float mitadX = camara->offset.x / camara->zoom;
    float mitadY = camara->offset.y / camara->zoom;

    if (nodo->ancho <= 2 * mitadX)
    {
        camara->target.x = nodo->ancho / 2.0f;
    }
    else
    {
        if (camara->target.x < mitadX)
        {
            camara->target.x = mitadX;
        }
        if (camara->target.x > nodo->ancho - mitadX)
        {
            camara->target.x = nodo->ancho - mitadX;
        }
    }

    if (nodo->alto <= 2 * mitadY)
    {
        camara->target.y = nodo->alto / 2.0f;
    }
    else
    {
        if (camara->target.y < mitadY)
        {
            camara->target.y = mitadY;
        }
        if (camara->target.y > nodo->alto - mitadY)
        {
            camara->target.y = nodo->alto - mitadY;
        }
    }
}