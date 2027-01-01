#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <cstructsv2/structs/vector.h>

#include "ast.h"
#include "value.h"


typedef struct _var {
    char* name;
    Value value;
} Var;

Graph* interpret(ANode* head, Vector* env);


#endif