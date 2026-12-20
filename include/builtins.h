#ifndef BUILTINS_H
#define BUILTINS_H

#include <cstructsv2/structs/vector.h>
#include "value.h"

typedef struct _arg {
    Vector* field;
    Value value;
} Arg;

typedef Value (*builtin)(Vector* args);

Value exe_helper(Vector* args);


#endif