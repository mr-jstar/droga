#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

typedef struct {
	int *prv;
	double *dst;
	int size;
} paths_t;

paths_t* dijkstra( graph_t *g, int src );

#endif
