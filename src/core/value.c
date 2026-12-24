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

void _value_set_target(Target* target, ANode* field, Value val) {
    char* name = field->node.ident.value;

    if (strcmp(name, "name") == 0) {
        if (target->name)
            free(target->name);
        target->name = val.data.str;
    }
    else if (strcmp(name, "deps") == 0) {
        if (target->deps)
            vecdes(target->deps);

        target->deps = vector(sizeof(Target**), NULL, NULL);
        for (size_t i = 0; i < vecsize(val.data.list); i++) {
            Value t = *(Value*)vecat(val.data.list, i);
            vecpush(target->deps, &t.data.target);
        }

        _value_free(val);
    }
}

void _value_set_target_args(Target* target, Vector* args) {
    for (size_t i = 0; i < vecsize(args); i++) {
        Arg arg = *(Arg*)vecat(args, i);
        ANode* arg_name = *(ANode**)vecat(arg.field, 0);

        _value_set_target(target, arg_name, _value_deepcopy(arg.value));
    }
}

Value _value_create_target() {
    Value res = {0};
    res.type = V_TARGET;

    Target* target = malloc(sizeof(Target));
    memset(target, 0, sizeof(Target));

    res.data.target = target;

    return res;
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