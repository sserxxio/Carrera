%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ts.h"
#include "hash_table.h"
#include "definiciones.h"
#include "lexico.h"
#include "errores.h"

/* Variables internas */

static A_LEXICO *lexico_actual = NULL;
static int profundidad_anidado = 0;
static simbolo_t *token_buffer = NULL;

/* Simbolos que no entran en la tabla */
static simbolo_t *token_simple(int tok)
{
    simbolo_t *s = malloc(sizeof(simbolo_t));
    if (!s) { perror("malloc token_simple"); exit(EXIT_FAILURE); }
    s->lexema = strdup(yytext);
    s->token  = tok;
    return s;
}
/* Simbolos que si entran en la tabla */
static simbolo_t *token_tabla(void)
{
    return consultar(lexico_actual->tabla, yytext);
}

%}

/* Opciones Flex */
%option noyywrap
%option yylineno
%option noinput nounput

/* Condiciones de inicio para comentarios */
%x COM_BLOQUE
%x COM_ANIDADO

/* Macros de expresiones regulares */
LETRA       [a-zA-Z_]
ALNUM       [a-zA-Z0-9_]
DIGITO      [0-9]

SEQ         {DIGITO}({DIGITO}|"_")*
EXP         [eE][+-]?{SEQ}
SUFIJO      [fFL]

%%


[ \t\r\n]+      { /* ignorar */ }       /* Espacios */

"//"[^\n]*      { /* ignorar */ }       /* Comentarios de linea */

"/*"                    { BEGIN(COM_BLOQUE); } /* Comentarios de bloque y anidados, al comenzar, entramos en un bloque de reglas */
<COM_BLOQUE>"*/"        { BEGIN(INITIAL); } /* Salimos del bloque de reglas especiales cuando se cierra el comentario */
<COM_BLOQUE>(.|\n)      { /* consumir el contenido */ }
<COM_BLOQUE><<EOF>>     {
    lanzarError(yylineno);
    BEGIN(INITIAL);
}

"/+"                    { profundidad_anidado = 1; BEGIN(COM_ANIDADO);} /* Comenzamos el comentario anidado y guardamos la profundidad */
<COM_ANIDADO>"/+"       { profundidad_anidado++;}
<COM_ANIDADO>"+/"       {
    if (--profundidad_anidado == 0)
        BEGIN(INITIAL);

    /* Salimos del bloque de reglas especiales cuando se cierra el comentario */
}
<COM_ANIDADO>(.|\n)     { /* consumir el contenido */ }
<COM_ANIDADO><<EOF>>    {
    lanzarError(yylineno);
    BEGIN(INITIAL);
}


\"([^\"\\\n]|\\.)*\"    { token_buffer = token_simple(STR); return STR;}    /* Texto */

"0b"[01][01_]*  {   /* Binarios */
    token_buffer = token_simple(NUM);
    return NUM;
}

{SEQ}"."{SEQ}?{EXP}?{SUFIJO}?  { token_buffer = token_simple(FLT); return FLT; }    /* Flotantes */
"."{SEQ}{EXP}?{SUFIJO}?         { token_buffer = token_simple(FLT); return FLT; }
{SEQ}{EXP}{SUFIJO}?             { token_buffer = token_simple(FLT); return FLT; }
{SEQ}{SUFIJO}                   { token_buffer = token_simple(FLT); return FLT; }

{SEQ}   {   /* Enteros */
    token_buffer = token_simple(NUM);
    return NUM;
}

"=="    { token_buffer = token_tabla(); return token_buffer->token; }   /* Caracteres */
"+="    { token_buffer = token_tabla(); return token_buffer->token; }
"-="    { token_buffer = token_tabla(); return token_buffer->token; }
"++"    { token_buffer = token_tabla(); return token_buffer->token; }

[+\-*/%<>!=&|^~(){}[\];,:.\\]  {
    token_buffer = token_simple((unsigned char)yytext[0]);
    return (unsigned char)yytext[0];
}

{LETRA}{ALNUM}* {   /* IDs y palabras reservadas */
    token_buffer = token_tabla();
    return token_buffer->token;
}

<<EOF>> {
    token_buffer          = malloc(sizeof(simbolo_t));
    token_buffer->lexema  = "EOF";   /* literal estático; no liberar */
    token_buffer->token   = TOK_EOF;
    return TOK_EOF;
}

.   {   /* Caracter no reconocido, por si acaso */ }

%%

/* Funciones */

A_LEXICO *inicializarL(char *archivo, hash_table_t *tabla)
{
    /*  */
    A_LEXICO *analizador = malloc(sizeof(A_LEXICO));
    if (!analizador) return NULL;

    analizador->tabla  = tabla;
    analizador->linea  = 1;

    analizador->archivo = fopen(archivo, "r");
    if (!analizador->archivo) {
        printf("Archivo no encontrado\n");
        free(analizador);
        return NULL;
    }

    /* Conectamos la entrada de Flex con el fichero abierto */
    yyin = analizador->archivo;

    return analizador;
}

/* siguienteToken(): delega en yylex() para obtener el siguiente token. */
simbolo_t *siguienteToken(A_LEXICO *analizador)
{
    lexico_actual = analizador;
    token_buffer  = NULL;

    int tok = yylex();

    /* Sincronizamos el contador de línea con el de flex */
    analizador->linea = yylineno;

    /* Por si acaso no funcione el EOF */
    if (tok == 0) {
        simbolo_t *s   = malloc(sizeof(simbolo_t));
        s->lexema      = "EOF";
        s->token       = TOK_EOF;
        return s;
    }

    return token_buffer;
}

/* Hace liberaciones de liberarE */
void liberarL(A_LEXICO *analizador)
{
    yylex_destroy();
    fclose(analizador->archivo);
    liberarT(analizador->tabla);
    free(analizador);
}
