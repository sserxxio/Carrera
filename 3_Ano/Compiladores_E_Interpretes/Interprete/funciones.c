#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hash_table.h"
#include "parser.tab.h"
#include "funciones.h"
#include "lexico.h"

static int profundidad_load = 0;
static const int MAX_LOAD_ANIDADO = 64; //No dejamos entrar en un bucle

int yyparse(void);

//Muestra todas las variables por pantalla
double workplace(hash_table_t* tabla){
    imprimirTabla(tabla);
    return 0;
}

//Borra todas las variables
double clear(hash_table_t* tabla){
    limpiarTabla(tabla);
    return 0;
}

//Limpia la consola
double clean(hash_table_t* tabla){
    system("clear");
    return 0;
}

//Sale del programa con la memoria liberada
double quit(hash_table_t* tabla){
    (void)tabla;
    finalizar_programa();
    return 0;
}

//Muestra todos los comandos
double help(hash_table_t* tabla){
    printf("\n\t== Ayuda ==\n");
    printf("help() -> Muestra todos los comandos\n");
    printf("workplace() -> Muestra todas las variables actuales\n");
    printf("clear() -> Elimina todas las variables actuales\n");
    printf("clean() -> Limpia la consola\n");
    printf("load(\"ruta\") -> Carga un archivo\n");
    printf("quit() -> Cierra el programa y libera la memoria\n\n");

    printf("\n\t== Funciones matematicas ==\n");
    printf("sin(num)\n");
    printf("cos(num)\n");
    printf("tan(num)\n");
    printf("asin(num)\n");
    printf("acos(num)\n");
    printf("atan(num)\n");
    printf("log(num)\n");
    printf("exp(num)\n\n");

    return 0;
}

//Carga un archivo
double load(hash_table_t* tabla, const char *ruta){
    (void)tabla;

    if (!ruta || ruta[0] == '\0') {
        fprintf(stderr, "Error: load requiere una ruta valida\n");
        return 0;
    }

    if (profundidad_load >= MAX_LOAD_ANIDADO) {
        fprintf(stderr, "Error: profundidad maxima de LOAD alcanzada (%d)\n", MAX_LOAD_ANIDADO);
        return 0;
    }

    FILE *f = fopen(ruta, "r");
    if (!f) {
        fprintf(stderr, "Error: no se pudo abrir el archivo '%s'\n", ruta);
        return 0;
    }

    //Guardamos el archivo previo si se entra desde uno
    CONTEXTO_ENTRADA contexto_previo;
    char linea[2048];

    guardar_contexto_entrada(&contexto_previo);
    profundidad_load++;

    //Lee el archivo y va cargando las lineas
    while (fgets(linea, sizeof(linea), f)) {
        cargar_linea(linea);
        yyparse();
    }

    //Cierra el archivo cuando acaba
    profundidad_load--;
    fclose(f);
    restaurar_contexto_entrada(&contexto_previo);

    return 0;
}