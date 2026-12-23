#ifndef SINTACTICO_H
#define SINTACTICO_H
#include "lexico.h"

typedef struct a_sintactico
{
    A_LEXICO* lexico;

} A_SINTACTICO;

//Inicializamos el analizador sintactico, y desde ahi todos los demas
A_SINTACTICO* inicializarS(char* archivo, hash_table_t* tabla);

//Analizamos todo el archivo
void analizar(A_SINTACTICO* sintactico);

//Liberamos memoria
void liberarS(A_SINTACTICO* sintactico);

#endif