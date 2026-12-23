

#include "analizadorLexico.h"
#include "TS.h"
#include "analizadorSintactico.h"
#include "sistemaDeEntrada.h"
#include <stdio.h>

int main() {
    inicializarTS();
    printTS();

    inicializarSistemaDeEntrada("regression.d");
    inicializarAnalizadorLexico();

    comenzarAnalizadorSintactico();

    printTS();

    cerrarSistemaDeEntrada();
    liberarTS();
    liberarLexema();

    return 0;
}
