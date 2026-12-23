#include <stdio.h>
#include <stdlib.h>
#include "hash_table.h"
#include "definiciones.h"

void insertar_reservadas(hash_table_t* tabla){
    
    //Todas las palabras reservadas, se insertan solo nas necesarias, se tienen las demas por si acaso en proximas practicas
    /*
    insertar_reservada(tabla, "abstract", ABSTRACT);
    insertar_reservada(tabla, "alias", ALIAS);
    insertar_reservada(tabla, "align", ALIGN);
    insertar_reservada(tabla, "asm", ASM);
    insertar_reservada(tabla, "assert", ASSERT);
    insertar_reservada(tabla, "auto", AUTO);

    insertar_reservada(tabla, "body", BODY);
    insertar_reservada(tabla, "bool", BOOL);
    insertar_reservada(tabla, "break", BREAK);
    insertar_reservada(tabla, "byte", BYTE);

    insertar_reservada(tabla, "case", CASE);
    insertar_reservada(tabla, "cast", CAST);
    insertar_reservada(tabla, "catch", CATCH);
    insertar_reservada(tabla, "cdouble", CDOUBLE);
    insertar_reservada(tabla, "cent", CENT);
    insertar_reservada(tabla, "cfloat", CFLOAT);
    insertar_reservada(tabla, "char", CHAR);
    insertar_reservada(tabla, "class", CLASS);
    insertar_reservada(tabla, "const", CONST);
    insertar_reservada(tabla, "continue", CONTINUE);
    insertar_reservada(tabla, "creal", CREAL);
    

    insertar_reservada(tabla, "dchar", DCHAR);
    insertar_reservada(tabla, "debug", DEBUG);
    insertar_reservada(tabla, "default", DEFAULT);
    insertar_reservada(tabla, "delegate", DELEGATE);
    insertar_reservada(tabla, "delete", DELETE);
    insertar_reservada(tabla, "deprecated", DEPRECATED);
    insertar_reservada(tabla, "do", DO);
    

    insertar_reservada(tabla, "else", ELSE);
    insertar_reservada(tabla, "enum", ENUM);
    insertar_reservada(tabla, "export", EXPORT);
    insertar_reservada(tabla, "extern", EXTERN);

    insertar_reservada(tabla, "false", FALSE);
    insertar_reservada(tabla, "final", FINAL);
    insertar_reservada(tabla, "finally", FINALLY);
    insertar_reservada(tabla, "float", FLOAT);
    insertar_reservada(tabla, "for", FOR);
    
    insertar_reservada(tabla, "foreach_reverse", FOREACH_REVERSE);
    insertar_reservada(tabla, "function", FUNCTION);

    insertar_reservada(tabla, "goto", GOTO);

    insertar_reservada(tabla, "idouble", IDOUBLE);
    insertar_reservada(tabla, "if", IF);
    insertar_reservada(tabla, "ifloat", IFLOAT);
    insertar_reservada(tabla, "immutable", IMMUTABLE);
    
    insertar_reservada(tabla, "in", IN);
    insertar_reservada(tabla, "inout", INOUT);
    
    insertar_reservada(tabla, "interface", INTERFACE);
    insertar_reservada(tabla, "invariant", INVARIANT);
    insertar_reservada(tabla, "ireal", IREAL);
    insertar_reservada(tabla, "is", IS);

    insertar_reservada(tabla, "lazy", LAZY);
    insertar_reservada(tabla, "long", LONG);

    insertar_reservada(tabla, "macro", MACRO);
    insertar_reservada(tabla, "mixin", MIXIN);
    insertar_reservada(tabla, "module", MODULE);

    insertar_reservada(tabla, "new", NEW);
    insertar_reservada(tabla, "nothrow", NOTHROW);
    insertar_reservada(tabla, "null", TOK_NULL);
    insertar_reservada(tabla, "override", OVERRIDE);

    insertar_reservada(tabla, "package", PACKAGE);
    insertar_reservada(tabla, "pragma", PRAGMA);
    insertar_reservada(tabla, "private", PRIVATE);
    insertar_reservada(tabla, "protected", PROTECTED);
    insertar_reservada(tabla, "public", PUBLIC);
    insertar_reservada(tabla, "pure", PURE);

    insertar_reservada(tabla, "real", REAL);
    insertar_reservada(tabla, "ref", REF);
    

    insertar_reservada(tabla, "scope", SCOPE);
    insertar_reservada(tabla, "shared", SHARED);
    insertar_reservada(tabla, "short", SHORT);
    insertar_reservada(tabla, "static", STATIC);
    insertar_reservada(tabla, "struct", STRUCT);
    insertar_reservada(tabla, "super", SUPER);
    insertar_reservada(tabla, "switch", SWITCH);
    insertar_reservada(tabla, "synchronized", SYNCHRONIZED);

    insertar_reservada(tabla, "template", TEMPLATE);
    insertar_reservada(tabla, "this", THIS);
    insertar_reservada(tabla, "throw", THROW);
    insertar_reservada(tabla, "true", TRUE);
    insertar_reservada(tabla, "try", TRY);
    insertar_reservada(tabla, "typeid", TYPEID);
    insertar_reservada(tabla, "typeof", TYPEOF);

    insertar_reservada(tabla, "ubyte", UBYTE);
    insertar_reservada(tabla, "ucent", UCENT);
    insertar_reservada(tabla, "uint", UINT);
    insertar_reservada(tabla, "ulong", ULONG);
    insertar_reservada(tabla, "union", UNION);
    insertar_reservada(tabla, "unittest", UNITTEST);
    insertar_reservada(tabla, "ushort", USHORT);
    insertar_reservada(tabla, "version", VERSION);
    insertar_reservada(tabla, "wchar", WCHAR);
    insertar_reservada(tabla, "with", WITH);
    */

    insertar_reservada(tabla, "foreach", FOREACH);
    insertar_reservada(tabla, "import", IMPORT);
    insertar_reservada(tabla, "double", DOUBLE);
    insertar_reservada(tabla, "int", INT);
    insertar_reservada(tabla, "void", VOID);
    insertar_reservada(tabla, "while", WHILE);
    insertar_reservada(tabla, "return", RETURN);

    insertar_reservada(tabla, "EOF", TOK_EOF);
    insertar_reservada(tabla, "==", IGUAL_IGUAL);
    insertar_reservada(tabla, "+=", IGUAL_SUMA);
    insertar_reservada(tabla, "-=", IGUAL_RESTA);
    insertar_reservada(tabla, "++", SUMA_SUMA);
}

hash_table_t* inicializarT(){
    
    //Inicia la tabla e inserta las palabras reservadas
    hash_table_t* tabla = init_table();
    insertar_reservadas(tabla);

    return tabla;
}

simbolo_t* consultar(hash_table_t* tabla, char* cadena){

    //Pedimos el token a la tabla, si no esta, introducimos el valor y obtenemos el token
    simbolo_t* token = get(tabla, cadena);

    if(token == NULL){
        token = put(tabla,cadena);
    }
    return token;
}

void liberarT(hash_table_t* tabla){

    liberarTabla(tabla);
}