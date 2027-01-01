#include <stdbool.h>
#include <cstructsv2/structs/vector.h>
#include <string.h>
#include <stdio.h>

#include "validator.h"
#include "printer.h"


typedef enum node_color {
    WHITE, GRAY, BLACK
} NodeColor;

char* colors;
Vector* stack;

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

bool _has_no_cycle(Graph* graph) {
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* v = *(Target**)vecat(graph->nodes, i);
        if (!_dfs(v)) {
            return false;
        }
    }

    return true;
}

bool _not_null(Graph* graph) {
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* v = *(Target**)vecat(graph->nodes, i);
        if (v == NULL) {
            printer_validation_error("Invalid target");
            return false;
        }
    }
    return true;
}

bool _has_duplicates(Graph* graph) {
    Vector* names = vector(sizeof(char*), comparator_string, NULL);

    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* v = *(Target**)vecat(graph->nodes, i);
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

bool _has_invalid_nodes(Graph* graph) {
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* t = *(Target**)vecat(graph->nodes, i);
        
        if (!t->build) return true;
        if (!t->name) return true;
        if (vecsize(t->sources) == 0) return true;
    }

    return false;
}

int validate(Graph* graph) {
    int status = 0;

    colors = malloc(vecsize(graph->nodes));
    if (!colors) exit(1);
    memset(colors, 0, vecsize(graph->nodes));

    stack = vector(sizeof(Target*), NULL, NULL);

    if (_not_null(graph) &&
        _has_no_cycle(graph) &&
        !_has_duplicates(graph) &&
        !_has_invalid_nodes(graph)) 
        status = 0;
    else
        status = -1;

    free(colors);
    vecdes(stack);

    return status;
}