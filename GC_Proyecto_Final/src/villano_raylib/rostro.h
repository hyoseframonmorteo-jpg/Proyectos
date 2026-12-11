#ifndef ROSTRO_H
#define ROSTRO_H

#include "raylib.h"
#include <stdbool.h>

void CargarVillanoRostro(const char *rutaPuntos);
void DescargarVillanoRostro(void);
void AlternarMallaVillano(void);
void ActualizarVillanoRostro(float dt, bool enCombateJefe, float fraccionHpDragon);
void EstablecerExpresionVillano(const char *nombre);
void RenderizarTexturaVillano(void);
Rectangle DibujarVillanoEnMapa(Rectangle rectNpc);
void DibujarVillanoEnCombate(int x, int y, int ancho, int alto);
const char *ObtenerExpresionVillanoActual(void);

#endif
