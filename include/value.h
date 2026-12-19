#ifndef VALUE_H
#define VALUE_H


typedef enum _value_type {
    V_NUMBER, V_STRING, V_LIST, V_TARGET
} ValueType;

typedef struct _value {
    ValueType type;
    union data
    {
        char* str;
        int num;
        Vector* list;
        void* target;
    } data;
} Value;


#endif