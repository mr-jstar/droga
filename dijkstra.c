#include "dijkstra.h"
#include <math.h>
#include <stdlib.h>

typedef struct {
	int *h;
	double *dst;
  int *pos;
	int size;
} pq_t;

void heap_up( pq_t *pq, int v ) {
	int i= pq->pos[v];
	while( i > 0 ) {
		int p= (i-1)/2;
		if( pq->dst[pq->h[p]] <= pq->dst[pq->h[i]] )
			return;
		else {
			int tmp = pq->h[i];
			pq->h[i] = pq->h[p];
			pq->h[p] = tmp;
			pq->pos[pq->h[i]] = i;
			pq->pos[pq->h[p]] = p;
			i = p;
		}
	}
}

void put( pq_t *pq, int v ) {
	pq->h[pq->size++] = v;
	pq->pos[v] = pq->size - 1;
	heap_up( pq, v );
}

void heap_down( pq_t *pq, int i ) {
	int c = 2*i + 1;
	while( c < pq->size ) {
		if( c+1 < pq->size && pq->dst[pq->h[c+1]] < pq->dst[pq->h[c]] )
			c++;
		if( pq->dst[pq->h[i]] <= pq->dst[pq->h[c]] )
			return;
		else {
			int tmp = pq->h[i];
			pq->h[i] = pq->h[c];
			pq->h[c] = tmp;
			pq->pos[pq->h[i]] = i;
			pq->pos[pq->h[c]] = c;
			i = c;
			c = 2*i + 1;
		}
	}
}

int pop( pq_t *pq ) {
	if( pq->size > 0 ) {
		int nearest = pq->h[0];
		pq->h[0] = pq->h[ -- pq->size ];
		heap_down( pq, 0 );
		pq->pos[nearest] = -2;
		return nearest;
	} else {
		return -1;
	}
}

paths_t * dijkstra( graph_t *g, int src ) {
	paths_t *p = allocate( 1, sizeof *p );
	p->prv = allocate( g->n_vertices, sizeof *(p->prv) );
	p->dst = allocate( g->n_vertices, sizeof *(p->dst) );
	p->size = g->n_vertices;

	int *pos = allocate( g->n_vertices, sizeof *pos );
	int *heap = allocate( g->n_vertices, sizeof *heap );
	for( int i= 0; i < g->n_vertices; i++ )
		pos[i] = -1;
	pq_t pq = { heap, p->dst, pos, 0 };

	for( int i= 0; i < g->n_vertices; i++ ) {
		p->prv[i] = -1;
		p->dst[i] = INFINITY;
	}
	p->dst[src] = 0.0;
	put( &pq, src );

	while( pq.size > 0 ) {
		int cur = pop( &pq );
		if( cur < 0 )
			break;
		vertex_t *v = g->vertices + cur;
		for( int e= 0; e < v->n_edges; e++ ) {
			edge_t *edge = v->edges[e];
			int to = edge->to == cur ? edge->from : edge->to;
			if( pq.pos[to] > -2 && p->dst[to] > p->dst[cur] + edge->weight ) {
				p->dst[to] = p->dst[cur] + edge->weight;
				p->prv[to] = cur;
				if( pq.pos[to] == -1 )
					put( &pq, to );
				else
					heap_up( &pq, to );
			}
		}

	}
	free( pos );
	free( heap );
	return p;
}

void paths_free( paths_t *p ) {
	free(p->dst);
	free(p->prv);
	free(p);
}
