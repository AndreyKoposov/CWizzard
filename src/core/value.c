#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>

#include "value.h"
#include "builtins.h"
#include "ast.h"
#include "printer.h"


void _set_list_of_string_field(Vector* strings, Vector* list, size_t row, size_t col) {
    for (size_t i = 0; i < vecsize(strings); i++) {
        char* s = *(char**)vecat(strings, i);
        free(s);
    }
    veccle(strings);

    for (size_t i = 0; i < vecsize(list); i++) {
        Value v = *(Value*)vecat(list, i);

        if (v.type != V_STRING) {
            printer_syntax_error("Expected string in sources", row, col);
            continue;
        }

        Value copy = _value_deepcopy(v);
        vecpush(strings, &copy.data.str);
    }
}

void _set_list_of_targets_field(Vector* targets, Vector* list, size_t row, size_t col) {
    veccle(targets);

    for (size_t i = 0; i < vecsize(list); i++) {
        Value t = *(Value*)vecat(list, i);

        if (t.type != V_TARGET) {
            printer_syntax_error("Expected target in deps", row, col);
            continue;
        }

        vecpush(targets, &t.data.target);
    }
}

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
        if (val.type != V_STRING) {
            _value_free(val);
            printer_syntax_error("Expected string for field \"name\"", field->row, field->col);
            return;
        }

        if (target->name)
            free(target->name);
        target->name = val.data.str;
    }
    else if (strcmp(name, "build") == 0) {
        if (val.type != V_STRING) {
            _value_free(val);
            printer_syntax_error("Expected string for field \"build\"", field->row, field->col);
            return;
        }

        if (target->build)
            free(target->build);
        target->build = val.data.str;
    }
    else if (strcmp(name, "deps") == 0) {
        if (val.type != V_LIST) {
            _value_free(val);
            printer_syntax_error("Expected list for field \"deps\"", field->row, field->col);
            return;
        }

        _set_list_of_targets_field(target->deps, val.data.list, field->row, field->col);

        _value_free(val);
    }
    else if (strcmp(name, "sources") == 0) {
        if (val.type != V_LIST) {
            _value_free(val);
            printer_syntax_error("Expected list for field \"sources\"", field->row, field->col);
            return;
        }

        _set_list_of_string_field(target->sources, val.data.list, field->row, field->col);

        _value_free(val);
    }
    else if (strcmp(name, "includes") == 0) {
        if (val.type != V_LIST) {
            _value_free(val);
            printer_syntax_error("Expected list for field \"includes\"", field->row, field->col);
            return;
        }

        _set_list_of_string_field(target->includes, val.data.list, field->row, field->col);

        _value_free(val);
    }
    else if (strcmp(name, "cflags") == 0) {
        if (val.type != V_LIST) {
            _value_free(val);
            printer_syntax_error("Expected list for field \"cflags\"", field->row, field->col);
            return;
        }

        _set_list_of_string_field(target->cflags, val.data.list, field->row, field->col);

        _value_free(val);
    }
}

Value _value_get_target(Target* target, ANode* field) {
    char* name = field->node.ident.value;

    Value res = {0};

    if (strcmp(name, "name") == 0) {
        res.type = V_STRING;

        if (!target->name) {
            // return empty string
            char* empty = malloc(sizeof(char));
            if (!empty) exit(1);
            memset(empty, '\0', 1);
            res.data.str = empty;
        }
        else
            res.data.str = strdup(target->name);
    }
    else if (strcmp(name, "deps") == 0) {
        res.type = V_LIST;
        res.data.list = vector(sizeof(Value), NULL, NULL);

        if (target->deps) {
            for (size_t i = 0; i < vecsize(target->deps); i++) {
                Target* t = *(Target**)vecat(target->deps, i);

                Value el = {0};
                el.type = V_TARGET;
                el.data.target = t;

                vecpush(res.data.list, &el);
            }
        }
    }

    return res;
}

void _value_set_target_args(Target* target, Vector* args) {
    for (size_t i = 0; i < vecsize(args); i++) {
        Arg arg = *(Arg*)vecat(args, i);
        ANode* arg_name = *(ANode**)vecat(arg.field, 0);

        _value_set_target(target, arg_name, _value_deepcopy(arg.value));
    }
}

Value _value_create_target(Graph* graph) {
    Value res = {0};
    res.type = V_TARGET;
    res.data.target = graph_create_target(graph);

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