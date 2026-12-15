#include "graphio.h"
#include "dijkstra.h"
#include "output.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>

static void usage(FILE * fp)
{
    fprintf(fp,
            "Usage: droga [-d|-u] [-v] [-o FILE] graph start [target]\n"
            "  -d directed   -u undirected   -v verbose   -h help\n"
            "  graph may be - for standard input\n");
}

int main(int argc, char **argv)
{
    int directed = 0, undirected = 0, verbose = 0, c;
    const char *out = NULL;
    static const struct option long_options[] = {
        { "directed", no_argument, NULL, 'd' },
        { "undirected", no_argument, NULL, 'u' },
        { "verbose", no_argument, NULL, 'v' },
        { "output", required_argument, NULL, 'o' },
        { "help", no_argument, NULL, 'h' },
        { NULL, 0, NULL, 0 }
    };

    while ((c = getopt_long(argc, argv, "duvo:h",
                            long_options, NULL)) != -1) {
        switch (c) {
        case 'd':
            directed = 1;
            break;
        case 'u':
            undirected = 1;
            break;
        case 'v':
            verbose = 1;
            break;
        case 'o':
            out = optarg;
            break;
        case 'h':
            usage(stdout);
            return 0;
        default:
            usage(stderr);
            return 1;
        }
    }
    if ((directed && undirected) || argc - optind < 2 || argc - optind > 3) {
        usage(stderr);
        return 1;
    }
    FILE *fp =
        strcmp(argv[optind], "-") ? fopen(argv[optind], "r") : stdin;
    if (!fp) {
        perror(argv[optind]);
        return 2;
    }
    graph_t g;
    int status = graph_read(fp, &g, directed);
    if (fp != stdin)
        fclose(fp);
    if (status) {
        fprintf(stderr, "Cannot read graph (error %d)\n", status);
        return status;
    }
    int start = hashmap_get(g.names, argv[optind + 1]);
    int target =
        argc - optind == 3 ? hashmap_get(g.names, argv[optind + 2]) : -1;
    if (start == -1 || (argc - optind == 3 && target == -1)) {
        fprintf(stderr, "Unknown vertex\n");
        graph_free(&g);
        return 4;
    }
    if (verbose)
        fprintf(stderr, "%d vertices, %d edges\n", g.n_vertices,
                g.n_edges);
    paths_t *p = dijkstra(&g, start);
    fp = out ? fopen(out, "w") : stdout;
    if (!fp) {
        perror(out);
        status = 5;
    } else {
        status = output_paths(fp, &g, start, target, p);
        if (fp != stdout && fclose(fp) == EOF)
            status = 5;
        if (status)
            fprintf(stderr, "Output error\n");
    }
    graph_free(&g);
    paths_free(p);
    return status;
}
