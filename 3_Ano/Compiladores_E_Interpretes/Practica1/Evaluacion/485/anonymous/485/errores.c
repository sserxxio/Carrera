#include <stdio.h>
#include <stdlib.h>
#include "errores.h"

// Sistema centralizado de errores; evita printf dispersos por el codigo

// Reservado para inicializacion futura del subsistema de errores
void inicializarErrores(){
}

// Error al abrir el fichero fuente
void errorFichero(){
    fprintf(stderr, "Error: no se pudo abrir el fichero fuente\n");
    exit(EXIT_FAILURE);
}

// Error cuando el lexema supera TAM_MAX_LEXEMA
void errorLexemaLargo(){
    fprintf(stderr, "Error: lexema supera tamaño maximo permitido\n");
    exit(EXIT_FAILURE);
}

// Error lexico: caracter inesperado en la linea indicada
void errorLexico(int linea, char c){
    fprintf(stderr, "Error lexico en linea %d con caracter '%c'\n", linea, c);
    exit(EXIT_FAILURE);
}

// Error recuperable: el lexema desborda el bloque del buffer
// Muestra el fragmento acumulado y continua la compilacion
void errorDesbordamiento(int linea, char *parcial){
    fprintf(stderr, "Error en linea %d: lexema desborda buffer, fragmento reconocido: \"%s\"\n",
            linea, parcial);
}