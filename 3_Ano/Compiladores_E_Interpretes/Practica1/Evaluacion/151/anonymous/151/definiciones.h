//
// Fichero de definiciones para el analizador lexico de D
//

#ifndef DEFINICIONES_H
#define DEFINICIONES_H

// Estructura Lexema: par (componente lexico, texto)
typedef struct {
    char *lexema;
    int identificador;
} Lexema;

// Keywords de D (regression.d)
#define IMPORT 300
#define DOUBLE 301
#define VOID 302
#define RETURN 303
#define WHILE 304
#define FOREACH 305
#define CAST 306
#define INT 307

// Tipos de token
#define IDENTIFICADOR 400
#define ENTERO 401
#define FLOTANTE 402
#define CADENA 403

// Operadores multi-caracter
#define OP_INCREMENTO 500  // ++
#define OP_SUMA_IGUAL 501  // +=
#define OP_IGUAL 502       // ==

#endif // DEFINICIONES_H
