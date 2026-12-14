#ifndef HASHMAP_H
#define HASHMAP_H

typedef struct hashmap hashmap_t;

hashmap_t *hashmap_create(int capacity);

void hashmap_free(hashmap_t *map);

int hashmap_get(const hashmap_t *map, const char *key);

void hashmap_put(hashmap_t *map, const char *key, int value);

#endif
