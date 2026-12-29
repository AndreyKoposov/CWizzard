#include <stdio.h>
#include <string.h>

#include <cstructsv2/structs/hashmap.h>

#include "graph.h"
#include "value.h"
#include "printer.h"


typedef enum node_color {
    WHITE, GRAY, BLACK
} NodeColor;

typedef struct colored_node {
    Target* t;
    NodeColor c;
    Vector* deps;
} ColoredNode;

char* colors;
Vector* stack;
int node_counter = 0;

void graph_reset() {
    node_counter = 0;
}

void _print_cycle(Target* end) {
    size_t max_len = 32*(vecsize(stack)+1) + 1;
    char* buffer = malloc(max_len);
    if (!buffer) exit(1);

    int total = 0;
    total += snprintf(buffer+total, max_len-total, "Cycle detected: ");
    for (size_t i = 0; i < vecsize(stack); i++) {
        Target* v = *(Target**)vecat(stack, i);
        if (i == 0)
            total += snprintf(buffer+total, max_len-total, "%s", v->name);
        else
            total += snprintf(buffer+total, max_len-total, " --> %s", v->name);
    }
    snprintf(buffer+total, max_len-total, " --> %s", end->name);

    printer_validation_error(buffer);

    free(buffer);
}

bool _dfs(Target* v) {
    colors[v->id] = GRAY;
    vecpush(stack, &v);

    for (size_t i = 0; i < vecsize(v->deps); i++) {
        Target* u = *(Target**)vecat(v->deps, i);

        if (colors[u->id] == GRAY) {
            _print_cycle(u);
            return false;
        }
        if (colors[u->id] == WHITE) {
            if (!_dfs(u)) return false;
        }
    }

    vecpop(stack, NULL);
    colors[v->id] = BLACK;

    return true;
}

bool _has_no_cycle(Vector* graph) {
    colors = malloc(vecsize(graph));
    if (!colors) exit(1);
    memset(colors, 0, vecsize(graph));

    stack = vector(sizeof(Target*), NULL, NULL);

    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* v = *(Target**)vecat(graph, i);
        if (!_dfs(v)) {
            return false;
        }
    }

    return true;
}

bool _not_null(Vector* graph) {
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* v = *(Target**)vecat(graph, i);
        if (v == NULL) {
            printer_validation_error("Invalid target");
            return false;
        }
    }
    return true;
}

bool _has_duplicates(Vector* graph) {
    Vector* names = vector(sizeof(char*), comparator_string, NULL);

    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* v = *(Target**)vecat(graph, i);
        vecpush(names, &v->name);
    }

    vecsort(names);
    
    char* prev = NULL;
    for (size_t i = 0; i < vecsize(names); i++) {
        char* next = *(char**)vecat(names, i);
        if (prev && strcmp(prev, next) == 0) {
            vecdes(names);
            return true;
        }
        prev = next;
    }
    vecdes(names);
    return false;
}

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

        // name
        if (t->name) free(t->name);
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
    vecdes(graph);
}

Target* graph_create_target() {
    Target* target = malloc(sizeof(Target));
    if (!target) exit(1);
    memset(target, 0, sizeof(Target));

    target->id = node_counter++;
    target->deps = vector(sizeof(Target*), NULL, NULL);
    target->sources = vector(sizeof(char*), NULL, NULL);
    target->inputs = vector(sizeof(char*), NULL, NULL);
    target->outputs = vector(sizeof(char*), NULL, NULL);
    target->includes = vector(sizeof(char*), NULL, NULL);
    target->cflags = vector(sizeof(char*), NULL, NULL);

    return target;
}

int graph_validate(Vector* graph) {
    int status = 0;

    if (_not_null(graph) &&
        _has_no_cycle(graph) &&
        !_has_duplicates(graph)) 
        status = 0;
    else
        status = -1;

    free(colors);
    vecdes(stack);

    return status;
}