#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "definiciones.h"
#include "analizadorLexico.h"
#include "sistemaDeEntrada.h"
#include "errores.h"
#include "TS.h"

Lexema *resultado;
int lineaActual = 1;

void inicializarAnalizadorLexico() {
    resultado = (Lexema *)malloc(sizeof(Lexema));
    resultado->lexema = NULL;
    resultado->identificador = -1;
}

void liberarLexema() {
    if (resultado->lexema != NULL) {
        free(resultado->lexema);
        resultado->lexema = NULL;
    }
    free(resultado);
}

// Recupera el lexema del sistema de entrada y construye el token.
// Si es identificador, comprueba en la TS si es keyword o si hay que insertarlo.
Lexema enviarLexema(int id) {
    char *lexemaStr = recuperarLexema();
    if (resultado->lexema != NULL) {
        free(resultado->lexema);
    }
    resultado->lexema = lexemaStr;

    if (id == IDENTIFICADOR) {
        int tsId = buscarTS(lexemaStr);
        if (tsId != -1) {
            resultado->identificador = tsId;
            //printf("enviarLexema: \"%s\" -> KEYWORD (id=%d)\n", lexemaStr, tsId);
        } else {
            insertarTS(IDENTIFICADOR, lexemaStr);
            resultado->identificador = IDENTIFICADOR;
            //printf("enviarLexema: \"%s\" -> IDENTIFICADOR (id=%d), insertado en TS\n", lexemaStr, IDENTIFICADOR);
        }
    } else {
        resultado->identificador = id;
        //printf("enviarLexema: \"%s\" -> TOKEN (id=%d)\n", lexemaStr, id);
    }

    return *resultado;
}

// Consume hasta \n o EOF. Retrocede el \n para que lo cuente el bucle principal.
void saltarComentarioLinea() {
    //printf("Saltando comentario de linea //\n");
    char c = siguienteCaracter();
    while (c != '\n' && c != EOF) {
        c = siguienteCaracter();
    }
    if (c == '\n') {
        retrocederCaracter();
    }
}

// Consume hasta encontrar */. Si el caracter despues de * no es /, lo retrocede
// para no perder \n ni otros * (ej: **/ tiene que funcionar)
void saltarComentarioBloque() {
    //printf("Saltando comentario de bloque /* */\n");
    char c;
    while (1) {
        c = siguienteCaracter();
        if (c == '\n') lineaActual++;
        if (c == EOF) {
            funcionDeError(ERROR_COMENTARIO, lineaActual, "Comentario de bloque sin cerrar");
            return;
        }
        if (c == '*') {
            c = siguienteCaracter();
            if (c == '/') {
                return;
            }
            retrocederCaracter();
        }
    }
}

// No es un automata.
// Soporta anidamiento: /+ dentro de /+ sube el nivel, +/ lo baja.
// Si el caracter despues de / o + no forma secuencia, se retrocede.
void saltarComentarioAnidado() {
    int nivel = 1;
    //printf("Saltando comentario anidado /+ +/ (nivel=%d)\n", nivel);
    char c;
    while (nivel > 0) {
        c = siguienteCaracter();
        if (c == '\n') lineaActual++;
        if (c == EOF) {
            funcionDeError(ERROR_COMENTARIO, lineaActual, "Comentario anidado /+ +/ sin cerrar");
            return;
        }
        if (c == '/') {
            c = siguienteCaracter();
            if (c == '+') {
                nivel++;
                //printf("/+ encontrado, nivel de anidamiento -> %d\n", nivel);
            } else {
                retrocederCaracter();
            }
        } else if (c == '+') {
            c = siguienteCaracter();
            if (c == '/') {
                nivel--;
                //printf("+/ encontrado, nivel de anidamiento -> %d\n", nivel);
            } else {
                retrocederCaracter();
            }
        }
    }
}


// Patron: [a-zA-Z_][a-zA-Z0-9_]*
// enviarLexema() se encarga de ver si es keyword o identificador nuevo
Lexema automataIdentificadores(char c) {
    //printf("automataIdentificadores: inicio con '%c'\n", c);
    while (isalnum(c) || c == '_') {
        c = siguienteCaracter();
    }
    retrocederCaracter();
    return enviarLexema(IDENTIFICADOR);
}

// Reconoce binarios (0b), decimales (con _), flotantes y notacion cientifica
Lexema automataNumeros(char c) {
    int esFloat = 0;
    //printf("automataNumeros: inicio con '%c'\n", c);

    // Prefijo binario 0b/0B
    if (c == '0') {
        char siguiente = siguienteCaracter();

        if (siguiente == 'b' || siguiente == 'B') {
            siguiente = siguienteCaracter();
            if (siguiente != '0' && siguiente != '1') {
                funcionDeError(ERROR_CONSTRUCCION_LEXEMA, lineaActual, "Numero binario invalido: se esperaba 0 o 1 despues de 0b");
            }
            while (siguiente == '0' || siguiente == '1') {
                siguiente = siguienteCaracter();
            }
            retrocederCaracter();
            return enviarLexema(ENTERO);
        }

        // No es prefijo especial, tratar como decimal
        retrocederCaracter();
    }

    // Parte entera: digitos y underscores
    while (isdigit(c) || c == '_') {
        c = siguienteCaracter();
    }

    // Parte decimal: punto seguido de digito
    if (c == '.') {
        char despuesPunto = siguienteCaracter();
        if (isdigit(despuesPunto)) {
            esFloat = 1;
            c = despuesPunto;
            while (isdigit(c)) {
                c = siguienteCaracter();
            }
        } else { // Si no hay un digito despues del punto estamos ante otro lexema distinto
            retrocederCaracter(); // lo que hay despues del punto
            retrocederCaracter(); // el punto
            return enviarLexema(ENTERO);
        }
    }

    // Exponente: e/E con signo opcional y digitos
    if (c == 'e' || c == 'E') {
        char despuesE = siguienteCaracter();
        if (despuesE == '+' || despuesE == '-') {
            char despuesSigno = siguienteCaracter();
            if (isdigit(despuesSigno)) {
                esFloat = 1; //Auqnue no sea decimal si tiene exponente es float
                c = despuesSigno;
                while (isdigit(c)) {
                    c = siguienteCaracter();
                }
            } else { //E+x
                retrocederCaracter(); // despuesSigno
                retrocederCaracter(); // signo
                retrocederCaracter(); // e/E
                return enviarLexema(esFloat ? FLOTANTE : ENTERO);
            }
        } else if (isdigit(despuesE)) {
            esFloat = 1;
            c = despuesE;
            while (isdigit(c)) {
                c = siguienteCaracter();
            }
        } else {
            retrocederCaracter(); // despuesE
            retrocederCaracter(); // e/E
            return enviarLexema(esFloat ? FLOTANTE : ENTERO);
        }
    }

    retrocederCaracter();
    return enviarLexema(esFloat ? FLOTANTE : ENTERO);
}

// Lee hasta la comilla de cierre, soportando escapes con '\'
Lexema automataStrings(char c) {
    //printf("automataStrings: inicio (comilla de apertura)\n");
    while (1) {
        c = siguienteCaracter();
        if (c == '\n') lineaActual++;
        if (c == '"') {
            break;
        }
        if (c == '\\') {
            char escapado = siguienteCaracter();
            if (escapado == '\n') lineaActual++;
        } else if (c == EOF) {
            funcionDeError(ERROR_CONSTRUCCION_LEXEMA, lineaActual, "Cadena de caracteres sin cerrar");
            break;
        }
    }
    return enviarLexema(CADENA);
}

// Devuelve el siguiente token. Primero salta espacios y comentarios,
// luego delega al automata que corresponda segun el primer caracter.
// Devuelve identificador -1 al llegar a EOF.
Lexema siguienteComponenteLexico() {
    char c;

    // FASE 1: saltar espacios y comentarios
    while (1) {
        ignorarCaracteres();
        c = siguienteCaracter();

        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            if (c == '\n') lineaActual++;
            continue;
        }

        if (c == EOF) {
            //printf("EOF alcanzado\n");
            resultado->identificador = -1;
            return *resultado;
        }

        // Posible comentario: //, /*, /+
        if (c == '/') {
            char siguiente = siguienteCaracter();
            if (siguiente == '/') {
                saltarComentarioLinea();
                continue;
            }
            if (siguiente == '*') {
                saltarComentarioBloque();
                continue;
            }
            if (siguiente == '+') {
                saltarComentarioAnidado();
                continue;
            }
            retrocederCaracter(); // no es comentario, es operador /
        }

        break;
    }

    // FASE 2: reconocer token
    retrocederCaracter();
    avanzarInicio();
    c = siguienteCaracter();

    if (isalpha(c) || c == '_') {
        return automataIdentificadores(c);
    }

    if (isdigit(c)) {
        return automataNumeros(c);
    }

    if (c == '"') {
        return automataStrings(c);
    }

    // Operadores multi-caracter: ++, +=
    if (c == '+') {
        char siguiente = siguienteCaracter();
        if (siguiente == '+') return enviarLexema(OP_INCREMENTO);
        if (siguiente == '=') return enviarLexema(OP_SUMA_IGUAL);
        retrocederCaracter();
        return enviarLexema(c);
    }

    // Operador ==
    if (c == '=') {
        char siguiente = siguienteCaracter();
        if (siguiente == '=') return enviarLexema(OP_IGUAL);
        retrocederCaracter();
        return enviarLexema(c);
    }

    // Cualquier otro caracter: devolver su valor ASCII
    return enviarLexema(c);
}
