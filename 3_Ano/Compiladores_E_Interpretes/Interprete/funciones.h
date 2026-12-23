#ifndef FUNCIONES_H
#define FUNCIONES_H

//Todas las funciones estan comentadas en el .c
double workplace(hash_table_t* tabla);
double clear(hash_table_t* tabla);
double clean(hash_table_t* tabla);
double quit(hash_table_t* tabla);
double help(hash_table_t* tabla);
double load(hash_table_t* tabla, const char *ruta);
double echot(hash_table_t* tabla);

#endif