#ifndef VALUE_H
#define VALUE_H

#include <cstructsv2/structs/vector.h>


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
        void* target;
        char* error;
    } data;
} Value;


#endif