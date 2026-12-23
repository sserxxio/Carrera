#include <stdio.h>
#include <stdlib.h>
#include "lexico.h"
#include "entrada.h"
#include "ts.h"
#include "errores.h"
#include "sintactico.h"

// Punto de entrada: simula al analizador sintáctico solicitando tokenshasta alcanzar EOF e imprimiendo cada par <token, lexema>.
int main(int argc, char *argv[]){
    if(argc != 2){
        printf("Uso: ./main fichero.d\n");
        return 1;
    }
    inicializarErrores();
    inicializarEntrada(argv[1]); // Abre el fichero fuente
    inicializarTS();             // Carga las palabras reservadas
    imprimirTS();              // Imprime la tabla de símbolos

    analisis_sintactico(); // Realiza el análisis sintáctico

    imprimirTS();     // Imprime la tabla de símbolos
    liberarTS();      // Libera la tabla de símbolos
    cerrarEntrada();  // Cierra el fichero
    return 0;
}