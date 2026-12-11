#ifndef GRAFO_H
#define GRAFO_H

#define TRUE 1
#define FALSE 0
#define MAX_CATEGORIA 50
#define MAX_NOMBRE_EXPRESION 30
#define MAX_LINEA 200

typedef struct NodoArco {
    struct NodoPunto *nodo_destino;
    struct NodoArco *sig;
} NodoArco;

typedef struct NodoPunto {
    int id_punto;
    double x;
    double y;
    double z;
    char categoria[MAX_CATEGORIA];
    NodoArco *lista_arcos;
    struct NodoPunto *sig;
} NodoPunto;

typedef struct Expresion {
    char nombre[MAX_NOMBRE_EXPRESION];
    NodoPunto *lista_puntos;
    int total_puntos;
    struct Expresion *sig;
} Expresion;

void quitar_salto_linea(char *cadena);
void copiar_string(char *destino, char *origen, int max_len);
int agregar_punto(NodoPunto **head, int id, double x, double y, double z, char *categoria);
NodoPunto *buscar_punto_por_id(NodoPunto *head, int id);
int agregar_adyacencia(NodoPunto *origen, NodoPunto *destino);
int agregar_expresion(Expresion **head, char *nombre, Expresion **nueva_expresion_out);
Expresion *buscar_expresion_por_nombre(Expresion *head, char *nombre);
int leer_expresiones(char *nombre_archivo, NodoPunto **lista_contorno, Expresion **head_expresiones);
int leer_adyacencias_multiexpresion(char *nombre_archivo, Expresion *head_expresiones);
int liberar_memoria(NodoPunto *head);
int liberar_memoria_expresiones(Expresion *head);

#endif