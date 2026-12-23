#include <stdio.h>
#include <stdlib.h>
#include "ts.h"
#include "lexico.h"
#include "funciones.h"
#include "parser.tab.h"

int yyparse(void);

int main(int argc, char **argv)
{
    //Inicializamos la tabla de simbolos y a flex
    hash_table_t *tabla = inicializarT();
    if (!tabla) { printf("Error inicializando tabla\n"); return 1; }

    A_LEXICO *lexico = inicializarL(NULL, tabla);
    if (!lexico) return 1;

    //Vemos si hay un argumento para el archivo
    if (argc > 1) {
        load(tabla, argv[1]);
    }

    printf("==== Interprete ====\n\nhelp() -> Ayuda\n");

    char buffer[1024];
    while (1) {
        printf("> ");
        fflush(stdout);
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        cargar_linea(buffer);
        yyparse();
    }

    liberarL(lexico);
    
    return 0;
}