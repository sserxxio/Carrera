
#ifndef SISTEMADEENTRADA_H
#define SISTEMADEENTRADA_H

char siguienteCaracter();
void ignorarCaracteres();
void avanzarInicio();
void retrocederCaracter();
char *recuperarLexema();
void inicializarSistemaDeEntrada(const char* nombreFichero);
void cerrarSistemaDeEntrada();

#endif //SISTEMADEENTRADA_H
