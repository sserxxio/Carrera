#include <stdio.h>
#include <stdlib.h>
#include "ts.h"
#include "sintactico.h"

int main(int argc, char **argv){

    hash_table_t* tabla = inicializarT();
    if(tabla == NULL){
        printf("La tabla de simbolos no se pudo inicializar\n");
        return 1;
    }

    A_SINTACTICO* sintactico = inicializarS("regression.d", tabla);
    if(sintactico == NULL){
        return 1;
    }

    printf("\n\n===== Tabla de simbolos antes =====\n\n");
    imprimirTabla(tabla);
    printf("\n==========\n");

    //Comenzamos a analizar
    analizar(sintactico);

    printf("\n\n===== Tabla de simbolos despues =====\n\n");
    imprimirTabla(tabla);
    printf("\n==========\n");

    liberarS(sintactico);

    return 0;
}