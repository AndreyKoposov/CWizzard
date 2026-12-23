#define _POSIX_C_SOURCE 200809L

#include <string.h>
#include <stdio.h>

#include <cstructsv2/structs/vector.h>

#include "interpreter.h"
#include "operators.h"
#include "builtins.h"
#include "graph.h"
#include "printer.h"

#define streq(str1, str2) (strcmp(str1, str2) == 0)


Vector* scope = NULL;
Vector* graph = NULL;

void _interpret_stmt(ANode* node);
void _interpret_assign(ANode* field, ANode* expr);
void _interpret_if(Vector* yes, Vector* no, ANode* expr);
void _interpret_for(ANode* ident, ANode* expr, Vector* body);
Value _interpret_expr(ANode* expr);
Value _interpret_binop(ANode* binop);
Value _interpret_unar(ANode* unar);
Value _interpret_string(ANode* string);
Value _interpret_number(ANode* number);
Value _interpret_ident(ANode* ident);
Value _interpret_list(ANode* list);
Value _interpret_call(ANode* call);


void _scope_set(Vector* fields, Value val) {
    // extract first field
    ANode* node = *(ANode**)vecat(fields, 0);
    char* name = node->node.ident.value;
    // debug
    printf("\n%s = ", name);
    _value_print(val);
    printf("\n");
    // try find var
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var* var = (Var*)vecat(scope, i);
        if (streq(var->name, name)) {
            if (var->value.type == V_TARGET) {
                _value_set_target(var->value.data.target, fields, val);
            }
            else {
                _value_free(var->value);
                var->value = val;
            }
            return;
        }
    }
    // else, create var
    Var var = {0};
    var.name = strdup(name);
    var.value = val;
    vecpush(scope, &var);

    // Add node to graph
    if (val.type == V_TARGET) {
        vecpush(graph, &val.data.target);
    }
}

Value _scope_get(char* name) {
    // searching for var
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        if (streq(var.name, name))
            return var.value;
    }

    return _value_create_error("Unknown variable", 1, 1);
}

void _free_scope() {
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        free(var.name);
        _value_free(var.value);
    }
    vecdes(scope);
}

void _scope_delete(Vector* fields) {
    // extract first field
    ANode* node = *(ANode**)vecat(fields, 0);
    char* name = node->node.ident.value;

    // searching for var
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        if (streq(var.name, name)) {
            _value_free(var.value);
            free(var.name);
            vecerase(scope, i);
        }
    }
}

Vector* interpret(ANode* head) {
    if (!head) return NULL;
    // Helpers init
    init_helpers();
    // Context
    scope = vector(sizeof(Var), NULL, NULL);
    graph = vector(sizeof(Target), NULL, NULL);
    // Interpretation
    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode* node = *(ANode**)vecat(head->node.program.children, i);
        _interpret_stmt(node);
    }
    // free
    _free_scope();
    destroy_helpers();

    return graph;
}

void _interpret_stmt(ANode* node) {
    switch (node->type)
    {
    case N_ASSIGN:
        _interpret_assign(node->node.assign.name, node->node.assign.value);
        break;
    case N_IF:
        _interpret_if(node->node.if_stmt.body, node->node.if_stmt.else_body, node->node.if_stmt.cond);
        break;
    case N_FOR:
        _interpret_for(node->node.for_stmt.ident, node->node.for_stmt.expr, node->node.for_stmt.body);
        break;
    
    default:
        break;
    }
}

void _interpret_assign(ANode* field, ANode* expr) {
    if (field->type == N_ERROR) {
        printer_error(field->node.error.msg, field->row, field->col);
        return;
    }
    Vector* idents = field->node.dot.fields;

    if (expr->type == N_ERROR) {
        printer_error(expr->node.error.msg, expr->row, expr->col);
        return;
    }
    Value value = _interpret_expr(expr);

    if (value.type == V_ERROR)
        printer_error(value.data.error.msg, value.data.error.row, value.data.error.col);
    else
        _scope_set(idents, value);
}

void _interpret_if(Vector* yes, Vector* no, ANode* expr) {
    Value value = _interpret_expr(expr);

    if (value.data.num > 0) {
        for (size_t i = 0; i < vecsize(yes); i++) {
            ANode* node = *(ANode**)vecat(yes, i);
            _interpret_stmt(node);
        }
    }
    else {
        for (size_t i = 0; i < vecsize(no); i++) {
            ANode* node = *(ANode**)vecat(no, i);
            _interpret_stmt(node);
        }
    }
}

void _interpret_for(ANode* ident, ANode* expr, Vector* body) {
    Value target = _interpret_expr(expr);

    Vector* fields = vector(sizeof(ANode*), NULL ,NULL);
    vecpush(fields, &ident);

    Value i = {0};
    switch (target.type)
    {
    case V_NUMBER:
        i.type = V_NUMBER;
        i.data.num = 0;

        while (i.data.num < target.data.num) {
            _scope_set(fields, i);
            for (size_t s = 0; s < vecsize(body); s++) {
                ANode* node = *(ANode**)vecat(body, s);
                _interpret_stmt(node);
            }
            i.data.num++;
        }

        _scope_delete(fields);
        break;
    case V_STRING:
        // TODO
        break;
    case V_LIST:
        for (size_t el = 0; el < vecsize(target.data.list); el++) {
            i = *(Value*)vecat(target.data.list, el);
            _scope_set(fields, _value_deepcopy(i));
            for (size_t s = 0; s < vecsize(body); s++) {
                ANode* node = *(ANode**)vecat(body, s);
                _interpret_stmt(node);
            }
        }

        _scope_delete(fields);
        break;
    
    default:
        break;
    }
    _value_free(target);
    vecdes(fields);
}

Value _interpret_expr(ANode* expr) {
    if (expr->type == N_ERROR) {
        Value error = {0};
        error.type = V_ERROR;
        error.data.error.msg = expr->node.error.msg;
        error.data.error.row = expr->row;
        error.data.error.col = expr->col;
        return error;
    }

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

    return _value_create_error("Expected expression", expr->row, expr->col);
}

Value _interpret_binop(ANode* binop) {
    char* op = binop->node.binop.op;
    Value left = _interpret_expr(binop->node.binop.left);

    if (left.type == V_ERROR) return left;
    
    // and 
    if (streq(op, "and")) {
        if (left.data.num == 0) {
            Value and_val = {0};
            and_val.type = V_NUMBER;
            and_val.data.num = 0;
            return and_val;
        }
        else {
            Value right = _interpret_expr(binop->node.binop.right);
            if (right.type == V_ERROR) return right;
            Value res = operator_and(left, right);
            if (res.type == V_ERROR) {
                _value_free(right);
                res.data.error.row = binop->row;
                res.data.error.col = binop->col;
            }
            return res;
        }
    }
    // or
    if (streq(op, "or")) {
        if (left.data.num == 1) {
            Value or_val = {0};
            or_val.type = V_NUMBER;
            or_val.data.num = 1;
            return or_val;
        }
        else {
            Value right = _interpret_expr(binop->node.binop.right);
            if (right.type == V_ERROR) return right;
            Value res = operator_or(left, right);
            if (res.type == V_ERROR) {
                _value_free(right);
                res.data.error.row = binop->row;
                res.data.error.col = binop->col;
            }
            return res;
        }
    }
    // other operators
    Value right = _interpret_expr(binop->node.binop.right);
    if (right.type == V_ERROR) return right;
    Value res;

    if (streq(op, "+")) {
        res = operator_plus(left, right);
    }
    else if (streq(op, "-")) {
        res = operator_minus(left, right);
    }
    else if (streq(op, "*")) {
        res = operator_mul(left, right);
    }
    else if (streq(op, "/")) {
        res = operator_divide(left, right);
    }
    else if (streq(op, "==")) {
        res = operator_eq(left, right);
    }
    else if (streq(op, "<")) {
        res = operator_les(left, right);
    }
    else if (streq(op, ">")) {
        res = operator_gre(left, right);
    }
    else if (streq(op, "<=")) {
        res = operator_le(left, right);
    }
    else if (streq(op, ">=")) {
        res = operator_ge(left, right);
    }
    else if (streq(op, "!=")) {
        res = operator_neq(left, right);
    }
    else
        return _value_create_error("Unkown operator", binop->row, binop->col);

    if (res.type == V_ERROR) {
        res.data.error.row = binop->row;
        res.data.error.col = binop->col;
    }

    return res;
}

Value _interpret_unar(ANode* unar) {
    char* op = unar->node.unar.op;
    Value term = _interpret_expr(unar->node.unar.term);

    if (streq(op, "-"))
        return operator_neg(term);
    else if (streq(op, "not"))
        return operator_not(term);
    else
        return _value_create_error("Unknown operator", unar->row, unar->col);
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
    Value res = _scope_get(var_name);

    if (res.type == V_ERROR) {
        res.data.error.row = ident->row;
        res.data.error.col = ident->col;
        return res;
    }
    else 
        return _value_deepcopy(res);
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

Value _interpret_call(ANode* node) {
    char* call_name = node->node.call.ident->node.ident.value;

    Vector* call_args = vector(sizeof(Arg), NULL, NULL);

    for (size_t i = 0; i < vecsize(node->node.call.args); i++) {
        ANode* assign = *(ANode**)vecat(node->node.call.args, i);

        Arg call_arg = {0};
        call_arg.field = assign->node.assign.name->node.dot.fields;
        call_arg.value = _interpret_expr(assign->node.assign.value);
        vecpush(call_args, &call_arg);
    }

    Value res = call_helper(call_name, call_args);

    // free
    for (size_t i = 0; i < vecsize(call_args); i++) {    
        Arg arg = *(Arg*)vecat(call_args, i);
        _value_free(arg.value);
    }
    vecdes(call_args);

    return res;
}