#ifndef TS_H
#define TS_H
#include "hash_table.h"

//Inicializa y devuelve la tabla de simbolos
hash_table_t* inicializarT();

//Actualiza o añade una entrada a la tabla de simbolos
simbolo_t* actualizar(hash_table_t* tabla, char* cadena, double valor);

//Obtiene el valor de una entrada de la tabal de simbolos
simbolo_t* obtener(hash_table_t* tabla, char* cadena);

//Libera la memoria
void liberarT(hash_table_t* tabla);

#endif