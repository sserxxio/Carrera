#include <stdio.h>
#include <stdlib.h>
#include "entrada.h"
#include "errores.h"

static FILE *fuente;
static char bufferA[TAM_BLOQUE+1];
static char bufferB[TAM_BLOQUE+1];
static char *inicio;    // Marca el inicio del lexema que se esta analizando
static char *delantero; // Avanza caracter a caracter durante el analisis
static int usandoA = 1; // Indica que buffer contiene a delantero

// Carga un bloque del fichero y coloca el centinela EOF al final
void cargarBloque(char *buffer){
    size_t leidos = fread(buffer, 1, TAM_BLOQUE, fuente);
    buffer[leidos] = (char)EOF;
}

// Abre el fichero fuente e inicializa el doble buffer
void inicializarEntrada(char *nombre){
    fuente = fopen(nombre, "r");
    if(!fuente)
        errorFichero();
    cargarBloque(bufferA); // Carga el primer bloque en bufferA
    inicio    = bufferA;
    delantero = bufferA;
}

// Devuelve el siguiente caracter del fichero fuente
char siguienteCaracter(){
    char c = *delantero++;
    if(c == (char)EOF){
        // Cambia al buffer contrario y lo recarga con el siguiente bloque
        if(usandoA){
            cargarBloque(bufferB);
            delantero = bufferB;
            usandoA = 0;
        } else {
            cargarBloque(bufferA);
            delantero = bufferA;
            usandoA = 1;
        }
        char *bufActual = usandoA ? bufferA : bufferB;
        // Si inicio esta en el buffer recien cargado, delantero va a sobreescribir el comienzo del lexema actual: desbordamiento
        if(inicio != NULL && inicio >= bufActual && inicio < bufActual + TAM_BLOQUE){
            invalidarInicio();
            c = *delantero++; // Avanza igualmente para no dejar delantero fuera de rango
            return DESBORDAMIENTO;
        }
        c = *delantero++;
    }
    return c;
}

// Retrocede un caracter en el buffer activo
void devolverCaracter(){
    delantero--;
}

// Fija inicio al comienzo del lexema que se va a reconocer
void marcarInicio(){
    inicio = delantero;
}

// Invalida inicio para evitar falsas detecciones tras un desbordamiento
void invalidarInicio(){
    inicio = NULL;
}

// Cierra el fichero fuente
void cerrarEntrada(){
    fclose(fuente);
}