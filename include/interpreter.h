#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <cstructsv2/structs/vector.h>

#include "ast.h"
#include "value.h"
#include "builtins.h"


typedef struct _var {
    char* name;
    Value value;
} Var;

typedef struct _helper {
    char* name;
    builtin fun;
} Helper;

Vector* interpret(ANode* head);


#endif