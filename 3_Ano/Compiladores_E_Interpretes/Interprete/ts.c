#include <stdio.h>
#include <stdlib.h>
#include "hash_table.h"
#include "parser.tab.h"
#include <math.h>
#include "funciones.h"

void insertar_reservadas(hash_table_t* tabla){

    insertar_reservada_funcion(tabla, "sin", SIN, sin);
    insertar_reservada_funcion(tabla, "cos", COS, cos);
    insertar_reservada_funcion(tabla, "tan", TAN, tan);
    insertar_reservada_funcion(tabla, "asin", ASIN, asin);
    insertar_reservada_funcion(tabla, "acos", ACOS, acos);
    insertar_reservada_funcion(tabla, "atan", ATAN, atan);
    insertar_reservada_funcion(tabla, "log", LOG, log);
    insertar_reservada_funcion(tabla, "exp", EXP, exp);
    insertar_reservada_var(tabla, "e", E, 2.71828);
    insertar_reservada_var(tabla, "E", E, 2.71828);
    insertar_reservada_var(tabla, "pi", PI, 3.1416);
    insertar_reservada_var(tabla, "PI", PI, 3.1416);
    insertar_reservada_funcion(tabla, "load", LOAD, load);
    insertar_reservada_funcion(tabla, "LOAD", LOAD, load);
    insertar_reservada_funcion(tabla, "workplace", WORKPLACE, workplace);
    insertar_reservada_funcion(tabla, "WORKPLACE", WORKPLACE, workplace);
    insertar_reservada_funcion(tabla, "clean", CLEAN, clean);
    insertar_reservada_funcion(tabla, "CLEAN", CLEAN, clean);
    insertar_reservada_funcion(tabla, "clear", CLEAR, clear);
    insertar_reservada_funcion(tabla, "CLEAR", CLEAR, clear);
    insertar_reservada_funcion(tabla, "help", HELP, help);
    insertar_reservada_funcion(tabla, "HELP", HELP, help);
    insertar_reservada_funcion(tabla, "quit", QUIT, quit);
    insertar_reservada_funcion(tabla, "QUIT", QUIT, quit);
}

hash_table_t* inicializarT(){
    
    //Inicia la tabla e inserta las palabras reservadas
    hash_table_t* tabla = init_table();
    insertar_reservadas(tabla);

    return tabla;
}

simbolo_t* actualizar(hash_table_t* tabla, char* cadena, double valor){

    //Pedimos el token a la tabla, si no esta, introducimos el valor y obtenemos el token
    simbolo_t* token = get(tabla, cadena);

    if(token == NULL){
        token = put(tabla,cadena, valor);
    }else{
        token = update(tabla, cadena, valor);
    }
    return token;
}

simbolo_t* obtener(hash_table_t* tabla, char* cadena){

    //Pedimos el token a la tabla, si no esta, devolvemos NULL
    simbolo_t* token = get(tabla, cadena);
    return token;
}

void liberarT(hash_table_t* tabla){
    liberarTabla(tabla);
}
