#ifndef INTRO_MENU_H
#define INTRO_MENU_H

#include "raylib.h"
#include "Sistemas.h"
#include <stdbool.h>

#define DURACION_INTRO_LOGO 4.8f
#define DURACION_INTRO_BATALLA 10.5f
#define DURACION_CINEMATICA_INICIO 12.5f
#define DURACION_CINEMATICA_FINAL 12.0f
#define NUM_OPCIONES_PRINCIPAL 3

void DibujarEmblemaScrollbit(int cx, int cy, int px, float alfa, float pulso);
void DibujarIntroLogo(const DatosIntro *intro, int screenWidth, int screenHeight);
void DibujarIntroBatalla(const DatosIntro *intro, int screenWidth, int screenHeight);
void DibujarCinematicaInicio(const EstadoJuego *j, int screenWidth, int screenHeight);
void DibujarCinematicaFinal(const EstadoJuego *j, int screenWidth, int screenHeight);
void DibujarMenuPrincipal(const EstadoJuego *j, int screenWidth, int screenHeight);
void DibujarEncuentroJuego(const EstadoJuego *j, int screenWidth, int screenHeight);
void DibujarCombateJuego(const EstadoJuego *j, int screenWidth, int screenHeight);
void DibujarTiendaJuego(const EstadoJuego *j, int screenWidth, int screenHeight);
void DibujarMenuJuego(const EstadoJuego *j, int screenWidth, int screenHeight);

#endif