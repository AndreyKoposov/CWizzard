#ifndef VALUE_H
#define VALUE_H

#include <cstructsv2/structs/vector.h>

#include "graph.h"
#include "ast.h"


typedef enum _value_type {
    V_NUMBER, V_STRING, V_LIST, V_TARGET, V_ERROR
} ValueType;

typedef struct _value {
    ValueType type;
    union data
    {
        char* str;
        int num;
        Vector* list;
        Target* target;
        struct { char* msg; size_t row; size_t col; } error;
    } data;
} Value;

void _value_print(Value value);
Value _value_create_error(char* msg, size_t row, size_t col);
void _value_set_target_args(Target* target, Vector* args);
Value _value_create_target(Graph* graph);
void _value_set_target(Target* target, ANode* field, Value val);
Value _value_get_target(Target* target, ANode* field);
void _value_free(Value value);
Value _value_deepcopy(Value value);


#endif