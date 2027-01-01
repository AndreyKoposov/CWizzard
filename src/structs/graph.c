#include <stdio.h>
#include <string.h>

#include <cstructsv2/structs/hashmap.h>

#include "graph.h"
#include "value.h"
#include "printer.h"


void _free_tree_str(void* dir, void* ctx) {
    (void)ctx;
    free(*(char**)dir);
}

void graph_print(Graph* graph) {
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* t = *(Target**)vecat(graph->nodes, i);
        printf("\n[%s]:", t->name);

        if (t->deps)
            for (size_t j = 0; j < vecsize(t->deps); j++) {
                Target* dep = *(Target**)vecat(t->deps, j);
                printf(" %s", dep->name);
            }
    }
}

Graph* graph_create() {
    Graph* graph = malloc(sizeof(Graph));
    if (!graph) exit(1);

    graph->nodes = vector(sizeof(Target*), NULL, NULL);
    graph->edges = vector(sizeof(Edge), NULL, NULL);
    graph->dirs = btree(sizeof(char*), comparator_string, NULL);
    graph->id_count = 0;

    return graph;
}

void graph_free(Graph* graph) {
    // nodes
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* t = *(Target**)vecat(graph->nodes, i);

        // name
        if (t->name) free(t->name);
        // build
        if (t->build) free(t->build);
        // deps
        if (t->deps) vecdes(t->deps);
        // sources
        for (size_t j = 0; j < vecsize(t->sources); j++) {
            char* source = *(char**)vecat(t->sources, j);
            free(source);
        }
        if (t->sources) vecdes(t->sources);
        // inputs
        for (size_t j = 0; j < vecsize(t->inputs); j++) {
            char* input = *(char**)vecat(t->inputs, j);
            free(input);
        }
        if (t->inputs) vecdes(t->inputs);
        // outputs
        for (size_t j = 0; j < vecsize(t->outputs); j++) {
            char* output = *(char**)vecat(t->outputs, j);
            free(output);
        }
        if (t->outputs) vecdes(t->outputs);
        // includes
        for (size_t j = 0; j < vecsize(t->includes); j++) {
            char* include = *(char**)vecat(t->includes, j);
            free(include);
        }
        if (t->includes) vecdes(t->includes);
        // cflags
        for (size_t j = 0; j < vecsize(t->cflags); j++) {
            char* cflag = *(char**)vecat(t->cflags, j);
            free(cflag);
        }
        if (t->cflags) vecdes(t->cflags);

        free(t);
    }
    // dirs
    btreefor(graph->dirs, _free_tree_str, NULL);

    vecdes(graph->nodes);
    vecdes(graph->edges);
    btreedes(graph->dirs);

    free(graph);
}

Target* graph_create_target(Graph* graph) {
    Target* target = malloc(sizeof(Target));
    if (!target) exit(1);
    memset(target, 0, sizeof(Target));

    target->id = graph->id_count++;
    target->deps = vector(sizeof(Target*), NULL, NULL);
    target->sources = vector(sizeof(char*), NULL, NULL);
    target->inputs = vector(sizeof(char*), NULL, NULL);
    target->outputs = vector(sizeof(char*), NULL, NULL);
    target->includes = vector(sizeof(char*), NULL, NULL);
    target->cflags = vector(sizeof(char*), NULL, NULL);

    return target;
}