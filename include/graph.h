#ifndef GRAPH_H
#define GRAPH_H

#include <cstructsv2/structs/vector.h>


typedef enum lib_kind {
    LIB_STATIC, LIB_DYNAMIC
} LibKind;

typedef union {
    struct { LibKind lib_kind; char *version; } lib;
    struct { char* framework; } test;
    struct { Vector* argv; char *run; } command;
} NodeSpecific;

typedef enum target_kind {
    OBJECT, EXE, STATIC_LIB, DYNAMIC_LIB
} TKind;

typedef struct Target {
    int id;
    char* name;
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
    NodeSpecific spec;
} Target;

void graph_reset();
void graph_print(Vector* graph);
void graph_free(Vector* graph);
Target* graph_create_target();
int graph_validate(Vector* graph);


#endif