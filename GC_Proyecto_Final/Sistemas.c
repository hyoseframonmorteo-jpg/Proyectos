#include "sistemas.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

// Firma mágica y versión actual del archivo binario de guardado
#define SAVE_MAGIA   0x424C5253u
#define SAVE_VERSION 1u

// Catálogo de artículos disponibles para comprar en la tienda
const ItemTienda TIENDA_ITEMS[] = {
    { "Pergamino de Captura", "Permite capturar criaturas en encuentros y desbloquea la salida.", 25, true, 1 },
    { "Pocion Basica", "Restaura 20 HP a una criatura en menu o combate.", 15, false, 1 }
};
const int NUM_TIENDA_ITEMS = sizeof(TIENDA_ITEMS) / sizeof(TIENDA_ITEMS[0]);

// Inicializa el estado del generador xorshift32 evitando la semilla cero
void RngIniciar(Rng *r, uint32_t semilla)
{
    if (semilla != 0)
    {
        r->estado = semilla;
    }
    else
    {
        r->estado = 0x9E3779B9u;
    }
}

// Aplica desplazamientos y operaciones XOR para avanzar el estado de r
uint32_t RngSiguiente(Rng *r)
{
    uint32_t x = r->estado;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    r->estado = x;
    return x;
}

// Convierte los 24 bits superiores de RngSiguiente en un flotante normalizado
float RngFloat(Rng *r)
{
    return (RngSiguiente(r) >> 8) * (1.0f / 16777216.0f);
}

// Calcula un entero uniforme entre min y max inclusive
int RngRango(Rng *r, int min, int max)
{
    if (max <= min)
    {
        return min;
    }

    uint32_t amplitud = (uint32_t)(max - min + 1);
    return min + (int)(RngSiguiente(r) % amplitud);
}

// Catálogo estático de especies disponibles en el juego
const EspecieDef ESPECIES[TOTAL_ESPECIES] = {
    [ESPECIE_SLIME] = {
        .nombre = "Slime",
        .rango = RANGO_E,
        .hp = 30,
        .ataque = 8,
        .defensa = 4,
        .velocidad = 12,
        .dificultadCaptura = 0.10f
    },
    [ESPECIE_GOBLIN] = {
        .nombre = "Goblin",
        .rango = RANGO_E,
        .hp = 40,
        .ataque = 12,
        .defensa = 6,
        .velocidad = 9,
        .dificultadCaptura = 0.25f
    },
    [ESPECIE_HADA] = {
        .nombre = "Hada",
        .rango = RANGO_D,
        .hp = 28,
        .ataque = 7,
        .defensa = 5,
        .velocidad = 14,
        .dificultadCaptura = 0.45f
    }
};

// Etiquetas descriptivas para cada variante de criatura
const char *NOMBRE_VARIANTE[TOTAL_VARIANTES] = {
    "",
    "Verde",
    "Azul",
    "Rojo"
};

// Crea una criatura con sus estadísticas base y aplica el 10% extra según la variante
Criatura CrearCriatura(int especie, int variante)
{
    const EspecieDef *e = &ESPECIES[especie];
    Criatura c;

    memset(&c, 0, sizeof(c));
    c.especie = especie;
    c.variante = variante;
    snprintf(c.apodo, sizeof(c.apodo), "%s", e->nombre);

    c.hpMax = e->hp;
    c.ataque = e->ataque;
    c.defensa = e->defensa;
    c.velocidad = e->velocidad;

    if (variante == 1)
    {
        c.defensa = c.defensa * 110 / 100;
    }
    if (variante == 2)
    {
        c.velocidad = c.velocidad * 110 / 100;
    }
    if (variante == 3)
    {
        c.ataque = c.ataque * 110 / 100;
    }

    c.hp = c.hpMax;
    return c;
}

// Elige una especie de t ponderando por el campo peso de cada entrada
int SortearEspecie(const TablaAparicion *t, Rng *rng)
{
    int total = 0;
    for (int i = 0; i < t->cantidad; i++)
    {
        total += t->entradas[i].peso;
    }
    if (total <= 0)
    {
        return -1;
    }

    int tirada = RngRango(rng, 1, total);
    for (int i = 0; i < t->cantidad; i++)
    {
        tirada -= t->entradas[i].peso;
        if (tirada <= 0)
        {
            return t->entradas[i].especie;
        }
    }

    return -1;
}

// Devuelve 0 en el 85% de los casos y una variante del 1 al 3 en el 15% restante
int SortearVariante(Rng *rng)
{
    int tirada = RngRango(rng, 1, 100);
    if (tirada <= 85)
    {
        return 0;
    }
    return 1 + (tirada - 86) % 3;
}

// Establece el umbral de paso, probabilidad por paso y distancia mínima de seguridad
void EncuentrosIniciar(Encuentros *e, float paso, float probabilidad, float minimo)
{
    e->paso = paso;
    e->probabilidad = probabilidad;
    e->minimo = minimo;
    e->acumulado = 0.0f;
    e->desdeUltimo = 0.0f;
}

// Acumula distancia recorrida y evalúa la probabilidad cada vez que se completa un paso
bool EncuentrosAvanzar(Encuentros *e, float distancia, Rng *rng)
{
    e->acumulado += distancia;
    e->desdeUltimo += distancia;

    if (e->desdeUltimo < e->minimo)
    {
        if (e->acumulado >= e->paso)
        {
            e->acumulado = fmodf(e->acumulado, e->paso);
        }
        return false;
    }

    while (e->acumulado >= e->paso)
    {
        e->acumulado -= e->paso;
        if (RngFloat(rng) < e->probabilidad)
        {
            e->desdeUltimo = 0.0f;
            e->acumulado = 0.0f;
            return true;
        }
    }

    return false;
}

// Asigna los valores iniciales de monedas, pergaminos y pociones en inv
void InventarioIniciar(Inventario *inv, int monedas, int pergaminos, int pociones)
{
    inv->monedas = monedas;
    inv->pergaminos = pergaminos;
    inv->pociones = pociones;
}

// Vacía la colección y marca todos los espacios del equipo activo como libres
void ColeccionIniciar(Coleccion *col)
{
    memset(col, 0, sizeof(*col));
    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        col->equipo[i] = -1;
    }
}

// Añade c a la colección y lo asigna al equipo activo si hay huecos disponibles
bool ColeccionAgregar(Coleccion *col, Criatura c)
{
    if (col->total >= MAX_COLECCION)
    {
        return false;
    }

    int idx = col->total;
    col->lista[idx] = c;
    col->total++;

    if (col->numEquipo < MAX_EQUIPO)
    {
        for (int i = 0; i < MAX_EQUIPO; i++)
        {
            if (col->equipo[i] == -1)
            {
                col->equipo[i] = idx;
                col->numEquipo++;
                break;
            }
        }
    }

    return true;
}

// Comprueba si el índice de criatura idx ya figura dentro del equipo activo
bool ColeccionEnEquipo(const Coleccion *col, int idx)
{
    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        if (col->equipo[i] == idx)
        {
            return true;
        }
    }
    return false;
}

// Quita o agrega la criatura idx del equipo activo manteniendo al menos un miembro
bool ColeccionAlternarEquipo(Coleccion *col, int idx)
{
    if (idx < 0 || idx >= col->total)
    {
        return false;
    }

    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        if (col->equipo[i] == idx)
        {
            if (col->numEquipo <= 1)
            {
                return false;
            }
            col->equipo[i] = -1;
            col->numEquipo--;
            return true;
        }
    }

    if (col->numEquipo >= MAX_EQUIPO)
    {
        return false;
    }

    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        if (col->equipo[i] == -1)
        {
            col->equipo[i] = idx;
            col->numEquipo++;
            return true;
        }
    }

    return false;
}

// Restaura todos los puntos de salud de las criaturas almacenadas en col
void ColeccionCurarTodo(Coleccion *col)
{
    if (col == NULL)
    {
        return;
    }

    for (int i = 0; i < col->total; i++)
    {
        col->lista[i].hp = col->lista[i].hpMax;
    }
}

// Incrementa c->hp sin superar c->hpMax y devuelve true si se aplicó curación
bool CriaturaCurar(Criatura *c, int cantidad)
{
    if (c == NULL || cantidad <= 0 || c->hp >= c->hpMax)
    {
        return false;
    }

    c->hp += cantidad;
    if (c->hp > c->hpMax)
    {
        c->hp = c->hpMax;
    }
    return true;
}

// Calcula el daño de un ataque considerando ataque, defensa y una ligera variación aleatoria
int CalcularDanioCombate(const Criatura *atacante, const Criatura *defensor, Rng *rng)
{
    if (atacante == NULL || defensor == NULL)
    {
        return 1;
    }

    int base = atacante->ataque - (defensor->defensa / 2);
    if (base < 2)
    {
        base = 2;
    }

    int variacion = (rng != NULL) ? RngRango(rng, -1, 2) : 0;
    int danio = base + variacion;
    return (danio < 1) ? 1 : danio;
}

// Calcula la probabilidad acotada de éxito al lanzar un pergamino sobre salvaje
float ProbabilidadCaptura(const Criatura *salvaje, int pergaminos)
{
    if (salvaje == NULL || pergaminos <= 0)
    {
        return 0.0f;
    }

    float dif = ESPECIES[salvaje->especie].dificultadCaptura;
    float base = 0.85f - dif;
    if (base < 0.15f)
    {
        base = 0.15f;
    }
    if (base > 0.90f)
    {
        base = 0.90f;
    }
    return base;
}

// Evalúa la tirada aleatoria contra ProbabilidadCaptura y devuelve el resultado
bool IntentarCaptura(const Criatura *salvaje, int pergaminos, Rng *rng)
{
    float prob = ProbabilidadCaptura(salvaje, pergaminos);
    if (prob <= 0.0f)
    {
        return false;
    }
    return RngFloat(rng) < prob;
}

// Escribe la estructura ArchivoGuardado en disco usando cabecera y versión
bool GuardarPartida(const char *archivo, const ArchivoGuardado *datos)
{
    if (archivo == NULL || datos == NULL)
    {
        return false;
    }

    FILE *fp = fopen(archivo, "wb");
    if (fp == NULL)
    {
        return false;
    }

    ArchivoGuardado copia = *datos;
    copia.magia = SAVE_MAGIA;
    copia.version = SAVE_VERSION;

    size_t escritos = fwrite(&copia, sizeof(ArchivoGuardado), 1, fp);
    fclose(fp);
    return escritos == 1;
}

// Lee y valida un archivo binario de partida guardada en datos usando totalZonas como límite superior
bool CargarPartida(const char *archivo, ArchivoGuardado *datos, int totalZonas)
{
    if (archivo == NULL || datos == NULL || totalZonas <= 0)
    {
        return false;
    }

    FILE *fp = fopen(archivo, "rb");
    if (fp == NULL)
    {
        return false;
    }

    ArchivoGuardado lectura;
    size_t leidos = fread(&lectura, sizeof(ArchivoGuardado), 1, fp);
    fclose(fp);

    if (leidos != 1)
    {
        return false;
    }
    if (lectura.magia != SAVE_MAGIA || lectura.version != SAVE_VERSION)
    {
        return false;
    }
    if (lectura.zonaActual < 0 || lectura.zonaActual >= totalZonas)
    {
        return false;
    }
    if (lectura.coleccion.total < 0 || lectura.coleccion.total > MAX_COLECCION)
    {
        return false;
    }

    *datos = lectura;
    return true;
}