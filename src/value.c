#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>

#include "value.h"
#include "builtins.h"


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
    if (value.type == V_TARGET) {
        printf("%s", value.data.target->name);
    }
}

Value _value_error(char* msg) {
    Value error = {0};
    error.type = V_ERROR;
    error.data.error = msg;

    return error;
}

Value _value_target(Vector* args) {
    Value res = {0};
    res.type = V_TARGET;

    Target* node = malloc(sizeof(Target));

    for (size_t i = 0; i < vecsize(args); i++) {
        Arg arg = *(Arg*)vecat(args, i);
        char* arg_name = *(char**)vecat(arg.field, 0);

        if (strcmp(arg_name, "name") == 0) {
            node->name = strdup(arg.value.data.str);
        }
    }

    res.data.target = node;

    return res;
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
    else if (value.type == V_TARGET) {
        free(value.data.target->name);
        free(value.data.target);
    }
}