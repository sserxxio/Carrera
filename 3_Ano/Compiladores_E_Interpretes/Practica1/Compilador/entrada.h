#ifndef ENTRADA_H
#define ENTRADA_H
#include <stdio.h>
#include <stdlib.h>
#include "ts.h"

#define MAX 100

typedef struct
{
    char buffer[MAX];
    int inicio;
    int delante;
    FILE* archivo;
} ENTRADA;

//Inicializa y devuelve el sistema de entrada
ENTRADA* inicializarE(char* archivo);

//Devuelve el siguiente caracter del archivo
char siguienteCaracter(ENTRADA* entrada);

//Al aceptar un lexema, se mueve el puntero de inicio y se recoloca el de delante
void aceptarLexema(ENTRADA* entrada);

//Devuelve una cadena entera de inicio a delante
char* getCadena(ENTRADA* entrada);

//Libera la memoria
void liberarE(ENTRADA* entrada);

#endif