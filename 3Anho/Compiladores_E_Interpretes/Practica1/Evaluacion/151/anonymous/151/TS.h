
#ifndef TS_H
#define TS_H

#include "hashmap.h"

typedef struct {
    HashMap* map;
} TS;

int buscarTS(char* clave);
void insertarTS(int valor, char* clave);
void inicializarTS();
void printTS();
void liberarTS();

#endif // TS_H
