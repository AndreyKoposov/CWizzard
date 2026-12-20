#include <stdio.h>

#include "value.h"


void _value_print(Value value) {
    if (value.type == V_NUMBER)
        printf("%d", value.data.num);
    if (value.type == V_STRING)
        printf("%s", value.data.str);
    if (value.type == V_ERROR)
        printf("%s", value.data.error);
    if (value.type == V_LIST) {
        printf("[");
        for (size_t i = 0; i < vecsize(value.data.list); i++) {
            Value* val = vecat(value.data.list, i);
            _value_print(*val);
            printf(", ");
        }
        printf("]");
    }
}

Value _value_error(char* msg) {
    Value error = {0};
    error.type = V_ERROR;
    error.data.error = msg;

    return error;
}

void _value_free(Value value) {
    if (value.type == V_ERROR)
        free(value.data.error);
    else if (value.type == V_STRING)
        free(value.data.str);
    else if (value.type == V_LIST) {
        for (size_t i = 0; i < vecsize(value.data.list); i++) {
            Value* val = vecat(value.data.list, i);
            _value_free(*val);
        }
        vecdes(value.data.list);
    }
}