#include <string.h>

#include "builtins.h"
#include "graph.h"
#include "value.h"


Vector* whitelist = NULL;

Value _exe_helper(Vector* args) {
    Value value = _value_create_target(args);

    // SETUP

    return value;
}

void init_helpers() {
    whitelist = vector(sizeof(Helper), NULL, NULL);

    Helper helper = {0};
    helper.name = "exe";
    helper.fun = _exe_helper;

    vecpush(whitelist, &helper);
}

Value call_helper(char* name, Vector* args) {
    for (size_t i = 0; i < vecsize(whitelist); i++) {
        Helper helper = *(Helper*)vecat(whitelist, i);
        if (strcmp(helper.name, name) == 0)
            return helper.fun(args);
    }

    return _value_create_error("Unknown function", 1, 1);
}

void destroy_helpers() {
    vecdes(whitelist);
}