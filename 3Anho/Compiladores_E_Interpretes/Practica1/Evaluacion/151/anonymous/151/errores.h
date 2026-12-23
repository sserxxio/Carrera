
#ifndef ERRORES_H
#define ERRORES_H

// Definición de códigos de error
#define ERROR_ABRIR_ARCHIVO 1
#define ERROR_RESERVA_MEMORIA 2
#define ERROR_LEXEMA_DEMASIADO_GRANDE 3
#define ERROR_PUNTEROS_FUERA_BLOQUES 5
#define ERROR_CONSTRUCCION_LEXEMA 6
#define ERROR_COMENTARIO 7

// Contador de línea del fichero fuente (definido en analizadorLexico.c)
extern int lineaActual;

// Funciones públicas
void funcionDeError(int codigoError, int linea, char *mensaje);

#endif //ERRORES_H
