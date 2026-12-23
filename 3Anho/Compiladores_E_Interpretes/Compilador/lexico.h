#ifndef LEXICO_H
#define LEXICO_H
#include <stdio.h>
#include "ts.h"
#include "hash_table.h"

typedef struct {
    hash_table_t *tabla;  
    FILE *archivo;
    int linea;
} A_LEXICO;

A_LEXICO  *inicializarL(char *archivo, hash_table_t *tabla);
simbolo_t *siguienteToken(A_LEXICO *analizador);
void       liberarL(A_LEXICO *analizador);

#endif
