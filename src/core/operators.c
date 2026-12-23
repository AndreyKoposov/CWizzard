#include <stdlib.h>
#include <string.h>

#include "operators.h"


Value operator_plus(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = left.type;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num + right.data.num;
    else if (left.type == V_STRING) {
        size_t len1 = strlen(left.data.str);
        size_t len2 = strlen(right.data.str);

        char* str = (char*)malloc(len1 + len2 + 1);
        
        strcpy(str, left.data.str);
        strcpy(str+len1, right.data.str);

        free(left.data.str);
        free(right.data.str);

        res.data.str = str;
    }
    else if (left.type == V_LIST) {
        Vector* sum = vector(sizeof(Value), NULL, NULL);

        for (size_t i = 0; i < vecsize(left.data.list); i++) {
            Value val = *(Value*)vecat(left.data.list, i);
            vecpush(sum, &val);
        }

        for (size_t i = 0; i < vecsize(right.data.list); i++) {
            Value val = *(Value*)vecat(right.data.list, i);
            vecpush(sum, &val);
        }

        vecdes(left.data.list);
        vecdes(right.data.list);

        res.data.list = sum;
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_minus(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = left.type;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num - right.data.num;
    else 
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_mul(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = left.type;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num * right.data.num;
    else 
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_divide(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = left.type;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num / right.data.num;
    else if (left.type == V_STRING) {
        size_t len1 = strlen(left.data.str);
        size_t len2 = strlen(right.data.str);

        char* str = (char*)malloc(len1 + len2 + 2);
        
        strcpy(str, left.data.str);
        strcpy(str+len1, "/");
        strcpy(str+len1+1, right.data.str);

        free(left.data.str);
        free(right.data.str);

        res.data.str = str;
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_eq(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num == right.data.num;
    else if (left.type == V_STRING) {
        res.data.num = strcmp(left.data.str, right.data.str) == 0;

        free(left.data.str);
        free(right.data.str);
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_les(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num < right.data.num;
    else if (left.type == V_STRING) {
        res.data.num = strcmp(left.data.str, right.data.str) == -1;

        free(left.data.str);
        free(right.data.str);
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_gre(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num > right.data.num;
    else if (left.type == V_STRING) {
        res.data.num = strcmp(left.data.str, right.data.str) == 1;

        free(left.data.str);
        free(right.data.str);
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_le(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num <= right.data.num;
    else if (left.type == V_STRING) {
        res.data.num = strcmp(left.data.str, right.data.str) != 1;

        free(left.data.str);
        free(right.data.str);
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_ge(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num >= right.data.num;
    else if (left.type == V_STRING) {
        res.data.num = strcmp(left.data.str, right.data.str) != -1;

        free(left.data.str);
        free(right.data.str);
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_neq(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num != right.data.num;
    else if (left.type == V_STRING) {
        res.data.num = strcmp(left.data.str, right.data.str) != 0;

        free(left.data.str);
        free(right.data.str);
    }
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_and(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num && right.data.num;
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_or(Value left, Value right) {
    if (left.type != right.type) 
        return _value_create_error("Different types", 1, 1);

    Value res = {0};
    res.type = V_NUMBER;

    if (left.type == V_NUMBER)
        res.data.num = left.data.num || right.data.num;
    else
        return _value_create_error("Unexpected type", 1, 1);

    return res;
}

Value operator_neg(Value term) {
    if (term.type != V_NUMBER)
        return term;

    Value res = {0};
    res.type = term.type;
    res.data.num = -term.data.num;

    return res;
}

Value operator_not(Value term) {
    if (term.type != V_NUMBER)
        return term;

    Value res = {0};
    res.type = term.type;
    res.data.num = term.data.num == 0 ? 1 : 0;

    return res;
}