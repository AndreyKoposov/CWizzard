#include <stdlib.h>
#include <string.h>

#include "operators.h"


Value* operator_plus(Value* left, Value* right) {
    if (left->type != right->type) 
        return NULL;

    Value* res = (Value*)malloc(sizeof(Value));
    res->type = left->type;

    if (left->type == V_NUMBER)
        res->data.num = left->data.num + right->data.num;
    else if (left->type == V_STRING) {
        size_t len1 = strlen(left->data.str);
        size_t len2 = strlen(right->data.str);

        char* str = (char*)malloc(len1 + len2 + 1);
        
        strcpy(str, left->data.str);
        strcpy(str+len1, right->data.str);

        res->data.str = str;
    }
    else
        return NULL;

    return res;
}