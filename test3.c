#include "graphio.h"
#include "output.h"
#include <assert.h>
#include <math.h>
#include <string.h>

static void test_graph(int directed)
{
    FILE *fp = tmpfile();
    assert(fp);
    fputs("6\ne1 A B 4\ne2 A B 2\ne3 B C 0\ne4 C A 9\ne5 D E 1\ne6 A A 0\n", fp);
    rewind(fp);

    graph_t g;
    assert(graph_read(fp, &g, directed) == 0);
    fclose(fp);

    assert(g.n_vertices == 5 && g.n_edges == 6);
    assert(hashmap_get(g.names, "A") == 0 && hashmap_get(g.names, "E") == 4);
    assert(hashmap_get(g.names, "X") == -1);

    paths_t *p = dijkstra(&g, 0);

    assert(isinf(p->dst[3]) && isinf(p->dst[4]));

    assert(p->dst[0] == 0 && p->dst[1] == 2 && p->dst[2] == 2);

		for( int i= 1; i < g.n_vertices; i++ )
			output_paths(stdout, &g, 0, i, p );			

    graph_free(&g);
		paths_free(p);
}

int main()
{
    test_graph(0);
    test_graph(1);
    puts("Tests passed");
    return 0;
}
