#include <stdio.h>
#include <string.h>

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

void graph_free(Vector* graph) {
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);

        if (t->name) free(t->name);
        if (t->deps) vecdes(t->deps);

        free(t);
    }
    vecdes(graph);
}

Target* graph_create_target() {
    Target* target = malloc(sizeof(Target));
    if (!target) exit(1);
    memset(target, 0, sizeof(Target));

    target->deps = vector(sizeof(Target*), NULL, NULL);

    return target;
}