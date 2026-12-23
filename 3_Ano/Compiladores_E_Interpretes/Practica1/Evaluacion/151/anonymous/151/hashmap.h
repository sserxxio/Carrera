
#ifndef HASHMAP_H
#define HASHMAP_H

#define HASHMAP_SIZE 127

typedef struct HashNode {
    char *key;
    void *value; // Valor genérico, el usuario debe castear al tipo correcto
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[HASHMAP_SIZE];
} HashMap;

HashMap *create_hashmap();
void hashmap_put(HashMap *map, const char *key, void *value);
void *hashmap_get(HashMap *map, const char *key);
void free_hashmap(HashMap *map);

#endif // HASHMAP_H
