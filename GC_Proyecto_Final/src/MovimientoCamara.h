#ifndef MOVIMIENTO_CAMARA_H
#define MOVIMIENTO_CAMARA_H

#include "raylib.h"
#include "Zonas.h"
#include <stdbool.h>

// Velocidad de desplazamiento del jugador en píxeles por segundo
#define VELOCIDAD          220.0f

// Factor de interpolación exponencial para suavizar el seguimiento de la cámara
#define SUAVIZADO_CAMARA   6.0f

// Identificadores de acciones lógicas mapeadas a teclado o mando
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

// Asocia una tecla de teclado y un botón de gamepad a una acción lógica
typedef struct ActionInput {
    int key;
    int button;
} ActionInput;

// Configura el conjunto de controles inicial en actionSet
void InicializarControles(char *actionSet);

// Alterna entre controles por letras (WASD) y flechas direccionales
void AlternarControles(char *actionSet);

// Indica si la acción dada fue presionada en el fotograma actual
bool IsActionPressed(int action);

// Indica si la acción dada se mantiene presionada en el fotograma actual
bool IsActionDown(int action);

// Calcula el rectángulo de colisión inferior asociado a los pies de cuerpo
Rectangle HitboxPies(Rectangle cuerpo);

// Resuelve colisiones de cuerpo en un eje contra los n edificios dados
void ResolverEje(Rectangle *cuerpo, float delta, bool horizontal, const Edificio *edificios, int n);

// Actualiza posición del jugador, colisiones, seguimiento de cámara y distancia recorrida
void ActualizarJugadorYCamara(Rectangle *jugador, Camera2D *camara, const NodoMapa *nodo, float dt, float *distanciaRecorrida);

// Coloca al jugador en nuevaPos y centra la cámara dentro de los límites de nodo
void ReposicionarJugadorYCamara(Rectangle *jugador, Camera2D *camara, const NodoMapa *nodo, Vector2 nuevaPos);

// Restringe camara->target para que la vista no salga de los bordes de nodo
void LimitarCamara(Camera2D *camara, const NodoMapa *nodo);

#endif