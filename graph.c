#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *allocate(size_t n, size_t size)
{
    void *p = calloc(n ? n : 1, size);
    if (!p) {
        fprintf(stderr, "Out of memory\n");
        exit(6);
    }
    return p;
}

char *copy_string(const char *s)
{
    char *p = allocate(strlen(s) + 1, 1);
    return strcpy(p, s);
}

void graph_free(graph_t *g)
{
    for (int i = 0; i < g->n_vertices; i++) {
        free(g->vertices[i].name);
        free(g->vertices[i].edges);
    }
    for (int i = 0; i < g->n_edges; i++)
        free(g->edges[i].name);
		free(g->names);
    free(g->vertices);
    free(g->edges);
    *g = (graph_t){0};
}
