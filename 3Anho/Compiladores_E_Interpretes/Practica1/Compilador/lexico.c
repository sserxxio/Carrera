#include <stdio.h>
#include <stdlib.h>
#include "ts.h"
#include "hash_table.h"
#include "lexico.h"
#include "definiciones.h"
#include <ctype.h>
#include <string.h>
#include "errores.h"


simbolo_t* getToken(A_LEXICO* analizador, int id, int sim, int integer, int floating, int string, int binary){

    simbolo_t* tokenActual;
    
    //Pedimos la cadena al sistema de entrada
    char* cadena = getCadena(analizador->entrada);

    //Si era un identificador/palabra reservada, lo introducimos/obtenemos de la tabla de simbolos
    if(id == 100 || (sim >= 100 && strlen(cadena) > 1)){
        tokenActual = consultar(analizador->tabla,cadena);
    }
    else{
        
        //Si no, comprobamos que tipo de valor es y ponemos un valor (0 por defecto por si acaso pra que no rompa, pero no deberia suceder)
        tokenActual = malloc(sizeof(simbolo_t));
        tokenActual->lexema = strdup(cadena);
        
        if(integer >= 100 || binary >= 100){
            tokenActual->token = NUM;
        }else if(floating >= 100){
            tokenActual->token = FLT;
        }else if(string >= 100){
            tokenActual->token = STR;
        }else{
            tokenActual->token = 0;
        }
    }
    
    free(cadena);
    return tokenActual;
}

//AUTOMATAS

//Cada numero que puede tener cada variable es un estado
//Si el estado es >=100, es un estado final
//Si el estado es <100, es un estado no final
//Si el estado es -1, es imposible llegar a un estado final

void automataID(A_LEXICO* analizador, char caracter){

    if(isalpha(caracter) || caracter == '_'){
        if(analizador->aId == 0){
            analizador->aId = 100;
        }
        //Si 100, 100
    }
    else if(isdigit(caracter)){
        if(analizador->aId == 0){
            analizador->aId = -1;
        }
        //Si 100, 100
    }else{
        analizador->aId = -1;
    }
}

void automataSim(A_LEXICO* analizador, char caracter){

    switch(caracter){

        case '(': case ')': case '{': case '}': case '[': case ']': case ';': case ',': 
        case EOF: case ' ': case '\n': case '\t': case '\\': case ':': case '%':
            switch(analizador->aSim){
                case 0: 
                    analizador->aSim = 101;
                    break;
                default:
                    analizador->aSim = -1;
                    break;
            }
        break;
        case '*': case '/': case '<': case '>':  case '!':
            switch(analizador->aSim){
                case 0: 
                    analizador->aSim = 100;
                    break;
                default:
                    analizador->aSim = -1;
                    break;
            }
        break;
        case '=':
            switch(analizador->aSim){
                case 0: 
                    analizador->aSim = 100;
                    break;
                case 100:
                case 102:
                    analizador->aSim = 101;
                    break;
                default:
                    analizador->aSim = -1;
                    break;
            }
        break;
        case '+': case '-':
            switch(analizador->aSim){
                case 0: 
                    analizador->aSim = 102;
                    break;
                case 102:
                    analizador->aSim = 101;
                    break;
                default:
                    analizador->aSim = -1;
                    break;
            }
        break;
        default:
            analizador->aSim = -1;
        break;
    }
}

void automataTex(A_LEXICO* analizador, char caracter){

    switch(caracter){
        case '"':
            switch(analizador->aTex){
                case 0:
                case 2:
                    analizador->aTex = 1;
                    break;
                case 1:
                    analizador->aTex = 100;
                    break;
                default:
                    analizador->aTex = -1;
                    break;
            }        
        break;
        
        case '\\':
            switch(analizador->aTex){
                case 1: 
                    analizador->aTex = 2;
                    break;
                default:
                    analizador->aTex = -1;
                    break;
            }
        break;

        case '\n':
            analizador->aTex = -1;

        default:
            switch(analizador->aTex){
                case 1: 
                    break;
                case 2:
                    analizador->aTex = 1;
                    break;
                default:
                    analizador->aTex = -1;
                    break;
            }
        break;
    }
}

void automataInt(A_LEXICO* analizador, char caracter){

    if(isdigit(caracter) && analizador->aInt != -1){
        analizador->aInt = 100;
    }
    else if(caracter == '_' && analizador->aInt == 100){
        analizador->aInt = 101;
    }else{
        analizador->aInt = -1;
    }
}

void automataFloat(A_LEXICO* analizador, char caracter){

    if(isdigit(caracter)){
        switch(analizador->aFloat){
            case 0: 
                analizador->aFloat = 4;
                break;
            case 2:
            case 3:
                analizador->aFloat = 103;
                break;    
            case 1:
            case 101: 
                analizador->aFloat = 102;
                break;
            case 4:
            case 102:
            case 103: 
                break;
            default:
                analizador->aFloat = -1;
                break;
        }
    }
    else{

        switch(caracter){
            case '_':
                switch(analizador->aFloat){
                    case 4:
                    case 102:
                    case 103: 
                        break;
                    default:
                        analizador->aFloat = -1;
                        break;
                }        
            break;
            
            case '.':
                switch(analizador->aFloat){
                    case 0: 
                        analizador->aFloat = 1;
                        break;
                    case 4: 
                        analizador->aFloat = 101;
                        break;
                    default:
                        analizador->aFloat = -1;
                        break;
                }        
            break;

            case 'e':
            case 'E':
                switch(analizador->aFloat){
                    case 4: 
                    case 102:
                        analizador->aFloat = 2;
                        break;
                    default:
                        analizador->aFloat = -1;
                        break;
                }        
            break;

            case '+':
            case '-':
                switch(analizador->aFloat){
                    case 2: 
                        analizador->aFloat = 3;
                        break;
                    default:
                        analizador->aFloat = -1;
                        break;
                }        
            break;

            case 'f':
            case 'F':
            case 'L':
                switch(analizador->aFloat){
                    case 4: 
                    case 102:
                    case 103:
                        analizador->aFloat = 104;
                        break;
                    default:
                        analizador->aFloat = -1;
                        break;
                }        
            break;

            default:
                analizador->aFloat = -1;
            break;
        }
    }
}

void automataBin(A_LEXICO* analizador, char caracter){

    switch(caracter){
        case '0':
            switch (analizador->aBin)
            {
                case 0:
                    analizador->aBin = 1;
                    break;
                case 100:
                case 2:
                    analizador->aBin = 100;
                    break;
                default:
                    analizador->aBin = -1;
                    break;
            }
        break;

        case '_':
            if(analizador->aBin != 100)
                analizador->aBin = -1;
        
        case '1':
            switch (analizador->aBin)
            {
                case 100:
                case 2:
                    analizador->aBin = 100;
                    break;
                default:
                    analizador->aBin = -1;
                    break;
            }
        break;

        case 'b':
            if(analizador->aBin == 1){
                analizador->aBin = 2;
            }else{
                analizador->aBin = -1;
            }
        break;

        default:
            analizador->aBin = -1;
        break;
    }
}

void automataCom(A_LEXICO* analizador, char caracter){
    
    switch(caracter){
        case '/':
            switch (analizador->aCom)
            {
                case 0:
                    analizador->aCom = 1;
                    break;
                case 1:
                case 100:
                    analizador->aCom = 100;
                    break;
                default:
                    analizador->aCom = -1;
                    break;
            }
        break;
        
        case '\n':
            analizador->aCom = -1;
        break;

        default:
            switch (analizador->aCom)
            {
                case 100:
                    break;
                default:
                    analizador->aCom = -1;
                    break;
            }
        break;
    }
}

void automataComM(A_LEXICO* analizador, char caracter){
    
    switch(caracter){
        case '/':
            switch (analizador->aComM)
            {
                case 0:
                    analizador->aComM = 1;
                    break;
                case 3:
                    analizador->aComM = 100;
                    break;
                default:
                    analizador->aComM = -1;
                    break;
            }
        break;
        
        case '*':
            switch (analizador->aComM)
            {
                case 1:
                    analizador->aComM = 2;
                    break;
                case 2:
                case 3:
                    analizador->aComM = 3;
                    break;
                default:
                    analizador->aComM = -1;
                    break;
            }
        break;

        default:
            switch (analizador->aComM)
            {
                case 2:
                case 3:
                    analizador->aComM = 2;
                    break;
                default:
                    analizador->aComM = -1;
                    break;
            }
        break;
    }
}

void automataComA(A_LEXICO* analizador, char caracter){
    
    switch(caracter){
        case '/':
            switch (analizador->aComA)
            {
                case 0:
                    analizador->aComA = 1;
                    break;
                case 2:
                case 3:
                    analizador->aComA = 3;
                    break;
                case 4:
                    if(analizador->numCom > 0){
                        analizador->aComA = 2;
                        analizador->numCom--;
                    }else{
                        analizador->aComA = 100;
                    }
                    break;
                default:
                    analizador->aComA = -1;
                    break;
            }
        break;
        
        case '+':
            switch (analizador->aComA)
            {
                case 1:
                    analizador->aComA = 2;
                    break;
                case 2:
                case 4:
                    analizador->aComA = 4;
                    break;
                case 3:
                    analizador->numCom++;
                    analizador->aComA = 2;
                    break;
                default:
                    analizador->aComA = -1;
                    break;
            }
        break;

        default:
            switch (analizador->aComA)
            {
                case 2:
                case 3:
                case 4:
                    analizador->aComA = 2;
                    break;
                default:
                    analizador->aComA = -1;
                    break;
            }
        break;
    }
}

simbolo_t* checkAutomatas(A_LEXICO* analizador, char caracter){

    //Guardamos los estados antes de los automatas
    int id = analizador->aId;
    int sim = analizador->aSim;
    int integer = analizador->aInt;
    int binary = analizador->aBin;
    int floating = analizador->aFloat;
    int string = analizador->aTex;

    int com = analizador->aCom;
    int comM = analizador->aComM;
    int comA = analizador->aComA;

    //Comprobamos todos los automatas (Excepto los que ya acabaron anteriormente)
    //Si todos lelgaron a un estado de no poder aceptar, se devuelve en lexema (acabando en el caracter anterior)
    int check = 9;

    //Automata de identificadores/palabras reservadas
    if(analizador->aId != -1){
        automataID(analizador, caracter);
        if(analizador->aId == -1){check--;}
    }else{check--;}
    //Automata de numeros binarios
    if(analizador->aBin != -1){
        automataBin(analizador, caracter);
        if(analizador->aBin == -1){check--;}
    }else{check--;}
    //Automata de numeros comentarios
    if(analizador->aCom != -1){
        automataCom(analizador, caracter);
        if(analizador->aCom == -1){check--;}
    }else{check--;}
    //Automata de numeros de punto flotante
    if(analizador->aFloat != -1){
        automataFloat(analizador, caracter);
        if(analizador->aFloat == -1){check--;}
    }else{check--;}
    //Automata de numeros enteros
    if(analizador->aInt != -1){
        automataInt(analizador, caracter);
        if(analizador->aInt == -1){check--;}
    }else{check--;}
    //Automata de simbolos
    if(analizador->aSim != -1){
        automataSim(analizador, caracter);
        if(analizador->aSim == -1){check--;}
    }else{check--;}
    //Automata de valores de texto (string)
    if(analizador->aTex != -1){
        automataTex(analizador, caracter);
        if(analizador->aTex == -1){check--;}
    }else{check--;}
    //Automata de comentarios multilinea (/* */)
    if(analizador->aComM != -1){
        automataComM(analizador, caracter);
        if(analizador->aComM == -1){check--;}
    }else{check--;}
    //Automata de comentarios anidados (/+ +/)
    if(analizador->aComA != -1){
        automataComA(analizador, caracter);
        if(analizador->aComA == -1){check--;}
    }else{check--;}

    if(check == 0){

        simbolo_t* tokenActual;

        //Obtenemos el token y aceptamos el lexema, depende de que valor sea se le dara un token
        //No lo pedimos si estamos en medio de un comentario
        if(com != 100 && comM != 100 && comA != 100){
            
            tokenActual = getToken(analizador, id, sim, integer, floating, string, binary);
        }

        //Si nos quedamos en un \n, restamos una linea ya que lo vamos a volver a leer al retroceder
        if(analizador->entrada->buffer[analizador->entrada->delante] == '\n'){
            analizador->linea--;
        }

        aceptarLexema(analizador->entrada);
    
        //Reiniciamos todos los automatas para el siguiente lexema
        analizador->aId = 0;
        analizador->aBin = 0;
        analizador->aCom = 0;
        analizador->aComM = 0;
        analizador->aComA = 0;
        analizador->aFloat = 0;
        analizador->aInt = 0;
        analizador->aSim = 0;
        analizador->aTex = 0;
        analizador->numCaracteres = 0;

        //No devolvemos nada si es un comentario o si es un espacio
        if(com != 100 && comM != 100 && comA != 100){
            
            if(!(tokenActual->lexema[0] == ' ' || tokenActual->lexema[0] == '\n' || tokenActual->lexema[0] == '\t')){
                return tokenActual;
            }else{
                free(tokenActual->lexema);
                free(tokenActual);
            }
        }
    }
    return NULL;

}

A_LEXICO* inicializarL(char* archivo, hash_table_t* tabla){

    //Reservamos memoria y comprobamos
    A_LEXICO* analizador = (A_LEXICO*)malloc(sizeof(A_LEXICO));
    if(!analizador) return NULL; 
    
    analizador->tabla = tabla;
    analizador->entrada = inicializarE(archivo);
    if(analizador->entrada == NULL) return NULL;

    //Inicializamos todas las variables a 0 (excepto la linea, a 1)
    analizador->aBin = 0; analizador->aCom = 0; analizador->aComM = 0; analizador->aComA = 0; analizador->aId = 0;
    analizador->aFloat = 0; analizador->aSim = 0; analizador->aTex = 0; analizador->aInt = 0;
    analizador->numCom = 0; analizador->linea = 1; analizador->numCaracteres = 0;

    return analizador;
}

simbolo_t* siguienteToken(A_LEXICO* analizador){

    simbolo_t* tokenActual;

    while(1){

        //Obtenemos el siguiente caracter
        char caracter = siguienteCaracter(analizador->entrada);

        //Vamos sumando lineas para saber si hay un error en que linea esta
        if(caracter == '\n'){
                analizador->linea++;
        }

        analizador->numCaracteres++;

        //Si encontramos un lexema de demasiados caracteres, lanzamos un error
        if(analizador->numCaracteres > MAX/2-2 && analizador->aComM == -1 && analizador->aComA == -1 && analizador->aCom == -1){
            lanzarError(analizador->linea);
            aceptarLexema(analizador->entrada);
            //Reseteamos los campos del analizado
            analizador->aId = 0;
            analizador->aBin = 0;
            analizador->aCom = 0;
            analizador->aComM = 0;
            analizador->aComA = 0;
            analizador->aFloat = 0;
            analizador->aInt = 0;
            analizador->aSim = 0;
            analizador->aTex = 0;

            analizador->numCaracteres = 0;

            return NULL;
        }

        //Lo introducimos en los automatas, y vemos si nos devuelven un token
        tokenActual = checkAutomatas(analizador, caracter);

        //Si devuelven NULL, continuamos
        if(tokenActual != NULL){

            //Si devuelven, vemos si ese token es EOF
            if(strlen(tokenActual->lexema) == 1){
                if(tokenActual->lexema[0] == EOF){
                    free(tokenActual->lexema);
                    tokenActual->lexema = "EOF";
                    tokenActual->token = TOK_EOF;
                }else if(tokenActual->token == 0){

                    tokenActual->token = tokenActual->lexema[0];
                }
                
            }
            analizador->numCaracteres = 0;
            return tokenActual;
        }
    }
}

void liberarL(A_LEXICO* analizador){
    
    liberarE(analizador->entrada);
    liberarT(analizador->tabla);
    free(analizador);
}