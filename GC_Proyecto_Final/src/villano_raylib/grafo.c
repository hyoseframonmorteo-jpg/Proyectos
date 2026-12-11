#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

/*
    Borra el salto de línea que queda al final de un texto leído del archivo,
    reemplazándolo por el fin de cadena.
*/
void quitar_salto_linea(char *cadena) {
    int i = 0;
    while (cadena[i] != '\0') {
        if (cadena[i] == '\n' || cadena[i] == '\r') { cadena[i] = '\0'; break; }
        i++;
    }
}

/*
    Copia un texto en otro sin pasarse del tamaño máximo
    y siempre lo deja bien terminado.
*/
void copiar_string(char *destino, char *origen, int max_len) {
    int i = 0;
    while (origen[i] != '\0' && i < max_len - 1) { destino[i] = origen[i]; i++; }
    destino[i] = '\0';
}

/*
    Decide la profundidad (Z) de un punto según la zona de la cara:
    la nariz es la que más sale, la boca sale un poco, los ojos casi nada
    y el contorno se queda en 0.
*/
double calcular_z_por_defecto(int id, const char *categoria) {
    // Nariz: es lo que más sobresale
    if (strstr(categoria, "Nariz") != NULL) {
        if (id == 34) return 0.35;   // Centro de la nariz (puente alto)
        if (id == 37) return 0.30;   // Punta superior
        if (id == 38) return 0.25;   // Medio
        if (id == 36) return 0.22;   // Base
        return 0.20;
    }
    // Boca: ligeramente salida
    if (strstr(categoria, "Boca") != NULL) {
        if (id == 32 || id == 26 || id == 30) return 0.15; // Centro labios
        return 0.10;
    }
    // Ojos: hundidos en el cráneo
    if (strstr(categoria, "Ojo") != NULL) return 0.04;
    // Contorno: plano de fondo
    if (strstr(categoria, "Contorno") != NULL) return 0.00;
    return 0.00;
}

/*
    Crea un punto nuevo con sus datos (ID, X, Y, Z, categoría) y lo agrega
    al final de la lista. Devuelve TRUE si pudo reservar la memoria.
*/
int agregar_punto(NodoPunto **head, int id, double x, double y, double z, char *categoria) {
    NodoPunto *nuevo = (NodoPunto *)malloc(sizeof(NodoPunto));
    if (nuevo == NULL) return FALSE;
    nuevo->id_punto = id;
    nuevo->x = x;
    nuevo->y = y;
    nuevo->z = z;
    copiar_string(nuevo->categoria, categoria, MAX_CATEGORIA);
    nuevo->lista_arcos = NULL;
    nuevo->sig = NULL;

    if (*head == NULL) { *head = nuevo; return TRUE; }
    NodoPunto *actual = *head;
    while (actual->sig != NULL) actual = actual->sig;
    actual->sig = nuevo;
    return TRUE;
}

/*
    Recorre la lista buscando el punto con ese ID.
    Devuelve el punto, o NULL si no lo encuentra.
*/
NodoPunto *buscar_punto_por_id(NodoPunto *head, int id) {
    NodoPunto *actual = head;
    while (actual != NULL) {
        if (actual->id_punto == id) return actual;
        actual = actual->sig;
    }
    return NULL;
}

/*
    Conecta dos puntos (de origen a destino). Primero revisa que la conexión
    no exista ya y, si no existe, la agrega.
*/
int agregar_adyacencia(NodoPunto *origen, NodoPunto *destino) {
    if (origen == NULL || destino == NULL) return FALSE;
    NodoArco *actual = origen->lista_arcos;
    while (actual != NULL) {
        if (actual->nodo_destino == destino) return TRUE;
        actual = actual->sig;
    }
    NodoArco *nuevo_arco = (NodoArco *)malloc(sizeof(NodoArco));
    if (nuevo_arco == NULL) return FALSE;
    nuevo_arco->nodo_destino = destino;
    nuevo_arco->sig = origen->lista_arcos;
    origen->lista_arcos = nuevo_arco;
    return TRUE;
}

/*
    Crea una expresión nueva (Seria, Triste...) con su lista de puntos vacía
    y la agrega al final de la lista de expresiones.
*/
int agregar_expresion(Expresion **head, char *nombre, Expresion **nueva_expresion_out) {
    Expresion *nueva = (Expresion *)malloc(sizeof(Expresion));
    if (nueva == NULL) return FALSE;
    copiar_string(nueva->nombre, nombre, MAX_NOMBRE_EXPRESION);
    nueva->lista_puntos = NULL;
    nueva->total_puntos = 0;
    nueva->sig = NULL;

    if (*head == NULL) { *head = nueva; }
    else {
        Expresion *actual = *head;
        while (actual->sig != NULL) actual = actual->sig;
        actual->sig = nueva;
    }
    *nueva_expresion_out = nueva;
    return TRUE;
}

/*
    Busca una expresión por su nombre.
    Devuelve la expresión, o NULL si no existe.
*/
Expresion *buscar_expresion_por_nombre(Expresion *head, char *nombre) {
    Expresion *actual = head;
    while (actual != NULL) {
        if (strcmp(actual->nombre, nombre) == 0) return actual;
        actual = actual->sig;
    }
    return NULL;
}

/*
    Lee los puntos de puntos.txt. Detecta cada "Expresion:" y la categoría
    (Boca, Nariz, Ojo...) y guarda cada punto con su Z. Los puntos del contorno
    se leen una sola vez y al final se copian a todas las expresiones.
*/
int leer_expresiones(char *nombre_archivo, NodoPunto **lista_contorno, Expresion **head_expresiones) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) return FALSE;

    char linea[MAX_LINEA];
    char categoria_actual[MAX_CATEGORIA] = "General";
    Expresion *expresion_actual = NULL;

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        quitar_salto_linea(linea);
        if (linea[0] == '\0' || strstr(linea, " - ") != NULL) continue;

        if (strncmp(linea, "Expresion:", 10) == 0) {
            char nombre[MAX_NOMBRE_EXPRESION];
            char *inicio_nombre = linea + 10;
            while (*inicio_nombre == ' ') inicio_nombre++;
            copiar_string(nombre, inicio_nombre, MAX_NOMBRE_EXPRESION);
            agregar_expresion(head_expresiones, nombre, &expresion_actual);
            copiar_string(categoria_actual, "General", MAX_CATEGORIA);
            continue;
        }

        int id;
        double x, y;
        if (sscanf(linea, "Punto %d (%lf, %lf)", &id, &x, &y) == 3) {
            double z = calcular_z_por_defecto(id, categoria_actual);
            if (strcmp(categoria_actual, "Contorno de la Cara") == 0) {
                agregar_punto(lista_contorno, id, x, y, z, categoria_actual);
            } else if (expresion_actual != NULL) {
                if (agregar_punto(&(expresion_actual->lista_puntos), id, x, y, z, categoria_actual) == TRUE) {
                    expresion_actual->total_puntos++;
                }
            }
        } else if (strstr(linea, "Puntos de Graficaci") == NULL && strcmp(linea, "Adyacencias") != 0) {
            copiar_string(categoria_actual, linea, MAX_CATEGORIA);
        }
    }
    fclose(archivo);

    // Copiar contorno a cada expresión
    Expresion *exp_actual = *head_expresiones;
    while (exp_actual != NULL) {
        NodoPunto *punto_contorno = *lista_contorno;
        while (punto_contorno != NULL) {
            agregar_punto(&(exp_actual->lista_puntos), punto_contorno->id_punto,
                          punto_contorno->x, punto_contorno->y, punto_contorno->z,
                          punto_contorno->categoria);
            punto_contorno = punto_contorno->sig;
        }
        exp_actual = exp_actual->sig;
    }
    return TRUE;
}

/*
    Lee del archivo las líneas "Punto A - Punto B" y conecta esos dos puntos
    en cada una de las expresiones.
*/
int leer_adyacencias_multiexpresion(char *nombre_archivo, Expresion *head_expresiones) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) return FALSE;
    char linea[MAX_LINEA];

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        quitar_salto_linea(linea);
        char *separador = strstr(linea, " - ");
        if (separador == NULL) continue;

        int id1, id2;
        if (sscanf(linea, "Punto %d", &id1) == 1 && sscanf(separador + 3, "Punto %d", &id2) == 1) {
            Expresion *exp_actual = head_expresiones;
            while (exp_actual != NULL) {
                NodoPunto *p1 = buscar_punto_por_id(exp_actual->lista_puntos, id1);
                NodoPunto *p2 = buscar_punto_por_id(exp_actual->lista_puntos, id2);
                agregar_adyacencia(p1, p2);
                agregar_adyacencia(p2, p1);
                exp_actual = exp_actual->sig;
            }
        }
    }
    fclose(archivo);
    return TRUE;
}

/* Libera la memoria de una lista de puntos junto con sus conexiones. */
int liberar_memoria(NodoPunto *head) {
    NodoPunto *ap = head;
    while (ap != NULL) {
        NodoArco *aa = ap->lista_arcos;
        while (aa != NULL) { NodoArco *t = aa; aa = aa->sig; free(t); }
        NodoPunto *aux = ap; ap = ap->sig; free(aux);
    }
    return TRUE;
}

/*
    Libera todas las expresiones y la lista de puntos de cada una.
*/
int liberar_memoria_expresiones(Expresion *head) {
    Expresion *a = head;
    while (a != NULL) {
        liberar_memoria(a->lista_puntos);
        Expresion *aux = a; a = a->sig; free(aux);
    }
    return TRUE;
}