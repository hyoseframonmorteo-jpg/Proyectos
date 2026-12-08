#ifndef SISTEMAS_H
#define SISTEMAS_H

#include <stdint.h>
#include <stdbool.h>

// Cantidad máxima de banderas de estado disponibles en el juego
#define MAX_BANDERAS 8

// Cantidad de variantes visuales y de bonificación de una criatura
#define TOTAL_VARIANTES 4

// Capacidad máxima del equipo activo y de la colección de criaturas
#define MAX_EQUIPO 3
#define MAX_COLECCION 24

// Identificadores de banderas de progreso y eventos
typedef enum IdBandera {
    BANDERA_PRIMER_PERGAMINO = 0
} IdBandera;

// Estado interno del generador pseudoaleatorio xorshift32
typedef struct Rng {
    uint32_t estado;
} Rng;

// Categorías de rango para las especies de criaturas
typedef enum RangoCriatura {
    RANGO_E = 0,
    RANGO_D,
    RANGO_C,
    RANGO_B,
    RANGO_A,
    RANGO_S
} RangoCriatura;

// Identificadores de las especies registradas en el catálogo
typedef enum IdEspecie {
    ESPECIE_SLIME = 0,
    ESPECIE_GOBLIN,
    ESPECIE_HADA,
    TOTAL_ESPECIES
} IdEspecie;

// Definición base de una especie en el catálogo estático
typedef struct EspecieDef {
    const char *nombre;
    RangoCriatura rango;
    int hp;
    int ataque;
    int defensa;
    int velocidad;
    float dificultadCaptura;
} EspecieDef;

// Instancia individual de una criatura en combate o colección
typedef struct Criatura {
    int especie;
    int variante;
    char apodo[32];
    int hp;
    int hpMax;
    int ataque;
    int defensa;
    int velocidad;
} Criatura;

// Entrada ponderada dentro de una tabla de aparición de zona
typedef struct EntradaAparicion {
    int especie;
    int peso;
} EntradaAparicion;

// Conjunto de especies posibles y sus pesos relativos en una zona
typedef struct TablaAparicion {
    const EntradaAparicion *entradas;
    int cantidad;
} TablaAparicion;

// Acumulador de distancia y probabilidad para disparar encuentros aleatorios
typedef struct Encuentros {
    float paso;
    float probabilidad;
    float minimo;
    float acumulado;
    float desdeUltimo;
} Encuentros;

// Inventario del jugador con moneda y cantidades de objetos
typedef struct Inventario {
    int monedas;
    int pergaminos;
    int pociones;
} Inventario;

// Colección de criaturas capturadas y equipo activo por índices
typedef struct Coleccion {
    Criatura lista[MAX_COLECCION];
    int total;
    int equipo[MAX_EQUIPO];
    int numEquipo;
} Coleccion;

// Artículo disponible en el catálogo de la tienda
typedef struct ItemTienda {
    const char *nombre;
    const char *descripcion;
    int precio;
    bool esPergamino;
    int cantidad;
} ItemTienda;

// Estructura de persistencia binaria para guardar y cargar partida
typedef struct ArchivoGuardado {
    uint32_t magia;
    uint16_t version;
    int zonaActual;
    float jugadorX;
    float jugadorY;
    int banderas[MAX_BANDERAS];
    Inventario inventario;
    Coleccion coleccion;
    uint32_t rngEstado;
} ArchivoGuardado;

extern const EspecieDef ESPECIES[TOTAL_ESPECIES];
extern const char *NOMBRE_VARIANTE[TOTAL_VARIANTES];
extern const ItemTienda TIENDA_ITEMS[];
extern const int NUM_TIENDA_ITEMS;

// Inicializa el generador r con la semilla indicada
void RngIniciar(Rng *r, uint32_t semilla);

// Genera y devuelve el siguiente entero de 32 bits sin signo
uint32_t RngSiguiente(Rng *r);

// Devuelve un número decimal en el rango [0.0f, 1.0f)
float RngFloat(Rng *r);

// Devuelve un entero aleatorio dentro del rango inclusivo [min, max]
int RngRango(Rng *r, int min, int max);

// Construye una instancia de Criatura a partir de su especie y variante
Criatura CrearCriatura(int especie, int variante);

// Selecciona una especie aleatoria de la tabla t según sus pesos
int SortearEspecie(const TablaAparicion *t, Rng *rng);

// Sortea una variante (0 normal o 1..3 con bonificación) usando rng
int SortearVariante(Rng *rng);

// Configura los parámetros de distancia y probabilidad de encuentros
void EncuentrosIniciar(Encuentros *e, float paso, float probabilidad, float minimo);

// Avanza el contador de distancia y devuelve true si se dispara un encuentro
bool EncuentrosAvanzar(Encuentros *e, float distancia, Rng *rng);

// Inicializa el inventario con moneda inicial y cantidades base de objetos
void InventarioIniciar(Inventario *inv, int monedas, int pergaminos, int pociones);

// Inicializa la colección vacía y restablece los espacios del equipo activo
void ColeccionIniciar(Coleccion *col);

// Agrega c a la colección y la suma al equipo activo si hay espacio
bool ColeccionAgregar(Coleccion *col, Criatura c);

// Alterna la presencia del índice idx en el equipo activo
bool ColeccionAlternarEquipo(Coleccion *col, int idx);

// Devuelve true si la criatura en idx pertenece actualmente al equipo activo
bool ColeccionEnEquipo(const Coleccion *col, int idx);

// Restaura los puntos de salud de todas las criaturas en la colección
void ColeccionCurarTodo(Coleccion *col);

// Cura en cantidad puntos de salud a la criatura indicada y devuelve true si hubo efecto
bool CriaturaCurar(Criatura *c, int cantidad);

// Calcula el daño físico infligido por atacante sobre defensor usando rng
int CalcularDanioCombate(const Criatura *atacante, const Criatura *defensor, Rng *rng);

// Calcula la probabilidad de capturar a salvaje usando un pergamino
float ProbabilidadCaptura(const Criatura *salvaje, int pergaminos);

// Resuelve un intento de captura y devuelve true si la criatura es atrapada
bool IntentarCaptura(const Criatura *salvaje, int pergaminos, Rng *rng);

// Guarda el estado de partida en archivo en formato binario
bool GuardarPartida(const char *archivo, const ArchivoGuardado *datos);

// Lee y valida un archivo binario de partida guardada en datos usando totalZonas como límite superior
bool CargarPartida(const char *archivo, ArchivoGuardado *datos, int totalZonas);

#endif