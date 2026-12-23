
#include "errores.h"
#include <stdio.h>
#include <stdlib.h>

// Los errores 1 y 2 son fatales (exit), el resto solo avisa
void funcionDeError(int codigoError, int linea, char *mensaje) {
    switch (codigoError) {
        case 1:
            printf("Error 1 (linea %d): Error al abrir el archivo. %s\n", linea, mensaje);
            exit(EXIT_FAILURE);
        case 2:
            printf("Error 2 (linea %d): Error de asignacion de memoria. %s\n", linea, mensaje);
            exit(EXIT_FAILURE);
        case 3:
            printf("Error 3 (linea %d): Se ha superado el tamano maximo del lexema. %s\n", linea, mensaje);
            break;
        case 5:
            printf("Error 5 (linea %d): Punteros fuera de los bloques. %s\n", linea, mensaje);
            break;
        case 6:
            printf("Error 6 (linea %d): Error en la construccion del lexema. %s\n", linea, mensaje);
            break;
        case 7:
            printf("Error 7 (linea %d): Error en la construccion del comentario. %s\n", linea, mensaje);
            break;
        default:
            printf("Error (linea %d): Código de error no reconocido\n", linea);
            break;
    }
}
