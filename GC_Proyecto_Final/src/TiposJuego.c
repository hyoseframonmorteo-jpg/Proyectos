#include "TiposJuego.h"
#include <stdio.h>
#include <string.h>

const EspecieInfo ESPECIES[TOTAL_ESPECIES] = {
    { "Slime",   0, 48, 12,  8, 10, false },
    { "Goblin",  0, 52, 15,  9, 14, false },
    { "Hada",    1, 50, 14, 10, 18, false },
    { "Golem",   2, 85, 18, 20,  6, false },
    { "Wyvern",  3, 72, 22, 14, 17, false },
    { "Grifo",   3, 76, 21, 15, 16, false },
    { "Yeti",    2, 90, 19, 18,  8, false },
    { "Sabueso", 2, 64, 20, 12, 19, false },
    { "Fenix",   4, 88, 26, 16, 21, false },
    { "Dragon",  5, 140, 32, 24, 20, true }
};

const char *NOMBRE_VARIANTE[4] = {
    "Normal",
    "Brillante",
    "Alfa",
    "Oscura"
};

const ItemTienda TIENDA_ITEMS[] = {
    { "Pergamino de Captura",  "Permite intentar capturar criaturas salvajes.", 20, 0, 1 },
    { "Pocion Basica",         "Restaura 20 HP a una criatura.",              15, 1, 1 },
    { "Pergamino de Defensa",  "Objeto de apoyo defensivo del gremio.",         25, 2, 1 },
    { "Fragmento de Mana",     "Energia arcana para fortalecer tu avance.",     30, 3, 1 },
    { "Entregar Drop",         "Vende un drop obtenido en combate por oro.",  25, 4, 1 }
};

const int NUM_TIENDA_ITEMS = sizeof(TIENDA_ITEMS) / sizeof(TIENDA_ITEMS[0]);

/* Crea una criatura con estadisticas base ajustadas por su variante. */
Criatura CrearCriatura(int especie, int variante)
{
    Criatura c = { 0 };
    if (especie < 0 || especie >= TOTAL_ESPECIES)
    {
        especie = ESPECIE_SLIME;
    }
    if (variante < 0 || variante > 3)
    {
        variante = 0;
    }

    const EspecieInfo *info = &ESPECIES[especie];
    float mult = (variante == 0) ? 1.0f : ((variante == 1) ? 1.15f : ((variante == 2) ? 1.25f : 1.35f));

    c.especie = especie;
    c.variante = variante;
    c.nivel = 1;
    c.hpMax = (int)(info->hpBase * mult);
    c.hp = c.hpMax;
    c.ataque = (int)(info->ataqueBase * mult);
    c.defensa = (int)(info->defensaBase * mult);
    c.velocidad = (int)(info->velocidadBase * mult);
    return c;
}

/* Cura a una criatura sin exceder su HP maximo; devuelve false si ya estaba llena. */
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

/* Convierte 4 fragmentos de mana pequenios en 1 fragmento grande. */
bool CombinarFragmentosMana(Inventario *inv)
{
    if (inv == NULL || inv->fragmentosMana < 4)
    {
        return false;
    }
    inv->fragmentosMana -= 4;
    inv->fragmentosManaGrandes++;
    return true;
}

/* Gasta 1 fragmento grande para subir nivel y una estadistica de la criatura. */
bool MejorarStatCriatura(Criatura *c, Inventario *inv, int stat)
{
    if (c == NULL || inv == NULL || inv->fragmentosManaGrandes <= 0)
    {
        return false;
    }

    if (stat == 0)
    {
        c->hpMax += 5;
        c->hp += 5;
    }
    else if (stat == 1)
    {
        c->ataque += 2;
    }
    else if (stat == 2)
    {
        c->defensa += 2;
    }
    else if (stat == 3)
    {
        c->velocidad += 2;
    }
    else
    {
        return false;
    }

    c->nivel++;
    inv->fragmentosManaGrandes--;
    return true;
}

/* Inicializa el inventario con sus recursos base. */
void InventarioIniciar(Inventario *inv, int monedas, int pergaminos, int pociones)
{
    if (inv == NULL)
    {
        return;
    }
    memset(inv, 0, sizeof(*inv));
    inv->monedas = monedas;
    inv->pergaminos = pergaminos;
    inv->pociones = pociones;
}

/* Vacia la coleccion y deja los slots del equipo activo sin asignar. */
void ColeccionIniciar(Coleccion *col)
{
    if (col == NULL)
    {
        return;
    }
    memset(col, 0, sizeof(*col));
    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        col->equipo[i] = -1;
    }
}

/* Coloca una criatura en el primer slot libre del equipo activo. */
bool ColeccionAsignarSlotLibre(Coleccion *col, int idx)
{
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

/* Agrega una criatura a la coleccion y la asigna al equipo si hay espacio. */
bool ColeccionAgregar(Coleccion *col, Criatura c)
{
    if (col == NULL || col->total >= MAX_COLECCION)
    {
        return false;
    }
    int idx = col->total;
    col->lista[idx] = c;
    col->total++;

    if (col->numEquipo < MAX_EQUIPO)
    {
        ColeccionAsignarSlotLibre(col, idx);
    }
    return true;
}

/* Indica si la criatura en idx forma parte del equipo activo. */
bool ColeccionEnEquipo(const Coleccion *col, int idx)
{
    if (col == NULL || idx < 0 || idx >= col->total)
    {
        return false;
    }
    for (int i = 0; i < MAX_EQUIPO; i++)
    {
        if (col->equipo[i] == idx)
        {
            return true;
        }
    }
    return false;
}

/* Mete o saca una criatura del equipo activo evitando dejarlo vacio. */
bool ColeccionAlternarEquipo(Coleccion *col, int idx)
{
    if (col == NULL || idx < 0 || idx >= col->total)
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

    return ColeccionAsignarSlotLibre(col, idx);
}

/* Intercambia el orden de dos slots del equipo activo. */
bool ColeccionIntercambiarEquipo(Coleccion *col, int slotA, int slotB)
{
    if (col == NULL || slotA < 0 || slotA >= MAX_EQUIPO || slotB < 0 || slotB >= MAX_EQUIPO)
    {
        return false;
    }
    if (slotA == slotB)
    {
        return false;
    }
    int tmp = col->equipo[slotA];
    col->equipo[slotA] = col->equipo[slotB];
    col->equipo[slotB] = tmp;
    return true;
}

/* Restaura al maximo el HP de todas las criaturas de la coleccion. */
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

/* Inicializa el estado del generador pseudoaleatorio xorshift32. */
void RngIniciar(Rng *rng, uint32_t semilla)
{
    if (rng == NULL)
    {
        return;
    }
    rng->estado = (semilla != 0u) ? semilla : 0x12345678u;
}

/* Genera el siguiente numero entero pseudoaleatorio de 32 bits. */
uint32_t RngSiguiente(Rng *rng)
{
    if (rng == NULL)
    {
        return 1u;
    }
    uint32_t x = rng->estado;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng->estado = x;
    return x;
}

/* Devuelve un flotante pseudoaleatorio en [0, 1). */
float RngFraccion(Rng *rng)
{
    return (float)(RngSiguiente(rng) % 1000u) / 1000.0f;
}

/* Elige una especie aleatoria segun los pesos de la tabla de la zona. */
int SortearEspecie(const TablaAparicion *tabla, Rng *rng)
{
    if (tabla == NULL || tabla->entradas == NULL || tabla->cantidad <= 0)
    {
        return ESPECIE_SLIME;
    }

    int totalPeso = 0;
    for (int i = 0; i < tabla->cantidad; i++)
    {
        if (tabla->entradas[i].peso > 0)
        {
            totalPeso += tabla->entradas[i].peso;
        }
    }
    if (totalPeso <= 0)
    {
        return tabla->entradas[0].especie;
    }

    int r = (int)(RngSiguiente(rng) % (uint32_t)totalPeso);
    int acumulado = 0;
    for (int i = 0; i < tabla->cantidad; i++)
    {
        if (tabla->entradas[i].peso > 0)
        {
            acumulado += tabla->entradas[i].peso;
            if (r < acumulado)
            {
                return tabla->entradas[i].especie;
            }
        }
    }
    return tabla->entradas[tabla->cantidad - 1].especie;
}

/* Sortea la variante de una criatura salvaje (Normal, Brillante, Alfa u Oscura). */
int SortearVariante(Rng *rng)
{
    uint32_t v = RngSiguiente(rng) % 100u;
    if (v < 65u) return 0;
    if (v < 85u) return 1;
    if (v < 95u) return 2;
    return 3;
}

/* Configura distancia de pasos, probabilidad y enfriamiento de encuentros. */
void EncuentrosIniciar(Encuentros *enc, float umbral, float prob, float cooldown)
{
    if (enc == NULL)
    {
        return;
    }
    enc->umbralDistancia = umbral;
    enc->probabilidad = prob;
    enc->acumulada = 0.0f;
    enc->cooldown = cooldown;
}

/* Acumula distancia recorrida y evalua si se dispara un encuentro salvaje. */
bool EncuentrosAvanzar(Encuentros *enc, float distancia, Rng *rng)
{
    if (enc == NULL || distancia <= 0.0f)
    {
        return false;
    }

    if (enc->cooldown > 0.0f)
    {
        enc->cooldown -= distancia;
        if (enc->cooldown < 0.0f)
        {
            enc->cooldown = 0.0f;
        }
        return false;
    }

    enc->acumulada += distancia;
    if (enc->acumulada >= enc->umbralDistancia)
    {
        enc->acumulada = 0.0f;
        if (RngFraccion(rng) < enc->probabilidad)
        {
            enc->cooldown = 180.0f;
            return true;
        }
    }
    return false;
}

/* Calcula la probabilidad de captura segun HP faltante y variante. */
float ProbabilidadCaptura(const Criatura *c, int pergaminos)
{
    if (c == NULL || pergaminos <= 0 || c->hpMax <= 0)
    {
        return 0.0f;
    }
    float faltante = 1.0f - ((float)c->hp / (float)c->hpMax);
    float prob = 0.35f + faltante * 0.50f - (float)c->variante * 0.06f;
    if (prob < 0.10f) prob = 0.10f;
    if (prob > 0.95f) prob = 0.95f;
    return prob;
}

/* Realiza el intento aleatorio de captura usando un pergamino. */
bool IntentarCaptura(const Criatura *c, int pergaminosUsados, Rng *rng)
{
    if (c == NULL || pergaminosUsados <= 0)
    {
        return false;
    }
    float prob = ProbabilidadCaptura(c, pergaminosUsados);
    return (RngFraccion(rng) < prob);
}

/* Calcula el danio de un ataque considerando defensa y variacion aleatoria. */
int CalcularDanioCombate(const Criatura *atacante, const Criatura *defensor, Rng *rng)
{
    if (atacante == NULL || defensor == NULL)
    {
        return 1;
    }
    int base = atacante->ataque - (defensor->defensa / 3);
    if (base < 5)
    {
        base = 5;
    }
    int variacion = (int)(RngSiguiente(rng) % 5u) - 2;
    int finalDmg = base + variacion;
    return (finalDmg < 1) ? 1 : finalDmg;
}

/* Guarda la estructura completa de progreso en un archivo binario. */
bool GuardarPartida(const char *ruta, const ArchivoGuardado *datos)
{
    if (ruta == NULL || datos == NULL)
    {
        return false;
    }
    FILE *fp = fopen(ruta, "wb");
    if (fp == NULL)
    {
        return false;
    }
    size_t escritos = fwrite(datos, sizeof(*datos), 1, fp);
    fclose(fp);
    return (escritos == 1);
}

/* Carga y valida la partida guardada desde el archivo binario. */
bool CargarPartida(const char *ruta, ArchivoGuardado *datos, int totalZonas)
{
    if (ruta == NULL || datos == NULL)
    {
        return false;
    }
    FILE *fp = fopen(ruta, "rb");
    if (fp == NULL)
    {
        return false;
    }
    size_t leidos = fread(datos, sizeof(*datos), 1, fp);
    fclose(fp);

    if (leidos != 1)
    {
        return false;
    }
    if (datos->zonaActual < 0 || datos->zonaActual >= totalZonas)
    {
        return false;
    }
    return true;
}