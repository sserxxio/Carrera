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

typedef struct {
    char *linea;
    int pos;
    int len;
} CONTEXTO_ENTRADA;

//Inicializamos la tabla
A_LEXICO  *inicializarL(char *archivo, hash_table_t *tabla);

//Le pedimos el siguiente token
simbolo_t *siguienteToken(A_LEXICO *analizador);

//Liberamos la memoria
void liberarL(A_LEXICO *analizador);

//Cargarmos una linea en el analizador
void cargar_linea(char *linea);

//Devolvemos la tabla para otras funciones
hash_table_t *obtener_tabla_lexico(void);

//Funciones para la apertura de archivos
void guardar_contexto_entrada(CONTEXTO_ENTRADA *ctx);
void restaurar_contexto_entrada(const CONTEXTO_ENTRADA *ctx);

//Cerramos el programa y liberamos la memoria
void finalizar_programa(void);

#endif
