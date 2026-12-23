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
Value _value_create_target(Vector* args);
void _value_set_target(Target* target, ANode* field, Value val);
void _value_free(Value value);
Value _value_deepcopy(Value value);


#endif