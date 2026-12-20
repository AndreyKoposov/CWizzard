#ifndef VALUE_H
#define VALUE_H

#include <cstructsv2/structs/vector.h>

#include "graph.h"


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
        char* error;
    } data;
} Value;

void _value_print(Value value);
Value _value_error(char* msg);
Value _value_target(Vector* args);
void _value_free(Value value);


#endif