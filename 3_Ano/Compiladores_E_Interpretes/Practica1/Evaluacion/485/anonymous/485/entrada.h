#ifndef ENTRADA_H
#define ENTRADA_H

#define TAM_BLOQUE 16 // Tamaño de cada mitad del doble buffer

// Caracter especial que señala desbordamiento de buffer durante un lexema
#define DESBORDAMIENTO '\x01'

void inicializarEntrada(char *nombre); // Abre el archivo y carga la primera mitad del buffer
char siguienteCaracter(); // Devuelve el siguiente caracter del buffer; si se agota, rellena la mitad correspondiente
void devolverCaracter(); // Devuelve el ultimo caracter leido al buffer
void marcarInicio();    // Fija inicio al comienzo de cada nuevo lexema
void invalidarInicio(); // Desactiva la deteccion tras un desbordamiento
void cerrarEntrada(); // Cierra el archivo y libera recursos asociados

#endif