#ifndef OPERATORS_H
#define OPERATORS_H

#include <stdlib.h>

#include "value.h"


Value* operator_plus(Value* left, Value* right) {
    if (left->type != right->type) 
        return NULL;

    Value* res = (Value*)malloc(sizeof(Value));

    if (left->type == V_NUMBER)
        res->data.num = left->data.num + right->data.num;
    if (left->type == V_STRING) {
        
    }

    return res;
}


#endif