#ifndef GRAPH_H
#define GRAPH_H

#include <cstructsv2/structs/vector.h>
#include <cstructsv2/structs/btree.h>


typedef struct _edge {
    int from;
    int to;
} Edge;

typedef struct _graph {
    Vector* nodes;
    Vector* edges;
    BTree* dirs;
    int id_count;
} Graph;

typedef enum target_kind {
    OBJ, EXE, S_LIB, D_LIB, CMD, TEST
} TKind;

typedef struct Target {
    int id;
    char* name;
    char* build;
    TKind kind;
    Vector* sources;        // char*
    Vector* extra;          // char*
    Vector* includes;       // char*
    Vector* defines;        // char*
    Vector* cflags;         // char*
    Vector* ldflags;        // char*
    Vector* deps;           // Target* (хендлы)
    Vector* order_only;     // Target*
    Vector* run_after;      // Target*
    // Toolchain *tc;
    // ... выведенное: effective_*, inputs, outputs, argv, key, state
    Vector* inputs;
    Vector* outputs;
} Target;

void graph_print(Graph* graph);
Graph* graph_create();
void graph_free(Graph* graph);
Target* graph_create_target(Graph* graph);
int graph_validate(Graph* graph);


#endif