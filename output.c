#include "output.h"
#include <math.h>
#include <stdlib.h>

static 
edge_t *get_edge( const graph_t *g, const int from, const int to ) {
	vertex_t v = g->vertices[from];
	for( int i= 0; i < v.n_edges; i++ )
		if( v.edges[i]->to == to || v.edges[i]->from == to )
			return v.edges[i];
  return NULL;
}

int output_paths(FILE *fp, const graph_t *g, const int start, const int target,
                 const paths_t *p )
{
    edge_t **path = allocate(g->n_vertices, sizeof(edge_t *));
    for (int v = 0; v < g->n_vertices; v++) {
        if (v == start || (target != -1 && v != target))
            continue;
        fprintf(fp, "%s %s ", g->vertices[start].name, g->vertices[v].name);
        if (isinf(p->dst[v])) {
            fprintf(fp, "INF\n");
            continue;
        }
        fprintf(fp, "%.17g", p->dst[v]);
        int n = 0;
        for (int u = v; u != start; ) {
            edge_t *e = get_edge( g, p->prv[u], u );
						if( e == NULL ) {
							fprintf( stderr, "Path from %s to %s contains non-existing connection %s-%s!", g->vertices[start].name, g->vertices[target].name, g->vertices[p->prv[u]].name, g->vertices[u].name );
						}
            path[n++] = e;
            u = e->from == u ? e->to : e->from;
        }
        while (n > 0)
            fprintf(fp, " %s", path[--n]->name);
        fputc('\n', fp);
    }
    free(path);
    return fflush(fp) == EOF || ferror(fp) ? 5 : 0;
}
