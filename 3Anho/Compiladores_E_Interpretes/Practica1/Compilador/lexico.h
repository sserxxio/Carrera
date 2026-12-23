#ifndef LEXICO_H
#define LEXICO_H
#include "hash_table.h"
#include "entrada.h"

typedef struct a_lexico
{
    hash_table_t* tabla;
    ENTRADA* entrada;
    short aFloat, aCom, aComM, aComA, aBin, aId, aSim, aTex, aInt, numCom, linea, numCaracteres;

} A_LEXICO;


//Inicializamos el analizador
A_LEXICO* inicializarL(char* archivo, hash_table_t* tabla);

//Obtenemos el siguiente token del archivo
simbolo_t* siguienteToken(A_LEXICO* analizador);

//Liberamos la memoria
void liberarL(A_LEXICO* analizador);

#endif