#include <stdlib.h>
#include <string.h>
#include "ts.h"
#include "definiciones.h"

static entradaTS *tabla[TAM_HASH] = {NULL};

// Funcion hash djb2: distribuye bien cadenas cortas como identificadores
static unsigned int hash(char *lexema){
    unsigned int h = 5381;
    while(*lexema)
        h = h * 33 ^ (unsigned char)*lexema++;
    return h % TAM_HASH;
}

// Carga las palabras reservadas del lenguaje
void inicializarTS(){
    insertarTS("import",  IMPORT);
    insertarTS("double",  DOUBLE);
    insertarTS("int",     INT);
    insertarTS("void",    VOID);
    insertarTS("return",  RETURN);
    insertarTS("while",   WHILE);
    insertarTS("foreach", FOREACH);
    insertarTS("cast",    CAST);
}

// Busca un lexema en la tabla; devuelve su token o -1 si no existe
int buscarTS(char *lexema){
    unsigned int indice = hash(lexema); // Calcula el indice del cubo correspondiente al hash del lexema
    entradaTS *actual = tabla[indice]; // Obtiene la cabeza de la lista de colisiones de ese cubo
    // Recorre la lista de colisiones de ese cubo
    while(actual){
        if(strcmp(actual->lexema, lexema) == 0) // Si encuentra el lexema, devuelve su token
            return actual->token;
        actual = actual->siguiente;
    }
    return -1;
}

// Inserta un lexema en el cubo correspondiente a su hash
int insertarTS(char *lexema, int token){
    unsigned int indice = hash(lexema);
    entradaTS *nuevo = malloc(sizeof(entradaTS)); // Crea una nueva entrada para el lexema
    nuevo->lexema    = strdup(lexema); // Duplica el lexema para que la tabla tenga su propia copia
    nuevo->token     = token;
    // Inserta al frente de la lista de colisiones
    nuevo->siguiente = tabla[indice]; // El nuevo apunta a la antigua cabeza de la lista
    tabla[indice]    = nuevo;
    return token;
}

// Libera todas las entradas de todos los cubos
void liberarTS(){
    for(int i = 0; i < TAM_HASH; i++){ // Para cada cubo
        entradaTS *actual = tabla[i];
        while(actual){ // Recorre la lista de colisiones
            entradaTS *temp = actual;
            actual = actual->siguiente;
            free(temp->lexema); // Libera el lexema duplicado
            free(temp); // Libera la entrada
        }
        tabla[i] = NULL;
    }
}

// Imprime todas las entradas de la tabla agrupadas por cubo
void imprimirTS(){
    for(int i = 0; i < TAM_HASH; i++){ // Para cada cubo
        entradaTS *actual = tabla[i];
        while(actual){ // Recorre la lista de colisiones
            printf("Token: %d, Lexema: %s\n", actual->token, actual->lexema);
            actual = actual->siguiente;
        }
    }
}