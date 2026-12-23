#ifndef ERRORES_H
#define ERRORES_H

void inicializarErrores();           // Inicializa el subsistema de errores
void errorFichero();                 // Error al abrir el fichero fuente (fatal)
void errorLexemaLargo();             // Error por lexema demasiado largo (fatal)
void errorLexico(int linea, char c); // Error lexico con caracter inesperado (fatal)
void errorDesbordamiento(int linea, char *parcial); // Error recuperable: lexema desborda buffer

#endif