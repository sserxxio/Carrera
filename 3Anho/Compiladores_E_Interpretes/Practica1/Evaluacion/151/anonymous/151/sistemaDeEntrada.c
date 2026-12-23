
#include <stdio.h>
#include <stdlib.h>
#include "sistemaDeEntrada.h"
#include <string.h>
#include "errores.h"

#define TAMANO_BLOQUE 64
FILE *fichero;
char bloque1[TAMANO_BLOQUE];
char bloque2[TAMANO_BLOQUE];
int buscandoComienzo = 1; // 1 = no hay lexema activo, 0 = hay lexema en construccion
char *inicio = NULL;
char *delantero;
int bloqueCargado = 0; // para no recargar de disco tras retroceder entre bloques

// Coloca inicio donde está delantero. Si cae justo en el centinela, salta al otro bloque.
void avanzarInicio() {
    inicio = delantero;
    buscandoComienzo = 0;

    if (inicio == bloque1 + TAMANO_BLOQUE - 1) {
        inicio = bloque2;
    } else if (inicio == bloque2 + TAMANO_BLOQUE - 1) {
        inicio = bloque1;
    }
}

// Lee TAMANO_BLOQUE-1 chars del fichero y pone EOF como centinela al final.
// Comprueba antes que no vayamos a sobreescribir el bloque donde empieza el lexema.
void cargarBloque(int bloque) {
    size_t leidos;

    if (bloque == 1) {
        if (inicio != NULL && inicio >= bloque1 && inicio < bloque1 + TAMANO_BLOQUE && buscandoComienzo == 0) {
            funcionDeError(
                ERROR_LEXEMA_DEMASIADO_GRANDE, lineaActual, "Se quiere sobreescribir el bloque 1, donde empieza el lexema");
        }
        leidos = fread(bloque1, sizeof(char), TAMANO_BLOQUE - 1, fichero);
        bloque1[leidos] = EOF;
        delantero = bloque1;
    } else {
        if (inicio != NULL && inicio >= bloque2 && inicio < bloque2 + TAMANO_BLOQUE && buscandoComienzo == 0) {
            funcionDeError(ERROR_LEXEMA_DEMASIADO_GRANDE, lineaActual, "Se quiere sobreescribir el bloque 2, donde empieza el lexema");
        }
        leidos = fread(bloque2, sizeof(char), TAMANO_BLOQUE - 1, fichero);
        bloque2[leidos] = EOF;
        delantero = bloque2;
    }
}

void inicializarSistemaDeEntrada(const char *nombreFichero) {
    fichero = fopen(nombreFichero, "r");
    if (!fichero) {
        funcionDeError(ERROR_ABRIR_ARCHIVO, 0, "No se pudo abrir el archivo");
    }
    cargarBloque(1);
    inicio = delantero;
}

// Copia lo que hay entre inicio y delantero en un string nuevo.
// Según donde caigan los punteros hay que copiar de un bloque o de dos.
char *recuperarLexema() {
    int tamano = 0;
    char *lexema = NULL;

    // Ambos en el mismo bloque
    if (((inicio >= bloque1 && inicio < bloque1 + TAMANO_BLOQUE) && (
             delantero >= bloque1 && delantero < bloque1 + TAMANO_BLOQUE)) || (
            (inicio >= bloque2 && inicio < bloque2 + TAMANO_BLOQUE) &&
            (delantero >= bloque2 && delantero < bloque2 + TAMANO_BLOQUE))) {
        tamano = delantero - inicio;

        lexema = (char *) malloc(tamano + 1);
        if (lexema) {
            memcpy(lexema, inicio, tamano);
        }
    }

    // inicio en bloque1, delantero en bloque2
    else if ((inicio >= bloque1 && inicio < bloque1 + TAMANO_BLOQUE) &&
             (delantero >= bloque2 && delantero < bloque2 + TAMANO_BLOQUE)) {
        int tamano1 = TAMANO_BLOQUE - 1 - (inicio - bloque1);//parte en bloque 1
        int tamano2 = delantero - bloque2;

        lexema = (char *) malloc(tamano1 + tamano2 + 1);
        if (lexema) {
            memcpy(lexema, inicio, tamano1);
            memcpy(lexema + tamano1, bloque2, tamano2);
            tamano = tamano1 + tamano2;
        }
    }

    // inicio en bloque2, delantero en bloque1
    else if ((inicio >= bloque2 && inicio < bloque2 + TAMANO_BLOQUE) &&
             (delantero >= bloque1 && delantero < bloque1 + TAMANO_BLOQUE)) {
        int tamano1 = TAMANO_BLOQUE - 1 - (inicio - bloque2);
        int tamano2 = delantero - bloque1;

        lexema = (char *) malloc(tamano1 + tamano2 + 1);
        if (lexema) {
            memcpy(lexema, inicio, tamano1);
            memcpy(lexema + tamano1, bloque1, tamano2);
            tamano = tamano1 + tamano2;
        }
    }

    else {
        funcionDeError(ERROR_PUNTEROS_FUERA_BLOQUES, lineaActual, "Punteros de inicio/delantero fuera de los bloques");
    }

    if (lexema == NULL) {
        lexema = (char *) malloc(1);
        tamano = 0;
    }

    lexema[tamano] = '\0';
    buscandoComienzo = 1;
    return lexema;
}

// Deshace la ultima lectura. Si cruza entre bloques activa bloqueCargado
// para que siguienteCaracter no vuelva a leer de disco.
void retrocederCaracter() {
    if (delantero == bloque1) {
        delantero = bloque2 + (TAMANO_BLOQUE - 1);
        bloqueCargado = 1;
    }
    else if (delantero == bloque2) {
        delantero = bloque1 + (TAMANO_BLOQUE - 1);
        bloqueCargado = 1;
    } else {
        delantero--;
    }
}

// Si el EOF está al final del bloque es centinela -> cargamos/saltamos al otro bloque.
// Si está en medio del bloque es el EOF real del fichero.
char siguienteCaracter() {
    if (*delantero == EOF) {
        if (delantero == bloque1 + TAMANO_BLOQUE - 1) {
            if (bloqueCargado) {
                delantero = bloque2;
                bloqueCargado = 0;
            } else {
                cargarBloque(2);
            }
        }
        else if (delantero == bloque2 + TAMANO_BLOQUE - 1) {
            if (bloqueCargado) {
                delantero = bloque1;
                bloqueCargado = 0;
            } else {
                cargarBloque(1);
            }
        }
        else
            return *delantero;
    }
    char leido = *delantero++;
    //printf("siguienteCaracter: '%c' (ASCII %d)\n", leido, leido);
    return leido;
}

void ignorarCaracteres() {
    buscandoComienzo = 1;
}

void cerrarSistemaDeEntrada() {
    if (fichero) {
        fclose(fichero);
    }
}
