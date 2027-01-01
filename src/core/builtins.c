#define _DEFAULT_SOURCE

#include <string.h>

#include "builtins.h"
#include "graph.h"
#include "value.h"


Vector* whitelist = NULL;

Value _exe_helper(Graph* graph, Vector* args) {
    Value value = _value_create_target(graph);
    value.data.target->kind = EXE;

    // SETUP
    // build
    value.data.target->build = strdup("build");
    // srcs
    char* src_dir = strdup("example");
    vecpush(value.data.target->sources, &src_dir);
    // includes
    char* header_dir = strdup("include");
    vecpush(value.data.target->includes, &header_dir);
    
    // args
    _value_set_target_args(value.data.target, args);

    return value;
}

void init_helpers() {
    whitelist = vector(sizeof(Helper), NULL, NULL);

    Helper helper = {0};
    helper.name = "exe";
    helper.fun = _exe_helper;

    vecpush(whitelist, &helper);
}

Value call_helper(Graph* graph, char* name, Vector* args) {
    for (size_t i = 0; i < vecsize(whitelist); i++) {
        Helper helper = *(Helper*)vecat(whitelist, i);
        if (strcmp(helper.name, name) == 0)
            return helper.fun(graph, args);
    }

    return _value_create_error("Unknown function", 1, 1);
}

void destroy_helpers() {
    vecdes(whitelist);
}