#include "graphio.h"
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static int vertex_number(graph_t *g, hashmap_t *names, const char *name)
{
    int i = hashmap_get(names, name);
    if (i == -1) {
        i = g->n_vertices++;
        g->vertices[i].name = copy_string(name);
        hashmap_put(names, name, i);
    }
    return i;
}

int graph_read(FILE *fp, graph_t *g, hashmap_t **names, int directed)
{
    char line[4096], extra;
    long m;
    int status = 3;
    *g = (graph_t){0};

    if (!fgets(line, sizeof(line), fp)) {
        status = ferror(fp) ? 2 : 3;
        goto done;
    }
    char *end;
    m = strtol(line, &end, 10);
    if (end == line || m < 0 || m > INT_MAX / 2 ||
        sscanf(end, " %c", &extra) == 1 || (!strchr(line, '\n') && !feof(fp)))
        goto done;

		*names = hashmap_create( 2*(m+1)+1 );
    hashmap_t *edges = hashmap_create( 2*m+1 );  // to check for duplicates in edges' names
    g->edges = allocate(m, sizeof(edge_t));
    g->vertices = allocate(2 * m, sizeof(vertex_t));
    for (int i = 0; i < m; i++) {
        char name[256], from[256], to[256];
        int a, b, c;
        double weight;
        if (!fgets(line, sizeof(line), fp)) {
            status = ferror(fp) ? 2 : 3;
            goto done;
        }
        if ((!strchr(line, '\n') && !feof(fp)) ||
            sscanf(line, "%255s%n %255s%n %255s%n %lf %c",
                   name, &a, from, &b, to, &c, &weight, &extra) != 4 ||
            !isspace((unsigned char)line[a]) ||
            !isspace((unsigned char)line[b]) ||
            !isspace((unsigned char)line[c]) || !isfinite(weight) || weight < 0 ||
            hashmap_get(edges, name) != -1) {
            fprintf(stderr, "Invalid edge record %d\n", i + 1);
            goto done;
        }
        hashmap_put(edges, name, i);
        edge_t *e = &g->edges[g->n_edges++];
        e->name = copy_string(name);
        e->from = vertex_number(g, *names, from);
        e->to = vertex_number(g, *names, to);
        e->weight = weight;
        g->vertices[e->from].n_edges++;
        if (!directed && e->from != e->to)
            g->vertices[e->to].n_edges++;
    }
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (!isspace(c))
            goto done;
    }
    if (ferror(fp)) {
        status = 2;
        goto done;
    }

    /* Allocate adjacency vectors, then fill them. */
    for (int i = 0; i < g->n_vertices; i++) {
        vertex_t *v = &g->vertices[i];
        v->edges = allocate(v->n_edges, sizeof(edge_t *));
        v->n_edges = 0;
    }
    for (int i = 0; i < g->n_edges; i++) {
        edge_t *e = &g->edges[i];
        vertex_t *v = &g->vertices[e->from];
        v->edges[v->n_edges++] = e;
        if (!directed && e->from != e->to) {
            v = &g->vertices[e->to];
            v->edges[v->n_edges++] = e;
        }
    }
    status = 0;
done:
    hashmap_free(edges);
    if (status)
        graph_free(g);
    return status;
}
