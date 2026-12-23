#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"
#include "errores.h"

unsigned int hash(const char *key) {
    unsigned long hash = 5381;
    int c;
    while ((c = *key++))
        hash = ((hash << 5) - hash) + c;  // hash * 31 + c
    return hash % HASHMAP_SIZE;
}

HashMap *create_hashmap() {
    HashMap *map = (HashMap *)malloc(sizeof(HashMap));
    if (map) {
        for (int i = 0; i < HASHMAP_SIZE; i++) {
            map->buckets[i] = NULL;
        }
    }
    return map;
}

void hashmap_put(HashMap *map, const char *key, void *value) {
    unsigned int index = hash(key);

    HashNode *newNode = (HashNode *)malloc(sizeof(HashNode));
    if (!newNode) {
        funcionDeError(ERROR_RESERVA_MEMORIA, 0, "No se pudo reservar memoria para el nodo de la tabla hash");
    }

    newNode->key = strdup(key); // Copia la clave porque el lexema original se libera
    newNode->value = value;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

void *hashmap_get(HashMap *map, const char *key) {
    unsigned int index = hash(key);
    HashNode *node = map->buckets[index];

    while (node) {
        if (strcmp(node->key, key) == 0) {
            return node->value;
        }
        node = node->next;
    }
    return NULL;
}

void free_hashmap(HashMap *map) {
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        HashNode *node = map->buckets[i];
        while (node) {
            HashNode *temp = node;
            node = node->next;
            free(temp->key);
            free(temp->value);
            free(temp);
        }
    }
    free(map);
}
