#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "lexico.h"
#include "entrada.h"
#include "ts.h"
#include "errores.h"
#include "definiciones.h"

static int linea = 1;
static int hubo_desbordamiento = 0; // Señal para que el bucle principal descarte y continue

// Añade c al buffer; aborta si se supera el tamaño maximo
void add_char(char *buffer, int *i, char c){
    if(*i >= TAM_MAX_LEXEMA-1)
        errorLexemaLargo();
    buffer[(*i)++] = c;
}

// Gestiona el desbordamiento: imprime el fragmento, invalida inicio y activa los flags
static void check_desbordamiento(char c, char *buffer, int i, int *desbordado){
    if(c == DESBORDAMIENTO && !(*desbordado)){
        buffer[i] = '\0';
        errorDesbordamiento(linea, buffer);
        invalidarInicio();
        hubo_desbordamiento = 1;
        *desbordado = 1;
    }
}

// Reconoce identificadores y palabras reservadas: [a-zA-Z_][a-zA-Z0-9_]*
int automata_identificador(Token *t){
    char buffer[TAM_MAX_LEXEMA];
    int i = 0;
    int desbordado = 0;
    char c = siguienteCaracter();
    // El primer caracter debe ser letra o '_'
    if(!(isalpha(c) || c=='_')){
        devolverCaracter();
        return 0;
    }
    add_char(buffer, &i, c);
    // Consume el resto de caracteres validos
    while(1){
        c = siguienteCaracter();
        check_desbordamiento(c, buffer, i, &desbordado); // Verifica si hubo desbordamiento en cada caracter
        if(isalnum(c) || c=='_'){
            if(!desbordado) // Solo añade al buffer si no hubo desbordamiento
                add_char(buffer, &i, c);
        } else{
            devolverCaracter();
            break;
        }
    }
    if(desbordado) // Si hubo desbordamiento, el token no es valido; se descarta y se continua
        return 0;
    buffer[i] = '\0';
    // Busca en la tabla; si no existe lo inserta como ID
    int token = buscarTS(buffer);
    if(token == -1)
        token = insertarTS(buffer, ID);
    t->componente_lexico = token;
    t->lexema = strdup(buffer); // Inserta el identificador como lexema para que pueda ser referenciado por el parser
    return 1;
}

// Reconoce literales numericos: binarios (0b/0B) y decimales con fraccion y exponente
int automata_numero(Token *t){
    char buffer[TAM_MAX_LEXEMA];
    int i = 0;
    int desbordado = 0;
    char c = siguienteCaracter();
    if(!isdigit(c)){
        devolverCaracter();
        return 0;
    }
    add_char(buffer, &i, c);
    // Comprueba si hay prefijo de base binaria
    if(c == '0'){
        char sig = siguienteCaracter();
        check_desbordamiento(sig, buffer, i, &desbordado); // Verifica desbordamiento al leer el siguiente caracter
        switch(sig){
            case 'b': case 'B':
                // Consume digitos binarios y separadores '_'
                if(!desbordado) // Solo añade al buffer si no hubo desbordamiento
                    add_char(buffer, &i, sig);
                while(1){
                    c = siguienteCaracter();
                    check_desbordamiento(c, buffer, i, &desbordado); // Verifica desbordamiento en cada caracter
                    if(c=='0' || c=='1' || c=='_'){
                        if(!desbordado) // Solo añade al buffer si no hubo desbordamiento
                            add_char(buffer, &i, c);
                    } else{
                        devolverCaracter();
                        break;
                    }
                }
                if(desbordado)
                    return 0;
                buffer[i] = '\0';
                if(buscarTS(buffer) == -1)
                    insertarTS(buffer, NUMERO);
                t->componente_lexico = NUMERO;
                t->lexema = strdup(buffer); // Inserta el numero como lexema para que pueda ser referenciado por el parser
                return 1;
            default:
                // No es prefijo binario; sigue como decimal
                if(!desbordado)
                    devolverCaracter();
                break;
        }
    }
    // Parte entera decimal; '_' permitido como separador visual
    while(1){
        c = siguienteCaracter();
        check_desbordamiento(c, buffer, i, &desbordado); // Verifica desbordamiento en cada caracter
        if(isdigit(c) || c=='_'){
            if(!desbordado)
                add_char(buffer, &i, c);
        } else
            break;
    }
    // Parte fraccionaria opcional
    if(c=='.'){
        if(!desbordado)
            add_char(buffer, &i, c);
        while(1){
            c = siguienteCaracter();
            check_desbordamiento(c, buffer, i, &desbordado);  // Verifica desbordamiento en cada caracter
            if(isdigit(c)){
                if(!desbordado)
                    add_char(buffer, &i, c);
            } else
                break;
        }
    }
    // Exponente opcional e/E con signo opcional
    switch(c){
        case 'e': case 'E':
            if(!desbordado)
                add_char(buffer, &i, c);
            c = siguienteCaracter();
            check_desbordamiento(c, buffer, i, &desbordado); // Verifica desbordamiento al leer el siguiente caracter
            if(c=='+' || c=='-'){
                if(!desbordado)
                    add_char(buffer, &i, c);
            } else
                devolverCaracter();
            while(1){
                c = siguienteCaracter();
                check_desbordamiento(c, buffer, i, &desbordado); // Verifica desbordamiento en cada caracter
                if(isdigit(c)){
                    if(!desbordado)
                        add_char(buffer, &i, c);
                } else
                    break;
            }
            break;
        default:
            break;
    }
    devolverCaracter(); // Devuelve el caracter que no pertenece al numero
    if(desbordado)
        return 0;
    buffer[i] = '\0';
    if(buscarTS(buffer) == -1)
        insertarTS(buffer, NUMERO);
    t->componente_lexico = NUMERO;
    t->lexema = strdup(buffer); // Inserta el numero como lexema para que pueda ser referenciado por el parser
    return 1;
}

// Reconoce cadenas delimitadas por comillas dobles; gestiona secuencias de escape
int automata_string(Token *t){
    char buffer[TAM_MAX_LEXEMA];
    int i = 0;
    int desbordado = 0;
    char c = siguienteCaracter();
    if(c != '"'){ // No empieza con comilla: no es un string
        devolverCaracter();
        return 0;
    }
    add_char(buffer, &i, c);
    while(1){
        c = siguienteCaracter();
        check_desbordamiento(c, buffer, i, &desbordado); // Verifica desbordamiento en cada caracter
        if(!desbordado)
            add_char(buffer, &i, c);
        // Secuencia de escape: consume el siguiente caracter sin interpretarlo
        if(c=='\\'){ // Caracter de escape; añade la barra y el siguiente caracter sin procesar
            char esc = siguienteCaracter();
            check_desbordamiento(esc, buffer, i, &desbordado);
            if(!desbordado)
                add_char(buffer, &i, esc);
            continue;
        }
        if(c=='"')
            break; // Comilla de cierre: fin del string
        if(c=='\n')
            linea++; // Incrementa el contador de linea si el string abarca varias lineas
    }
    if(desbordado)
        return 0;
    buffer[i] = '\0';
    if(buscarTS(buffer) == -1)
        insertarTS(buffer, STRING);
    t->componente_lexico = STRING;
    t->lexema = strdup(buffer); // Inserta el string como lexema para que pueda ser referenciado por el parser
    return 1;
}

// Reconoce y descarta comentarios: // linea, /* bloque */ y /+ anidado +/
int automata_comentario(){
    char c = siguienteCaracter();
    if(c!='/'){
        devolverCaracter();
        return 0;
    }
    char sig = siguienteCaracter();
    switch(sig){
        case '/':
            // Consume hasta fin de linea o EOF
            while(1){
                c = siguienteCaracter();
                if(c==DESBORDAMIENTO){ // Si hay desbordamiento, invalida el inicio y continua consumiendo el comentario sin intentar reconocer tokens
                    invalidarInicio(); 
                    continue; 
                }
                if(c=='\n'){ 
                    linea++; 
                    break; 
                }
                if(c==EOF) 
                    break;
            }
            return 1;
        case '*':
            // Consume hasta encontrar el cierre */
            while(1){
                c = siguienteCaracter();
                if(c==DESBORDAMIENTO){ 
                    invalidarInicio(); 
                    continue; 
                }
                if(c=='\n'){ 
                    linea++; 
                    continue; 
                }
                if(c=='*'){
                    char n = siguienteCaracter();
                    if(n==DESBORDAMIENTO){ 
                        invalidarInicio(); 
                        continue; 
                    }
                    if(n=='/') 
                        break; // Cierre del bloque
                    devolverCaracter();
                }
            }
            return 1;
        case '+': {
            // Consume con contador de nivel para soportar anidamiento
            int nivel = 1;
            while(nivel>0){
                c = siguienteCaracter();
                if(c==DESBORDAMIENTO){ 
                    invalidarInicio(); 
                    continue; 
                }
                if(c=='\n'){ 
                    linea++; 
                    continue; 
                }
                if(c=='/'){
                    char n = siguienteCaracter();
                    if(n==DESBORDAMIENTO){ 
                        invalidarInicio(); 
                        continue; 
                    }
                    if(n=='+') 
                        nivel++; // Abre un nivel mas
                    else 
                        devolverCaracter();
                } else if(c=='+'){
                    char n = siguienteCaracter();
                    if(n==DESBORDAMIENTO){ 
                        invalidarInicio(); 
                        continue; 
                    }
                    if(n=='/') 
                        nivel--; // Cierra un nivel
                    else 
                        devolverCaracter();
                }
            }
            return 1;
        }
        default:
            // No era comentario; devuelve los dos caracteres leidos
            devolverCaracter();
            devolverCaracter();
            return 0;
    }
}

// Reconoce operadores y simbolos; detecta los operadores dobles +=, ==, ++
int automata_simbolo(Token *t){
    char c = siguienteCaracter();
    char lex[3] = {c, '\0', '\0'};
    switch(c){ // Casos de operadores dobles que comparten prefijo con operadores simples
        case '+': {
            char sig = siguienteCaracter();
            switch(sig){ // Puede ser +=, ++ o solo +
                case '=': 
                    lex[1]='='; 
                    t->componente_lexico=MAS_IGUAL; 
                    break;
                case '+': 
                    lex[1]='+'; 
                    t->componente_lexico=MAS_MAS;   
                    break;
                default:  
                    devolverCaracter(); 
                    t->componente_lexico=(int)c; 
                    break;
            }
            break;
        }
        case '=': { // Puede ser == o solo =
            char sig = siguienteCaracter();
            if(sig=='='){ 
                lex[1]='='; 
                t->componente_lexico=IGUAL_IGUAL; 
            }
            else{ 
                devolverCaracter(); 
                t->componente_lexico=(int)c; 
            }
            break;
        }
        default: // Simbolos de un solo caracter; si no es un simbolo reconocido, devuelve 0 para indicar que no se reconocio nada
            if(ispunct(c)){ 
                t->componente_lexico=(int)c; 
            }
            else{ 
                devolverCaracter(); 
                return 0; 
            }
            break;
    }
    if(buscarTS(lex) == -1)
        insertarTS(lex, t->componente_lexico);
    t->lexema = strdup(lex); // Inserta el simbolo como lexema para que pueda ser referenciado por el parser
    return 1;
}

// Punto de entrada del analizador lexico; solicita tokens hasta EOF
Token siguienteComponenteLexico(){
    Token t;
    char c;
    while(1){
        c = siguienteCaracter();
        switch(c){
            case ' ': case '\t': case '\r': 
                continue; // Ignora espacios
            case '\n': 
                linea++; // Incrementa el contador de linea
                continue;
            case EOF:
                t.componente_lexico = EOF_TOKEN;
                t.lexema = strdup("EOF"); // Inserta el token EOF en la tabla de simbolos para que pueda ser referenciado por el parser
                return t;
            default: break;
        }
        devolverCaracter();
        marcarInicio(); // Fija el inicio del proximo lexema
        hubo_desbordamiento = 0;
        // Cada automata devuelve 1 si reconocio algo, 0 si no
        // Los comentarios se descartan directamente con continue
        if(automata_comentario())
            continue;
        if(automata_identificador(&t) || hubo_desbordamiento){
            if(hubo_desbordamiento) continue;
            return t;
        }
        if(automata_numero(&t) || hubo_desbordamiento){
            if(hubo_desbordamiento) continue;
            return t;
        }
        if(automata_string(&t) || hubo_desbordamiento){
            if(hubo_desbordamiento) continue;
            return t;
        }
        if(automata_simbolo(&t))
            return t;
        // Ningun automata reconocio el caracter: error lexico
        c = siguienteCaracter();
        errorLexico(linea, c);
    }
}