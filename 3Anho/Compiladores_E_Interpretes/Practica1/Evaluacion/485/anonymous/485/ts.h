#ifndef TS_H
#define TS_H

#define TAM_HASH 128 // Tamaño de la tabla; potencia de 2 para distribucion uniforme

// Cada entrada ocupa un cubo de la tabla; las colisiones se encadenan en lista
typedef struct entradaTS {
    char *lexema;
    int token;
    struct entradaTS *siguiente; // Encadenamiento por colision
} entradaTS;

void inicializarTS(); // Carga las palabras reservadas del lenguaje en la tabla
int  buscarTS(char *lexema); // Devuelve el token asociado al lexema o -1 si no existe
int  insertarTS(char *lexema, int token); // Devuelve el token insertado
void liberarTS(); // Libera toda la memoria usada por la tabla
void imprimirTS(); // Imprime la tabla de símbolos

#endif