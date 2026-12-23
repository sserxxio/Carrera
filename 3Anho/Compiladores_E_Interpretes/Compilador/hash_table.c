#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hash_table.h"
#include "definiciones.h"

/*
    Esta tabla hash fue basada en un principio en este hash set por "The Algorithms": 
    https://github.com/TheAlgorithms/C/blob/master/data_structures/hash_set

    Aunque fue modificada en gran medida para hacerla viable para esta practica
*/

hash_table_t *init_table(){

    //Reservamos memoria y comprobamos
    hash_table_t *table = malloc(sizeof(hash_table_t));
    if(!table) return NULL;

    table->capacity = DEFAULT_CAPACITY;
    table->size = 0;    
    table->buckets = calloc(table->capacity, sizeof(hash_node_t *));
    if(!table->buckets){
        free(table);
        return NULL;
    }

    return table;
}


int resize(hash_table_t *table)
{
    //Guardamos los datos de la tabla anterior
    int old_capacity = table->capacity;
    hash_node_t **old_buckets = table->buckets;

    //Duplicamos el tamaño de la tabla y volvemos a realocar memoria
    table->capacity *= 2;

    hash_node_t **new_buckets = calloc(table->capacity, sizeof(hash_node_t *));
    
    if (new_buckets == NULL){
        exit(1);
    }

    table->buckets = new_buckets;

    //Volvemos a colocar todos los nodos
    for (int i = 0; i < old_capacity; i++)
    {
        hash_node_t *node = old_buckets[i];

        //Recorremos los nodos del mismo hueco (en la tabla de antes)
        while (node)
        {
            hash_node_t *next = node->next;

            long long h = hash_string(node->key);
            int index = h % table->capacity;

            node->next = table->buckets[index];
            table->buckets[index] = node;

            node = next;
        }
    }

    //Liberamos la memoria vieja
    free(old_buckets);
    return 0;
}


simbolo_t* put(hash_table_t *table, char *key){
    
    //Si la tabla esta muy llena, se aumenta su tamaño
    if ((float)table->size / table->capacity >= LOAD_FACTOR) 
    { 
        resize(table);
    }

    //Creamos el par de valores para la tabla
    simbolo_t* value = malloc(sizeof(simbolo_t));
    value->lexema=strdup(key);
    value->token=ID;

    //Calculamos el lugar en la tabla de la cadena
    long long h = hash_string(key);
    int index = h % table->capacity;

    hash_node_t *node = table->buckets[index];

    //Si en el nodo ya hay algo, colision, asi que encadenamos y vemos si el siguiente en la cadena de este 
    //hueco esta libre
    while (node)
    {
        if (strcmp(node->key, key) == 0)
        {
            free(node->value->lexema);
            free(node->value);
            node->value = value;
            return value;
        }

        node = node->next;
    }

    //Creamos un nuevo nodo
    hash_node_t *new_node = malloc(sizeof(hash_node_t));
    new_node->key = strdup(key);
    new_node->value = value;
    new_node->next = table->buckets[index];

    //Introducimos el nodo
    table->buckets[index] = new_node;
    table->size++;
    
    return value;
}

simbolo_t *get(hash_table_t *table, char *key){
    
    //Calculamos el lugar en la tabla de la cadena
    long long h = hash_string(key);
    int index = h % table->capacity;

    hash_node_t *node = table->buckets[index];

    //Revisamos en todos los nodos de la cadena de ese hueco hasta que lo encontramos, si no, devuelve NULL
    while (node)
    {
        if (strcmp(node->key, key) == 0)
        {
            return node->value;
        }

        node = node->next;
    }

    return NULL;
}

void erase(hash_table_t *table, char *key){
    
    //Calculamos el lugar en la tabla de la cadena
    long long h = hash_string(key);
    int index = h % table->capacity;

    hash_node_t *node = table->buckets[index];
    hash_node_t *prev = NULL;

    //Revisamos todas las entradas del hueco
    while (node)
    {
        //Si encontramos la entrada
        if (strcmp(node->key, key) == 0)
        {
            if (prev == NULL)
            {
                //El nodo es el primero del bucket, asi que hacemos el hueco NULL
                table->buckets[index] = node->next;
            }
            else
            {
                //El nodo no es el primero, asi que hacemos el next del previo NULL
                prev->next = node->next;
            }

            //Liberamos memoria
            free(node->value);
            free(node->key);
            free(node);
            table->size--;

            return;
        }

        //Pasamos al siguiente nodo en el hueco
        prev = node;
        node = node->next;
    }
}

long long hash_string(const char *str){
    
    //Calculamos el hash
    long long a = 1;
    long long b = 0;
    const long long MOD = 65521;

    while (*str)
    {
        a = (a + (unsigned char)*str++) % MOD;
        b = (b + a) % MOD;
    }

    return (b << 16) | a;
}

void insertar_reservada(hash_table_t *table, char *lexema, int token)
{
    //Insertamos las reservadas
    simbolo_t *s = malloc(sizeof(simbolo_t));

    s->lexema = strdup(lexema);
    s->token = token;

    if ((float)table->size / table->capacity >= LOAD_FACTOR) 
    { 
        resize(table); 
    }

    //Calculamos el lugar en la tabla de la cadena
    long long h = hash_string(lexema);
    int index = h % table->capacity;

    
    hash_node_t *node = table->buckets[index];

    //Si en el nodo ya hay algo, colision, asi que encadenamos y vemos si el siguiente en la cadena de este 
    //hueco esta libre
    while (node)
    {
        if (strcmp(node->key, lexema) == 0)
        {
            node->value = s;
            return;
        }

        node = node->next;
    }

    //Creamos un nuevo nodo
    hash_node_t *new_node = malloc(sizeof(hash_node_t));
    new_node->key = strdup(lexema);
    new_node->value = s;
    new_node->next = table->buckets[index];

    //Introducimos el nodo
    table->buckets[index] = new_node;
    table->size++;
}


void imprimirTabla(hash_table_t *table)
{
    //Recorremos todos los nodos
    for (int i = 0; i < table->capacity; i++)
    {
        hash_node_t *node = table->buckets[i];

        //Recorremos los nodos del mismo hueco
        while (node)
        {
            simbolo_t* valor = node->value;
            
            printf("<%s, %d>\n", valor->lexema,valor->token);

            node = node->next;
        }
    }
}

void liberarTabla(hash_table_t *table){

    //Recorremos todos los nodos
    for (int i = 0; i < table->capacity; i++)
    {
        hash_node_t *node = table->buckets[i];

        //Recorremos los nodos del mismo hueco y liberamos todos
        while (node)
        {
            hash_node_t *next = node->next;

            free(node->key);
            free(node->value->lexema);
            free(node->value);
            free(node);

            node = next;
        }
    }
        
    free(table->buckets);
    free(table);
}