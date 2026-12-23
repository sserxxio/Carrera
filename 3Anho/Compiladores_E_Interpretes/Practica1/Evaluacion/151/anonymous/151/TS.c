#include "TS.h"
#include <stdio.h>
#include <stdlib.h>
#include "definiciones.h"
#include "hashmap.h"

// Palabras reservadas de D (regression.d)
Lexema iniciales[] = {
    {"import", IMPORT},
    {"double", DOUBLE},
    {"void", VOID},
    {"return", RETURN},
    {"while", WHILE},
    {"foreach", FOREACH},
    {"cast", CAST},
    {"int", INT},
};

TS tabla_simbolos;

// Crea el hashmap y mete las palabras reservadas
void inicializarTS() {
    tabla_simbolos.map = create_hashmap();
    int total = (sizeof(iniciales) / sizeof(iniciales[0]));
    for (int i = 0; i < total; i++) {
        insertarTS(iniciales[i].identificador, iniciales[i].lexema);
    }
}

// Devuelve el id asociado a la clave, o -1 si no existe
int buscarTS(char *clave) {
    int *valor = hashmap_get(tabla_simbolos.map, clave);
    if (valor != NULL) {
        return *valor;
    }
    return -1;
}

// Reserva memoria para el valor entero y lo inserta en el hashmap.
// La clave viene de memoria estatica (iniciales[]) o dinamica (recuperarLexema())
void insertarTS(int valor, char *clave) {
    int *val = malloc(sizeof(int));
    *val = valor;
    hashmap_put(tabla_simbolos.map, clave, val);
}

void printTS() {
    printf("\nContenido de la Tabla de Simbolos:\n");
    printf("-------------------------------\n");
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        HashNode *node = tabla_simbolos.map->buckets[i];
        while (node) {
            printf("Clave: %-15s | Valor: %-10d\n", node->key, *(int *)node->value);
            node = node->next;
        }
    }
    printf("-------------------------------\n");
}

void liberarTS() {
    free_hashmap(tabla_simbolos.map);
}
