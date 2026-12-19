#ifndef INTERPRETER_H
#define INTERPRETER_H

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

void* interpret(ANode* head);


#endif