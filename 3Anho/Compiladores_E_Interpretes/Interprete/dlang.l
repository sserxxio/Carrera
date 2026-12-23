%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ts.h"
#include "hash_table.h"
#include "lexico.h"
#include "parser.tab.h"

static A_LEXICO *lexico_actual    = NULL;
static simbolo_t *token_buffer    = NULL;

/* ── Búfer de línea para leer desde teclado ─────────────────── */
static char *linea_actual = NULL;
static int   pos_linea    = 0;
static int   len_linea    = 0;


#define YY_INPUT(buf, result, max_size)                         \
    do {                                                        \
        if (linea_actual == NULL || pos_linea >= len_linea) {   \
            result = YY_NULL;                                   \
        } else {                                                \
            int n = len_linea - pos_linea;                      \
            if (n > max_size) n = max_size;                     \
            memcpy(buf, linea_actual + pos_linea, n);           \
            pos_linea += n;                                     \
            result = n;                                         \
        }                                                       \
    } while(0)


static simbolo_t *token_tabla(void)
{
    return obtener(lexico_actual->tabla, yytext);
}

hash_table_t *obtener_tabla_lexico(void) 
{
    if (!lexico_actual) return NULL;
    return lexico_actual->tabla;
}

void cargar_linea(char *linea) /* Funcion que carga una linea entera de la consola al flex */
{
    linea_actual = linea;
    pos_linea    = 0;
    len_linea    = strlen(linea);
    yyrestart(yyin);   /* resetea el estado interno de Flex */
}

void guardar_contexto_entrada(CONTEXTO_ENTRADA *ctx) /* Guarda el archivo y la posicion en donde se quedo con varios loads */
{
    if (!ctx) return;
    ctx->linea = linea_actual;
    ctx->pos = pos_linea;
    ctx->len = len_linea;
}

void restaurar_contexto_entrada(const CONTEXTO_ENTRADA *ctx) /* Vuelve al archivo */
{
    if (!ctx) return;
    linea_actual = ctx->linea;
    pos_linea = ctx->pos;
    len_linea = ctx->len;
    yyrestart(yyin);
}
%}

%option noyywrap
%option yylineno
%option noinput nounput

%x COM_BLOQUE
%x COM_ANIDADO

LETRA   [a-zA-Z_]
ALNUM   [a-zA-Z0-9_]
DIGITO  [0-9]
SEQ     {DIGITO}({DIGITO}|"_")*
EXP     [eE][+-]?{SEQ}
SUFIJO  [fFL]

%%

[ \t\r]+        { /* ignorar espacios ,no el \n, Bison lo necesita */ }
"\n"            { return '\n'; }


"e"   { return E; } /* Funciones */
"pi"   { return PI; }
"sin"   { return SIN; }
"cos"   { return COS; }
"tan"   { return TAN; }

"clean"  { return CLEAN; }
"clear"  { return CLEAR; }
"load"  { return LOAD; }
"help"  { return HELP; }
"workplace"  { return WORKPLACE; }
"quit"  { return QUIT; }
"echo"  { return ECHOT; }

"asin"  { return ASIN; }
"acos"  { return ACOS; }
"atan"  { return ATAN; }

"log"  { return LOG; }
"exp"  { return EXP; }

\"[^\"\n]*\" {
                    size_t n = (size_t)yyleng;
                    yylval.cadena = malloc(n - 1);
                    if (!yylval.cadena) {
                        return 0;
                    }
                    memcpy(yylval.cadena, yytext + 1, n - 2);
                    yylval.cadena[n - 2] = '\0';
                    return CADENA;
                 }

{SEQ}"."{SEQ}?{EXP}?{SUFIJO}?  { yylval.flotante = atof(yytext); return FLOT; }
"."{SEQ}{EXP}?{SUFIJO}?         { yylval.flotante = atof(yytext); return FLOT; }
{SEQ}{EXP}{SUFIJO}?             { yylval.flotante = atof(yytext); return FLOT; }
{SEQ}{SUFIJO}                   { yylval.flotante = atof(yytext); return FLOT; }
{SEQ}                           { yylval.flotante = atof(yytext); return FLOT; }

[+\-*/%<>!=&|^~(){}[\];,:.\\]  { return (unsigned char)yytext[0]; }

{LETRA}{ALNUM}*/[ \t]*=  {
                    yylval.cadena = strdup(yytext);
                    return ID_ASIG;
                 }

{LETRA}{ALNUM}*  {
                    token_buffer = token_tabla();
                    if (token_buffer && token_buffer->token != ID) {
                        return token_buffer->token;
                    }
                    yylval.cadena = strdup(yytext);
                    return ID;
                 }

.   { /* carácter no reconocido */ }

%%


A_LEXICO *inicializarL(char *archivo, hash_table_t *tabla) /* Ponemos la funciona de inicializar en flex */
{
    A_LEXICO *analizador = malloc(sizeof(A_LEXICO));
    if (!analizador) return NULL;

    analizador->tabla   = tabla;
    analizador->linea   = 1;
    analizador->archivo = NULL;

    if (archivo != NULL) { /* Vemos si abrimos con un archivo o para leer con consola */
        analizador->archivo = fopen(archivo, "r");
        if (!analizador->archivo) {
            printf("Archivo no encontrado\n");
            free(analizador);
            return NULL;
        }
        yyin = analizador->archivo;
    } else {
        yyin = stdin;
    }

    lexico_actual = analizador;
    return analizador;
}

void liberarL(A_LEXICO *analizador) /* Liberamos la memoria del analizador y flex */
{
    if (!analizador) return;
    yylex_destroy();
    if (analizador->archivo) fclose(analizador->archivo);
    liberarT(analizador->tabla);
    free(analizador);
}

void finalizar_programa(void) 
{
    if (lexico_actual) { /* Acabamos el programa y liberamos y destruimos todo */
        A_LEXICO *analizador = lexico_actual;
        lexico_actual = NULL;
        liberarL(analizador);
    }

    exit(0);
}