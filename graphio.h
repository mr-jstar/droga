#ifndef GRAPHIO_H
#define GRAPHIO_H

#include <stdio.h>
#include "graph.h"

int graph_read(FILE *fp, graph_t *g, int directed);

#endif
