#ifndef GRAPHIO_H
#define GRAPHIO_H

#include <stdio.h>
#include "graph.h"
#include "hashmap.h"

int graph_read(FILE *fp, graph_t *g, hashmap_t **names, int directed);

#endif
