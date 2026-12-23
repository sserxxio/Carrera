#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#define DEFAULT_CAPACITY 512
#define LOAD_FACTOR 0.75

typedef struct simbolo
{
    char *lexema;
    int token;
    union {
        double var;
        double (*fnctptr)();
    } dato;
} simbolo_t;

typedef struct hash_node {
    char *key;
    simbolo_t *value;
    struct hash_node *next;
} hash_node_t;

typedef struct {
    hash_node_t **buckets;
    int capacity;
    int size;
} hash_table_t;

//Inicializa la tabla hash
hash_table_t *init_table();

//Introduce una nueva cadena en la tabla hash
//Devuelve el par de cadena-valor
simbolo_t *put(hash_table_t *table, char *key, double value);

//Actualiza una cadena de la tabla hash
//Devuelve el par de cadena-valor
simbolo_t *update(hash_table_t *table, char *key, double valor);

//Devuelve el valor de una cadena en la tabla
//Devuelve NULL si no hay una entrada para esa cadena
simbolo_t *get(hash_table_t *table, char *key);

//Elimina una cadena de la tabla
void erase(hash_table_t *table, char *key);

//Calcula el hash de una cadena
long long hash_string(const char *str);

//Inserta una palabra reservada
//Esta separada de la funcion normal para introducir nosotros su valor en vez de darle uno secuencial
void insertar_reservada_funcion(hash_table_t *table, char *lexema, int token, double (*puntero)());
void insertar_reservada_var(hash_table_t *table, char *lexema, int token, double valor);

//Imprime los identificadores encontrados en la tabla
void imprimirTabla(hash_table_t *table);

//Libera la memoria de toda la tabla
void liberarTabla(hash_table_t *table);

//Borra las variables de la tabla
void limpiarTabla(hash_table_t *table);

#endif