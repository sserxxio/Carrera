
#include "analizadorSintactico.h"
#include <stdio.h>
#include "analizadorLexico.h"

// Pide tokens al lexico en bucle hasta EOF (identificador -1)
void comenzarAnalizadorSintactico() {
    while (1) {
        Lexema lexema = siguienteComponenteLexico();
        if (lexema.identificador == -1) {
            break;
        }
        printf("\n\t<Lexema: %s\tIdentificador: %d>", lexema.lexema, lexema.identificador);
    }
}
