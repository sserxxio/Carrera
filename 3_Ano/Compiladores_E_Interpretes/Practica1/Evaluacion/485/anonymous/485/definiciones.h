#ifndef DEFINICIONES_H
#define DEFINICIONES_H

#include <stdio.h>

#define TAM_MAX_LEXEMA 1024

// Palabras reservadas
#define IMPORT  300
#define DOUBLE  301
#define INT     302
#define VOID    303
#define RETURN  304
#define WHILE   305
#define FOREACH 306
#define CAST    307

// Identificadores, literales y comentarios
#define ID     320
#define NUMERO 330
#define STRING 331

// Operadores compuestos presentes en el codigo fuente.
// Los operadores de un caracter usan directamente su valor ASCII.
#define MAS_IGUAL   350  // +=
#define IGUAL_IGUAL 351  // ==
#define MAS_MAS     352  // ++

// Fin de fichero
#define EOF_TOKEN 400

// Par (componente lexico, lexema) devuelto por el analizador
typedef struct {
    int componente_lexico;
    char *lexema;
} Token;

#endif