#include <stdio.h>

#include "graph.h"
#include "value.h"


void graph_print(Vector* graph) {
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        printf("\n[%s]:", t->name);

        if (t->deps)
            for (size_t j = 0; j < vecsize(t->deps); j++) {
                Target* dep = *(Target**)vecat(t->deps, j);
                printf(" %s", dep->name);
            }
    }
}