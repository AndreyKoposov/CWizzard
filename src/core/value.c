#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>

#include "value.h"
#include "builtins.h"
#include "ast.h"


void _value_print(Value value) {
    if (value.type == V_NUMBER)
        printf("%d", value.data.num);
    if (value.type == V_STRING)
        printf("%s", value.data.str);
    if (value.type == V_ERROR)
        printf("%s", value.data.error.msg);
    if (value.type == V_LIST) {
        printf("[");
        for (size_t i = 0; i < vecsize(value.data.list); i++) {
            Value* val = vecat(value.data.list, i);
            _value_print(*val);
            if (i != vecsize(value.data.list)-1)
                printf(", ");
        }
        printf("]");
    }
    if (value.type == V_TARGET) {
        printf("%s", value.data.target->name);
    }
}

Value _value_create_error(char* msg, size_t row, size_t col) {
    Value error = {0};
    error.type = V_ERROR;
    error.data.error.msg = msg;
    error.data.error.row = row;
    error.data.error.col = col;

    return error;
}

Value _value_create_target(Vector* args) {
    Value res = {0};
    res.type = V_TARGET;

    Target* node = malloc(sizeof(Target));

    for (size_t i = 0; i < vecsize(args); i++) {
        Arg arg = *(Arg*)vecat(args, i);
        ANode* arg_name = *(ANode**)vecat(arg.field, 0);

        if (strcmp(arg_name->node.ident.value, "name") == 0) {
            node->name = strdup(arg.value.data.str);
        }
    }

    res.data.target = node;

    return res;
}

void _value_set_target(Target* target, Vector* fields, Value val) {
    ANode* name_node = *(ANode**)vecat(fields, 1);
    char* name = name_node->node.ident.value;

    if (strcmp(name, "name") == 0) {
        free(target->name);
        target->name = val.data.str;
    }
}

void _value_free(Value value) {
    if (value.type == V_STRING)
        free(value.data.str);
    else if (value.type == V_LIST) {
        for (size_t i = 0; i < vecsize(value.data.list); i++) {
            Value* val = vecat(value.data.list, i);
            _value_free(*val);
        }
        vecdes(value.data.list);
    }
    else
        return;
}

Value _value_deepcopy(Value value) {
    if (value.type == V_STRING)
        value.data.str = strdup(value.data.str);
    else if (value.type == V_LIST) {
        Vector* new_list = vector(sizeof(Value), NULL, NULL);

        for (size_t i = 0; i < vecsize(value.data.list); i++) {
            Value val = *(Value*)vecat(value.data.list, i);
            val = _value_deepcopy(val);
            vecpush(new_list, &val);
        }

        Value copy = {0};
        copy.type = V_LIST;
        copy.data.list = new_list;

        return copy;
    }

    return value;
}