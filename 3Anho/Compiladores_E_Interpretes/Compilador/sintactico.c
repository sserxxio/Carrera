#include <stdio.h>
#include <stdlib.h>
#include "lexico.h"
#include "definiciones.h"
#include "sintactico.h"

void analizar(A_SINTACTICO* sintactico){

    simbolo_t* tokenActual = NULL;

    do{
        
        //Pedimos el siguiente token al lexico y lo imprimimos por pantalla
        tokenActual = siguienteToken(sintactico->lexico);
        if(tokenActual != NULL){
            printf("<%s, %d>\n", tokenActual->lexema,tokenActual->token);
            
            //Si es un token que no se guarda en la tabla de simbolos, se libera, ya que los de la tabla se liberan al final
            if(tokenActual->token == NUM || tokenActual->token == FLT || tokenActual->token == STR || tokenActual->token <= 299){
                free(tokenActual->lexema);
                free(tokenActual);
                tokenActual = NULL;
                continue;
            }

        }else{
            continue;
        }
    }while(tokenActual==NULL || tokenActual->token != TOK_EOF);

    free(tokenActual);
}

void liberarS(A_SINTACTICO* sintactico){

    liberarL(sintactico->lexico);
    free(sintactico);
}

A_SINTACTICO* inicializarS(char* archivo, hash_table_t* tabla){

    //Inicializamos los analizadores y comprobamos que se hayan inicializado bien
    A_SINTACTICO* sintactico = malloc(sizeof(A_SINTACTICO));
    if(sintactico == NULL) return NULL;
    
    sintactico->lexico = inicializarL(archivo, tabla);
    if(sintactico->lexico == NULL) return NULL;

    return sintactico;
}