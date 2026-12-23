#include <stdio.h>
#include <stdlib.h>
#include "ts.h"
#include "hash_table.h"
#include "lexico.h"
#include "definiciones.h"
#include <ctype.h>
#include <string.h>

#define ROJO "\033[31m"
#define VERDE "\033[32m"
#define NEGRITA "\033[1m"
#define RESET "\033[0m"

void lanzarError(int linea){
    printf(NEGRITA ROJO "Linea %d: Error lexico, tamaño de lexema demasiado grande\n"RESET, linea);
}