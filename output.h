#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>
#include "graph.h"
#include "dijkstra.h"

int output_paths(FILE *fp, const graph_t *g, const int start, const int target,
                 const paths_t *p );
#endif
