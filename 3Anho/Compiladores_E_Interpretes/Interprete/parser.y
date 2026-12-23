%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexico.h"
#include "funciones.h"
#include <math.h>

int  yylex(void);
void yyerror(const char *msg);
static int asignar_variable(const char *nombre, double valor);

static double aplicar_funcion_tabla(const char *nombre, double argumento) //Para funciones matematicas
{
    //Recuperamos la tabla de simbolos
    hash_table_t *tabla = obtener_tabla_lexico();
    simbolo_t *simbolo;

    if (!tabla) {
        yyerror("tabla de simbolos no disponible");
        return 0.0;
    }

    //Recuperamos la funcion, comprobamos y la ejecutamos
    simbolo = obtener(tabla, (char *)nombre);
    if (!simbolo || !simbolo->dato.fnctptr) {
        yyerror("funcion no disponible en la tabla de simbolos");
        return 0.0;
    }

    return simbolo->dato.fnctptr(argumento);
}

static double aplicar_funcion_uni(const char *nombre) //Para funciones sin argumentos
{
    //Recuperamos la tabla de simbolos
    hash_table_t *tabla = obtener_tabla_lexico();
    simbolo_t *simbolo;

    if (!tabla) {
        yyerror("tabla de simbolos no disponible");
        return 0.0;
    }

    //Recuperamos la funcion, comprobamos y la ejecutamos
    simbolo = obtener(tabla, (char *)nombre);
    if (!simbolo || !simbolo->dato.fnctptr) {
        yyerror("funcion no disponible en la tabla de simbolos");
        return 0.0;
    }

    return simbolo->dato.fnctptr(tabla);
}

static int obtener_variable(const char *nombre, double *valor) //Obtener una variable de la tabla
{
    //Recuperamos la tabla de simbolos
    hash_table_t *tabla = obtener_tabla_lexico();
    simbolo_t *simbolo;

    if (!tabla) {
        yyerror("tabla de simbolos no disponible");
        return 0;
    }

    //Conseguimos la variable
    simbolo = obtener(tabla, (char *)nombre);
    if (!simbolo) {
        char mensaje[256];
        snprintf(mensaje, sizeof(mensaje), "variable no definida: %s", nombre);
        yyerror(mensaje);
        return 0;
    }

    *valor = simbolo->dato.var;
    return 1;
}

%}

%union {
    double flotante;
    char *cadena;
}

%token <flotante> FLOT
%token <cadena> ID
%token <cadena> ID_ASIG
%token <cadena> CADENA
%token SIN COS TAN ASIN ACOS ATAN LOG EXP E PI WORKPLACE CLEAN CLEAR QUIT HELP LOAD ECHOT
%type <flotante> expr term power factor funcion
%destructor { free($$); } <cadena>

%left  '+' '-'
%left  '*' '/'
%right '^'
%right UMENOS

%%

input:
      %empty
    | input linea
;

linea:
    expr '\n'   { printf("= %g\n", $1); }
    | expr ';' '\n'   { }
    | ID_ASIG '=' expr '\n' {
          if (!asignar_variable($1, $3)) {
              free($1);
              YYERROR;
          }
          printf("= %g\n", $3);
          free($1);
      }
    | ID_ASIG '=' expr ';' '\n'{
          if (!asignar_variable($1, $3)) {
              free($1);
              YYERROR;
          }
          free($1);
      }
    | '\n'        { }
    | error '\n'  { yyerrok; }
    | funcion       { }
;

expr:
      expr '+' term   { $$ = $1 + $3; }
    | expr '-' term   { $$ = $1 - $3; }
    | term            { $$ = $1; }
;

term:
      term '*' power  { $$ = $1 * $3; }
    | term '/' power  {
          if ($3 == 0.0) {
              yyerror("division por cero");
              $$ = 0;
          } else {
              $$ = $1 / $3;
          }
      }
    | power           { $$ = $1; }
;

power:
      factor '^' power { $$ = pow($1, $3); }  // derecha
    | factor           { $$ = $1; }
;

factor:
      FLOT               { $$ = $1; }
    | E                  {
          double valor_variable;
          if (!obtener_variable("e", &valor_variable)) {
              YYERROR;
          }
          $$ = valor_variable;
      }
    | PI                  {
          double valor_variable;
          if (!obtener_variable("pi", &valor_variable)) {
              YYERROR;
          }
          $$ = valor_variable;
      }
    | ID                  {
          double valor_variable;
          if (!obtener_variable($1, &valor_variable)) {
              free($1);
              YYERROR;
          }
          $$ = valor_variable;
          free($1);
      }
    | '(' expr ')'        { $$ = $2; }
    | '-' factor %prec UMENOS { $$ = -$2; }
    | SIN '(' expr ')'    { $$ = aplicar_funcion_tabla("sin", $3); }
    | COS '(' expr ')'    { $$ = aplicar_funcion_tabla("cos", $3); }
    | TAN '(' expr ')'    { $$ = aplicar_funcion_tabla("tan", $3); }
    | ASIN '(' expr ')'   { $$ = aplicar_funcion_tabla("asin", $3); }
    | ACOS '(' expr ')'   { $$ = aplicar_funcion_tabla("acos", $3); }
    | ATAN '(' expr ')'   { $$ = aplicar_funcion_tabla("atan", $3); }
    | EXP '(' expr ')'    { $$ = aplicar_funcion_tabla("exp", $3); }
    | LOG '(' expr ')'    { $$ = aplicar_funcion_tabla("log", $3); }
;

funcion:
        WORKPLACE '(' ')' { $$ = aplicar_funcion_uni("workplace"); }
    |   CLEAR '(' ')' { $$ = aplicar_funcion_uni("clear"); }
    |   CLEAN '(' ')' { $$ = aplicar_funcion_uni("clean"); }
    |   HELP '(' ')' { $$ = aplicar_funcion_uni("help"); }
    |   QUIT '(' ')' { $$ = aplicar_funcion_uni("quit"); }
    |   LOAD '(' CADENA ')' {
            hash_table_t *tabla = obtener_tabla_lexico();
            $$ = load(tabla, $3);
            free($3);
        }
;

%%

void yyerror(const char *msg) {
    fprintf(stderr, "Error sintáctico: %s\n", msg);
}

static int asignar_variable(const char *nombre, double valor)
{
    //Recuperamos la tabla de simbolos
    hash_table_t *tabla = obtener_tabla_lexico();
    simbolo_t *simbolo;

    if (!tabla) {
        yyerror("tabla de simbolos no disponible");
        return 0;
    }

    //Asignamos la variable si es realmente una variable
    simbolo = obtener(tabla, (char *)nombre);
    if (simbolo && simbolo->token != ID) {
        yyerror("no se puede reasignar una constante o palabra reservada");
        return 0;
    }

    actualizar(tabla, (char *)nombre, valor);
    return 1;
}