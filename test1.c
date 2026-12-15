#include "dijkstra.h"
#include <stdio.h>
#include <stdlib.h>

int main( int argc, char **argv ) {
	edge_t e[] = { {"K1", 0, 1, 1.5}, {"K2", 0, 2, 1.2}, {"K3", 1, 4, 0.8 }, {"K4", 2, 4, 1.3}, {"K5", 2, 3, 0.9}, {"K6", 3, 4, 0.5 } };
	edge_t * s0[] = { e, e+1 };
	edge_t * s1[] = { e, e+2 };
	edge_t * s2[] = { e+1, e+3, e+4 };
	edge_t * s3[] = { e+4, e+5 };
	edge_t * s4[] = { e+2, e+3, e+5 };
	vertex_t v[] = {{ "A", s0, 2 }, { "B", s1, 2 }, {"C", s2, 3 }, {"D", s3, 2} , {"E", s4, 3}};
	graph_t g = { v, 5, NULL, e, 6 };

	paths_t *p = dijkstra( &g, argc > 1 ? atoi(argv[1]) : 0 );

	for( int i= 0; i < p->size; i++ )
		printf( "%d ", p->prv[i] );
	printf( "\n");
	for( int i= 0; i < p->size; i++ )
		printf( "%g ", p->dst[i] );
	printf( "\n");

	return 0;
}

