#include "hashmap.h"
#include "graph.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *key;
    int value;
} entry_t;

struct hashmap {
    entry_t *entries;
    size_t size;     // entries used
    size_t capacity;
};

static size_t hashfun(const char *key)
{
    size_t h = 5381;
    while (*key)
        h = 33 * h + (unsigned char)*key++;
    return h;
}

static size_t find(const hashmap_t *map, const char *key)
{
    size_t i = hashfun(key) % map->capacity;
    while (map->entries[i].key && strcmp(map->entries[i].key, key))
        i = (i + 1) % map->capacity;
    return i;
}

hashmap_t *hashmap_create(int capacity)
{
    hashmap_t *map = allocate(1, sizeof(*map));
    map->capacity = capacity < 16 ? 16 : capacity;
    map->entries = allocate(map->capacity, sizeof(entry_t));
    return map;
}

int hashmap_get(const hashmap_t *map, const char *key)
{
    size_t i = find(map, key);
    return map->entries[i].key ? map->entries[i].value : -1;
}

static void grow(hashmap_t *map)
{
    entry_t *old = map->entries;
    size_t n = map->capacity;
    map->capacity *= 2;
    map->entries = allocate(map->capacity, sizeof(entry_t));
    for (size_t i = 0; i < n; i++) {
        if (old[i].key)
            map->entries[find(map, old[i].key)] = old[i];
    }
    free(old);
}

void hashmap_put(hashmap_t *map, const char *key, int value)
{
    if (map->size >= map->capacity / 2)  // kep load factor < 0.5
        grow(map);
    size_t i = find(map, key);
    if (!map->entries[i].key) {
        map->entries[i].key = copy_string(key);
        map->size++;
    }
    map->entries[i].value = value;
}

void hashmap_free(hashmap_t *map)
{
    for (size_t i = 0; i < map->capacity; i++)
        free(map->entries[i].key);
    free(map->entries);
    free(map);
}
