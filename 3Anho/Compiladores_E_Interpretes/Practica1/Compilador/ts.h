#ifndef TS_H
#define TS_H
#include "hash_table.h"

//Inicializa y devuelve la tabla de simbolos
hash_table_t* inicializarT();

//Devuelve el valor de la cadena en la tabla
//Si no existe una entrada, la crea
simbolo_t* consultar(hash_table_t* tabla, char* cadena);

//Libera la memoria
void liberarT(hash_table_t* tabla);

#endif