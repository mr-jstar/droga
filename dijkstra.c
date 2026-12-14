#include "dijkstra.h"
#include <float.h>
#include <stdlib.h>

#define INF DBL_MAX

paths_t * dijkstra( graph_t *g, int src ) {
	paths_t *p = allocate( 1, sizeof *p );
	int *visited = allocate( g->n_vertices, sizeof *visited );
	p->prv = allocate( g->n_vertices, sizeof *(p->prv) );
	p->dst = allocate( g->n_vertices, sizeof *(p->dst) );
	p->size = g->n_vertices;
	for( int i= 0; i < g->n_vertices; i++ ) {
		p->prv[i] = -1;
		p->dst[i] = INF;
	}
	p->dst[src] = 0.0;
	while( 1 ) {
		int cur = 0;
		double min = INF;
		for( int i= 0; i < g->n_vertices; i++ )
			if( !visited[i] && p->dst[i] < min ) {
				cur= i;
				min= p->dst[cur];
			}
		if( min == INF )
			break;
		visited[cur] = 1;
		vertex_t *v = g->vertices + cur;
		for( int e= 0; e < v->n_edges; e++ ) {
			edge_t *edge = v->edges[e];
			int to = edge->to == cur ? edge->from : edge->to;
			if( p->dst[to] > p->dst[cur] + edge->weight ) {
				p->dst[to] = p->dst[cur] + edge->weight;
				p->prv[to] = cur;
			}
		}

	}
	free( visited );
	return p;
}
