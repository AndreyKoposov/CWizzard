#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <cstructsv2/structs/hashmap.h>

#include "ast.h"
#include "value.h"


void _interpret_assign(char* name, Value* val, ValueType type);
void _interpret_stmt(ANode* node, void* graph);
void* interpret(ANode* head);


#endif