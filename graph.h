#ifndef GRAPH_H
#define GRAPH_H

#include "hashmap.h"
#include <stddef.h>
typedef struct {
    char *name;
    int from;
    int to;
    double weight;
} edge_t;

typedef struct {
    char *name;
    edge_t **edges;
    int n_edges;
} vertex_t;

typedef struct {
    vertex_t *vertices;
    int n_vertices;
		hashmap_t *names;
    edge_t *edges;
    int n_edges;
} graph_t;

void graph_free(graph_t *g);
char *copy_string(const char *s);
void *allocate(size_t n, size_t size);
#endif
