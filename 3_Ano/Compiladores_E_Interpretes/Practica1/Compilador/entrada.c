#include <stdio.h>
#include <stdlib.h>
#include "entrada.h"

ENTRADA* inicializarE(char* archivo){
    
    ENTRADA* entrada = malloc(sizeof(ENTRADA));
    if(!entrada) return NULL;
    
    //Inicializamos el buffer con los 2 EOF y hacemos que ambos punteros apunten a la primera posicion
    entrada->buffer[MAX-1] = EOF;
    entrada->buffer[(MAX/2)-1] = EOF;
    entrada->inicio = 0;
    entrada->delante = -1;
    
    //Abrimos el archivo
    entrada->archivo = fopen(archivo, "r");
    if(entrada->archivo == NULL){
        free(entrada);
        printf("Archivo no encontrado\n");
        return NULL;
    }
    int leidos = fread(entrada->buffer, 1, (MAX/2)-1, entrada->archivo);
    entrada->buffer[leidos] = EOF;

    return entrada;
}

char siguienteCaracter(ENTRADA* entrada){

    //Movemos el puntero ahcia delante y agarramos el caracter
    entrada->delante++;
    char caracter = entrada->buffer[entrada->delante];
    
    //Comprobamos si es EOF
    if(caracter == EOF){

        //Si es un EOF en uno de los finales de cada buffer, entonces cargamos el siguiente buffer y movemos el puntero
        if(entrada->delante == (MAX / 2) - 1){

            int leidos = fread(entrada->buffer + (MAX/2), 1, (MAX/2)-1, entrada->archivo);

            //'fread()' no guarda EOFS asi que lo ponemos manualmente ayudandonos de los bytes leidos
            entrada->buffer[(MAX/2) + leidos] = EOF;
            entrada->delante = MAX/2;

            //Devolvemos el caracter
            return entrada->buffer[entrada->delante];
        }else if(entrada->delante == MAX - 1){
            
            int leidos = fread(entrada->buffer, 1, (MAX/2)-1, entrada->archivo);
            
            //'fread()' no guarda EOFS asi que lo ponemos manualmente ayudandonos de los bytes leidos
            entrada->buffer[leidos] = EOF;
            entrada->delante = 0;

            //Devolvemos el caracter
            return entrada->buffer[entrada->delante];
        }
    }

    //Si no es EOF, devolvemos el caracter
    return caracter;
}

void aceptarLexema(ENTRADA* entrada){

    //Mueve el caracter de inicio a donde esta el de delante y mueve el de delante atras para leer otra vez el caracter separador
    entrada->inicio = entrada->delante;
    entrada->delante--;
}

char* getCadena(ENTRADA* entrada){

    char* cadena = NULL;
    int inicio = entrada->inicio;
    int delante = entrada->delante;
    
    int tamano = 0;

    //Comprobamos si los 2 punteros estan en el mismo buffer

    //Si inicio esta en el 1º y delante en el 2º
    if(inicio < (MAX/2)-1 && delante > (MAX/2)-1){

        //Reservamos tamaño para la cadena, restamos 1 por el EOF en el medio
        tamano = delante-inicio-1;
        cadena = (char*)malloc(sizeof(char) * tamano + 1);

        //Recorremos desde inicio, usamos una variable auxiliar para evitar el EOF
        int a = 0;
        for(int i = 0; i < tamano+1; i++){    
            if(entrada->buffer[inicio+i] != EOF){
                cadena[a] = entrada->buffer[inicio+i];
                a++;
            }
        }

        cadena[tamano] = '\0';
        
    } //Si inicio esta en el 2º y delante en el 1º
    else if(inicio > (MAX/2)-1 && delante < (MAX/2)-1){
        
        //Reservamos tamaño para la cadena, restamos 1 por el EOF en el medio
        tamano = delante + MAX - inicio - 1;
        cadena = (char*)malloc(sizeof(char) * tamano + 1);
        
        //Recorremos desde inicio, usamos una variable auxiliar para evitar el EOF
        int a = 0;
        for(int i = 0; i < tamano+1; i++){
            int r = (inicio+i) % MAX;

            if(entrada->buffer[r] != EOF){
                cadena[a] = entrada->buffer[r];
                a++;
            }
        }
        cadena[tamano] = '\0';

    } //Si ambos punteros estan en el mismo buffer
    else{
        //Reservamos tamaño y recorremos toda la cadena
        tamano = delante-inicio;
        cadena = (char*)malloc(sizeof(char) * tamano+1);
        for(int i = 0; i < tamano; i++){
            cadena[i] = entrada->buffer[inicio+i];
        }
        cadena[tamano] = '\0';
    }

    return cadena;
}

void liberarE(ENTRADA* entrada){

    fclose(entrada->archivo);
    free(entrada);
}