#define _POSIX_C_SOURCE 200809L

#include <string.h>

#include <cstructsv2/structs/vector.h>

#include "interpreter.h"
#include "operators.h"
#include "builtins.h"

#define streq(str1, str2) (strcmp(str1, str2) == 0)


Vector* scope = NULL;
Vector* whitelist = NULL;

Value _error_value(char* msg) {
    Value error = {0};
    error.type = V_ERROR;
    error.data.error = msg;

    return error;
}

void* interpret(ANode* head) {
    if (!head) return NULL;

    scope = vector(sizeof(Var), NULL, NULL);
    whitelist = vector(sizeof(Helper), NULL, NULL);

    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode* node = *(ANode**)vecat(head->node.program.children, i);
        _interpret_stmt(node);
    }

    vecdes(scope);
    vecdes(whitelist);

    return NULL;
}

void _interpret_stmt(ANode* node) {
    switch (node->type)
    {
    case N_ASSIGN:
        _interpret_assign(node->node.assign.name, node->node.assign.value);
        break;
    
    default:
        break;
    }
}

void _interpret_assign(ANode* field, ANode* expr) {
    Vector* idents = _interpret_field(field);
    Value value = _interpret_expr(expr);

    Var var = {0};
    var.name = *(char**)vecat(idents, 0);
    var.value = value;

    vecpush(scope, &var);

    vecdes(idents);
}

Vector* _interpret_field(ANode* field) {
    Vector* idents = vector(sizeof(char*), NULL, NULL);
    vecpush(idents, &field->node.dot.value->node.string.value);

    ANode* next = field->node.dot.field;
    while (next) {
        vecpush(idents, &next->node.dot.value->node.string.value);
        next = next->node.dot.field;
    }

    return idents;
}

Value _interpret_expr(ANode* expr) {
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
        break;
    }
}

Value _interpret_binop(ANode* binop) {
    char* op = binop->node.binop.op;
    Value left = _interpret_expr(binop->node.binop.left);
    Value right = _interpret_expr(binop->node.binop.right);

    if (streq(op, "+"))
        return operator_plus(left, right);
    else
        return _error_value("Unkown operator");
}

Value _interpret_unar(ANode* unar) {
    char* op = unar->node.unar.op;
    Value term = _interpret_expr(unar->node.unar.term);

    if (streq(op, "-"))
        return operator_neg(term);
    else if (streq(op, "not"))
        return operator_not(term);
    else
        return _error_value("Unknown operator");
}

Value _interpret_string(ANode* string) {
    Value val = {0};
    val.type = V_STRING;
    val.data.str = strdup(string->node.string.value);

    return val;
}

Value _interpret_number(ANode* number) {
    Value val = {0};
    val.type = V_NUMBER;
    val.data.num = number->node.number.value; 

    return val;
}

Value _interpret_ident(ANode* ident) {
    char* var_name = ident->node.ident.value;
    Value value = {0};
    // TODO: scope_get()
    return value;
}

Value _interpret_list(ANode* list) {
    Vector* elements = vector(sizeof(Value), NULL, NULL);

    for (size_t i = 0; i < vecsize(list->node.list.elements); i++) {
        ANode** el = vecat(list->node.list.elements, i);
        Value el_val = _interpret_expr(*el);
        vecpush(elements, &el_val);
    }

    Value val = {0};
    val.type = V_LIST;
    val.data.list = elements;

    return val;
}

Value _interpret_call(ANode* call) {
    char* call_name = call->node.call.ident->node.ident.value;

    builtin fun = NULL;
    // TODO: whitelist_get()

    Vector* args = vector(sizeof(Arg), NULL, NULL);

    for (size_t i = 0; i < vecsize(call->node.call.args); i++) {
        ANode* arg = *(ANode**)vecat(call->node.call.args, i);

        Arg new_arg = {0};
        new_arg.field = _interpret_field(arg->node.assign.name);
        new_arg.value = _interpret_expr(arg->node.assign.value);

        vecpush(args, &new_arg);
    }
    
    return fun(args);
}