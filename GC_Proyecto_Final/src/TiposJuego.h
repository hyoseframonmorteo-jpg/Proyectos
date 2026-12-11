#ifndef TIPOS_JUEGO_H
#define TIPOS_JUEGO_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_BANDERAS 16
#define MAX_EQUIPO 3
#define MAX_COLECCION 30
#define CURACION_POCION 20

enum {
    BANDERA_PRIMER_PERGAMINO = 1,
    BANDERA_PERMISO_GREMIO = 2
};

typedef enum EspecieId {
    ESPECIE_SLIME = 0,
    ESPECIE_GOBLIN,
    ESPECIE_HADA,
    ESPECIE_GOLEM,
    ESPECIE_WYVERN,
    ESPECIE_GRIFO,
    ESPECIE_YETI,
    ESPECIE_SABUESO,
    ESPECIE_FENIX,
    ESPECIE_DRAGON,
    TOTAL_ESPECIES
} EspecieId;

typedef struct EspecieInfo {
    const char *nombre;
    int rango;
    int hpBase;
    int ataqueBase;
    int defensaBase;
    int velocidadBase;
    bool esJefe;
} EspecieInfo;

typedef struct Criatura {
    int especie;
    int variante;
    int nivel;
    int hp;
    int hpMax;
    int ataque;
    int defensa;
    int velocidad;
} Criatura;

typedef struct Inventario {
    int monedas;
    int pergaminos;
    int pociones;
    int pergaminosDefensa;
    int fragmentosMana;
    int fragmentosManaGrandes;
    int dropsVendibles;
} Inventario;

typedef struct Coleccion {
    Criatura lista[MAX_COLECCION];
    int total;
    int equipo[MAX_EQUIPO];
    int numEquipo;
} Coleccion;

typedef struct EntradaAparicion {
    int especie;
    int peso;
} EntradaAparicion;

typedef struct TablaAparicion {
    const EntradaAparicion *entradas;
    int cantidad;
} TablaAparicion;

typedef struct Encuentros {
    float umbralDistancia;
    float probabilidad;
    float acumulada;
    float cooldown;
} Encuentros;

typedef struct Rng {
    uint32_t estado;
} Rng;

typedef struct ArchivoGuardado {
    int zonaActual;
    float jugadorX;
    float jugadorY;
    int banderas[MAX_BANDERAS];
    Inventario inventario;
    Coleccion coleccion;
    uint32_t rngEstado;
} ArchivoGuardado;

typedef struct ItemTienda {
    const char *nombre;
    const char *descripcion;
    int precio;
    int tipoItem;
    int cantidad;
} ItemTienda;

extern const EspecieInfo ESPECIES[TOTAL_ESPECIES];
extern const char *NOMBRE_VARIANTE[4];
extern const ItemTienda TIENDA_ITEMS[];
extern const int NUM_TIENDA_ITEMS;

Criatura CrearCriatura(int especie, int variante);
bool CriaturaCurar(Criatura *c, int cantidad);
bool CombinarFragmentosMana(Inventario *inv);
bool MejorarStatCriatura(Criatura *c, Inventario *inv, int stat);

void InventarioIniciar(Inventario *inv, int monedas, int pergaminos, int pociones);

void ColeccionIniciar(Coleccion *col);
bool ColeccionAgregar(Coleccion *col, Criatura c);
bool ColeccionEnEquipo(const Coleccion *col, int idx);
bool ColeccionAlternarEquipo(Coleccion *col, int idx);
bool ColeccionIntercambiarEquipo(Coleccion *col, int slotA, int slotB);
void ColeccionCurarTodo(Coleccion *col);

void RngIniciar(Rng *rng, uint32_t semilla);
uint32_t RngSiguiente(Rng *rng);
int SortearEspecie(const TablaAparicion *tabla, Rng *rng);
int SortearVariante(Rng *rng);

void EncuentrosIniciar(Encuentros *enc, float umbral, float prob, float cooldown);
bool EncuentrosAvanzar(Encuentros *enc, float distancia, Rng *rng);

float ProbabilidadCaptura(const Criatura *c, int pergaminos);
bool IntentarCaptura(const Criatura *c, int pergaminosUsados, Rng *rng);
int CalcularDanioCombate(const Criatura *atacante, const Criatura *defensor, Rng *rng);

bool GuardarPartida(const char *ruta, const ArchivoGuardado *datos);
bool CargarPartida(const char *ruta, ArchivoGuardado *datos, int totalZonas);

#endif