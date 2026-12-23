#include <stdio.h>
#include <stdlib.h>
#include "lexico.h"

// Realiza el analisis lexico y muestra los tokens reconocidos
void analisis_sintactico(){
    Token t;
    do{
        t = siguienteComponenteLexico(); // Solicita el siguiente token al analizador lexico
        printf("<%d , %s>\n", t.componente_lexico, t.lexema); // Imprime el token reconocido
        free(t.lexema); // Libera la memoria del lexema duplicado para evitar fugas
    } while(t.componente_lexico != EOF_TOKEN); // Continúa hasta que se alcance el token EOF
}