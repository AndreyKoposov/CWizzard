#ifndef BUILTINS_H
#define BUILTINS_H

#include <cstructsv2/structs/vector.h>
#include "value.h"

typedef Value (*builtin)(Vector* args);

typedef struct _arg {
    Vector* field;
    Value value;
} Arg;

typedef struct _helper {
    char* name;
    builtin fun;
} Helper;

void init_helpers();
Value call_helper(char* name, Vector* args);
void destroy_helpers();


#endif