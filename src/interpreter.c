#include <string.h>

#include <cstructsv2/structs/hashmap.h>

#include "interpreter.h"
#include "operators.h"
#include "builtins.h"

#define streq(str1, str2) (strcmp(str1, str2) == 0)


HashMap* scope = NULL;
HashMap* whitelist = NULL;

void* interpret(ANode* head) {
    if (!head) return NULL;

    scope = hashmap(sizeof(char*), sizeof(Value*), comparator_string, hash_string, NULL);
    whitelist = hashmap(sizeof(char*), sizeof(builtin), comparator_string, hash_string, NULL);

    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode* node = *(ANode**)vecat(head->node.program.children, i);
        _interpret_stmt(node, NULL);
    }

    return NULL;
}

void _interpret_stmt(ANode* node, void* graph) {
    switch (node->type)
    {
    case N_ASSIGN:
        _interpret_assign(node->node.assign.name, node->node.assign.value, graph);
        break;
    
    default:
        break;
    }
}

void _interpret_assign(ANode* field, ANode* expr, void* graph) {
    char* var = _interpret_field(field);
    Value* value = _interpret_expr(expr);

    mapput(scope, &var, &value);
}

char* _interpret_field(ANode* field) {
    return _interpret_ident(field->node.dot.value);
}

Value* _interpret_expr(ANode* expr) {
    switch (expr->type)
    {
    case N_BINOP:
        return _interpret_binop(expr);
    case N_UNAR:
        return _interpret_unar(expr);
    case N_STR:
        return _interpret_string(expr);
    case N_NUM:
        return _interpret_number(expr);
    case N_IDE:
        return _interpret_ident(expr);
    case N_LIST:
        return _interpret_list(expr);
    case N_CALL:
        return _interpret_call(expr);

    default:
        return NULL;
    }
}

Value* _interpret_binop(ANode* binop) {
    char* op = binop->node.binop.op;
    Value* left = _interpret_expr(binop->node.binop.left);
    Value* right = _interpret_expr(binop->node.binop.right);

    if (streq(op, "+"))
        return operator_plus(left, right);
    else
        return NULL;
}

Value* _interpret_unar(ANode* unar) {
    char* op = unar->node.unar.op;
    Value* term = _interpret_expr(unar->node.unar.term);

    if (streq(op, "-"))
        return NULL;
    else if (streq(op, "not"))
        return NULL;
    else
        return NULL;
}

Value* _interpret_string(ANode* string) {
    Value* val = malloc(sizeof(Value));
    val->type = V_STRING;
    val->data.str = string->node.string.value;

    return val;
}

Value* _interpret_number(ANode* number) {
    Value* val = malloc(sizeof(Value));
    val->type = V_NUMBER;
    val->data.num = number->node.number.value; 

    return val;
}

Value* _interpret_ident(ANode* ident) {
    char* var_name = ident->node.ident.value;
    Value* value = NULL;

    if (mapget(scope, &var_name, &value) == -1)
        return NULL;
    else
        return value;
}

Value* _interpret_list(ANode* list) {
    Vector* elements = vector(sizeof(Value*), NULL, NULL);

    for (size_t i = 0; i < vecsize(list->node.list.elements); i++) {
        ANode** el = vecat(list->node.list.elements, i);
        Value* el_val = _interpret_expr(*el);
        vecpush(elements, &el_val);
    }

    Value* val = malloc(sizeof(Value));
    val->type = V_LIST;
    val->data.list = elements;

    return val;
}

Value* _interpret_call(ANode* call) {
    char* call_name = _interpret_ident(call->node.call.ident);

    builtin fun = NULL;
    if (mapget(whitelist, &call_name, &fun) == -1)
        return NULL;

    Vector* args = vector(sizeof(Arg*), NULL, NULL);

    for (size_t i = 0; i < vecsize(call->node.call.args); i++) {
        ANode* arg = *(ANode**)vecat(call->node.call.args, i);

        Arg* new_arg = malloc(sizeof(Arg));
        new_arg->field = _interpret_field(arg->node.assign.name);
        new_arg->value = _interpret_expr(arg->node.assign.value);

        vecpush(args, &new_arg);
    }
    
    return fun(args);
}