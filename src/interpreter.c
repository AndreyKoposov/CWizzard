#define _POSIX_C_SOURCE 200809L

#include <string.h>
#include <stdio.h>

#include <cstructsv2/structs/vector.h>

#include "interpreter.h"
#include "operators.h"
#include "builtins.h"
#include "graph.h"

#define streq(str1, str2) (strcmp(str1, str2) == 0)


Vector* scope = NULL;
Vector* whitelist = NULL;
Vector* graph = NULL;

void _interpret_stmt(ANode* node);
void _interpret_assign(ANode* field, ANode* expr);
Vector* _interpret_field(ANode* field);
Value _interpret_expr(ANode* expr);
Value _interpret_binop(ANode* binop);
Value _interpret_unar(ANode* unar);
Value _interpret_string(ANode* string);
Value _interpret_number(ANode* number);
Value _interpret_ident(ANode* ident);
Value _interpret_list(ANode* list);
Value _interpret_call(ANode* call);


void _scope_set(char* name, Value val) {
    printf("\n%s = ", name);
    _value_print(val);
    printf("\n");

    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        if (streq(var.name, name)) {
            var.value = val;
            return;
        }
    }

    Var var = {0};
    var.name = strdup(name);
    var.value = val;
    vecpush(scope, &var);
}

Value _scope_get(char* name) {
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        if (streq(var.name, name))
            return var.value;
    }

    return _value_error("Unknown variable");
}

Value _whitelist_call(char* name, Vector* args) {
    for (size_t i = 0; i < vecsize(whitelist); i++) {
        Helper helper = *(Helper*)vecat(whitelist, i);
        if (streq(helper.name, name))
            return helper.fun(args);
    }

    return _value_error("Unknown function");
}

Vector* interpret(ANode* head) {
    if (!head) return NULL;

    scope = vector(sizeof(Var), NULL, NULL);
    whitelist = vector(sizeof(Helper), NULL, NULL);
    graph = vector(sizeof(Target), NULL, NULL);

    Helper helper = {0};
    helper.name = "exe";
    helper.fun = exe_helper;

    vecpush(whitelist, &helper);

    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode* node = *(ANode**)vecat(head->node.program.children, i);
        _interpret_stmt(node);
    }

    // free
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        free(var.name);
        _value_free(var.value);
    }
    for (size_t i = 0; i < vecsize(whitelist); i++) {
        Helper helper = *(Helper*)vecat(whitelist, i);
        // free(helper.name);
    }

    vecdes(scope);
    vecdes(whitelist);

    return graph;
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

    char* name = *(char**)vecat(idents, 0);
    _scope_set(name, value);

    vecdes(idents);
}

Vector* _interpret_field(ANode* field) {
    Vector* idents = vector(sizeof(char*), NULL, NULL);

    ANode* first = *(ANode**)vecat(field->node.dot.fields, 0); 
    vecpush(idents, &first->node.ident.value);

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

    return _value_error("Error");
}

Value _interpret_binop(ANode* binop) {
    char* op = binop->node.binop.op;
    Value left = _interpret_expr(binop->node.binop.left);
    Value right = _interpret_expr(binop->node.binop.right);

    if (streq(op, "+"))
        return operator_plus(left, right);
    else
        return _value_error("Unkown operator");
}

Value _interpret_unar(ANode* unar) {
    char* op = unar->node.unar.op;
    Value term = _interpret_expr(unar->node.unar.term);

    if (streq(op, "-"))
        return operator_neg(term);
    else if (streq(op, "not"))
        return operator_not(term);
    else
        return _value_error("Unknown operator");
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
    return _scope_get(var_name);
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

    Vector* args = vector(sizeof(Arg), NULL, NULL);

    for (size_t i = 0; i < vecsize(call->node.call.args); i++) {
        ANode* arg = *(ANode**)vecat(call->node.call.args, i);

        Arg new_arg = {0};
        new_arg.field = _interpret_field(arg->node.assign.name);
        new_arg.value = _interpret_expr(arg->node.assign.value);

        vecpush(args, &new_arg);
    }
    
    Value res = _whitelist_call(call_name, args);
    if (res.type == V_TARGET)
        vecpush(graph, res.data.target);

    for (size_t i = 0; i < vecsize(args); i++) {
        Arg arg = *(Arg*)vecat(args, i);
        vecdes(arg.field);
        _value_free(arg.value);
    }
    vecdes(args);
    
    return res;
}