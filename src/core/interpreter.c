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
Graph* graph = NULL;
bool success = true;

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
Value _interpret_field(ANode* field);

void _raise_error(char* msg, size_t row, size_t col) {
    success = false;
    printer_syntax_error(msg, row, col);
}

bool _graph_contains(Target* target) {
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        Target* t = *(Target**)vecat(graph->nodes, i);
        if (t == target)
            return true;
    }
    return false;
}

void _scope_set(Vector* fields, Value val) {
    // extract first field
    ANode* node = *(ANode**)vecat(fields, 0);
    char* name = node->node.ident.value;
    // try find var
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var* var = (Var*)vecat(scope, i);
        if (streq(var->name, name)) {
            // Если переменная это цель, то копируем данные
            if (var->value.type == V_TARGET) {
                // запрещаем запись в переменную, есл она - target
                if (vecsize(fields) < 2) {
                    _raise_error("Target reassign", node->row, node->col);
                    return;
                }
                ANode* field = *(ANode**)vecat(fields, 1);
                _value_set_target(var->value.data.target, field, _value_deepcopy(val));
                _value_free(val);
            }
            // если нет - присваиваем значение как есть
            else {
                // Проверяем, что для переменной не указаны поля
                if (vecsize(fields) > 1) {
                    _raise_error("Var has no field", node->row, node->col);
                    _value_free(val);
                }
                else {
                    _value_free(var->value);
                    var->value = val;
                }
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
        // Check for duplicates
        if (!_graph_contains(val.data.target)) {
            vecpush(graph->nodes, &val.data.target);
        }
        // target name = var name
        if (!val.data.target->name)
            val.data.target->name = strdup(name);
    }
}

Value _scope_get(char* name, size_t row, size_t col) {
    // searching for var
    for (size_t i = 0; i < vecsize(scope); i++) {
        Var var = *(Var*)vecat(scope, i);
        if (streq(var.name, name))
            return _value_deepcopy(var.value);
    }

    return _value_create_error("Unknown variable", row, col);
}

void _scope_free() {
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
// returns true, if there is no error
bool _try_handle_parse_error(ANode* error) {
    if (error->type == N_ERROR) {
        printer_syntax_error(error->node.error.msg, error->row, error->col);
        success = false;
    }
    
    return error->type != N_ERROR;
}
// returns true, if there is no error
bool _try_handle_runtime_error(Value error) {
    if (error.type == V_ERROR) {
        printer_syntax_error(error.data.error.msg, error.data.error.row, error.data.error.col);
        _value_free(error);
        success = false;
    }

    return error.type != V_ERROR;
}

Graph* interpret(ANode* head, Vector* env) {
    if (!head) return NULL;
    // Helpers init
    init_helpers();
    // Context
    scope = vector(sizeof(Var), NULL, NULL);
    graph = graph_create();
    success = true;
    // Env
    if (env)
    for (size_t i = 0; i < vecsize(env); i++) {
        Var var = *(Var*)vecat(env, i);
        vecpush(scope, &var);
    }
    // Interpretation
    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode* node = *(ANode**)vecat(head->node.program.children, i);
        if (_try_handle_parse_error(node))
            _interpret_stmt(node);
    }
    // free
    _scope_free();
    destroy_helpers();

    if (success)
        return graph;
    
    graph_free(graph);
    return NULL;
}

void _interpret_stmt(ANode* node) {
    switch (node->type)
    {
    case N_ASSIGN:
        if (_try_handle_parse_error(node->node.assign.name) &&
            _try_handle_parse_error(node->node.assign.value))
            _interpret_assign(node->node.assign.name, node->node.assign.value);
        break;
    case N_IF:
        if (_try_handle_parse_error(node->node.if_stmt.cond))
            _interpret_if(node->node.if_stmt.body, node->node.if_stmt.else_body, node->node.if_stmt.cond);
        break;
    case N_FOR:
        if (_try_handle_parse_error(node->node.for_stmt.ident) &&
            _try_handle_parse_error(node->node.for_stmt.expr))
            _interpret_for(node->node.for_stmt.ident, node->node.for_stmt.expr, node->node.for_stmt.body);
        break;
    
    default:
        break;
    }
}

void _interpret_assign(ANode* field, ANode* expr) {
    Vector* idents = field->node.dot.fields;
    Value value = _interpret_expr(expr);

    if (_try_handle_runtime_error(value))
        _scope_set(idents, value);
}

void _interpret_if(Vector* yes, Vector* no, ANode* expr) {
    Value value = _interpret_expr(expr);

    if (!_try_handle_runtime_error(value)) {
        _value_free(value);
        return;
    }

    if (value.data.num != 0) {
        for (size_t i = 0; i < vecsize(yes); i++) {
            ANode* node = *(ANode**)vecat(yes, i);
            if (_try_handle_parse_error(node))
                _interpret_stmt(node);
        }
    }
    else {
        for (size_t i = 0; i < vecsize(no); i++) {
            ANode* node = *(ANode**)vecat(no, i);
            if (_try_handle_parse_error(node))
                _interpret_stmt(node);
        }
    }
}

void _interpret_for(ANode* ident, ANode* expr, Vector* body) {
    Value iter = _interpret_expr(expr);

    if (!_try_handle_runtime_error(iter)) {
        _value_free(iter);
        return;
    }

    Vector* fields = vector(sizeof(ANode*), NULL ,NULL);
    vecpush(fields, &ident);

    Value i = {0};
    switch (iter.type)
    {
    case V_NUMBER:
        i.type = V_NUMBER;
        i.data.num = 0;

        while (i.data.num < iter.data.num) {
            _scope_set(fields, i);
            for (size_t s = 0; s < vecsize(body); s++) {
                ANode* node = *(ANode**)vecat(body, s);
                if (_try_handle_parse_error(node))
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
        for (size_t el = 0; el < vecsize(iter.data.list); el++) {
            i = *(Value*)vecat(iter.data.list, el);
            _scope_set(fields, _value_deepcopy(i));
            for (size_t s = 0; s < vecsize(body); s++) {
                ANode* node = *(ANode**)vecat(body, s);
                if (_try_handle_parse_error(node))
                    _interpret_stmt(node);
            }
        }

        _scope_delete(fields);
        break;
    
    default:
        break;
    }
    _value_free(iter);
    vecdes(fields);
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
    case N_DOT:
        return _interpret_field(expr);

    default:
        break;
    }

    return _value_create_error("Expected expression", expr->row, expr->col);
}

Value _interpret_binop(ANode* binop) {
    if (!_try_handle_parse_error(binop->node.binop.left))
        return _value_create_error("Invalid left expression", binop->node.binop.left->row, binop->node.binop.left->col);
    if (!_try_handle_parse_error(binop->node.binop.right))
        return _value_create_error("Invalid right expression", binop->node.binop.right->row, binop->node.binop.right->col);

    char* op = binop->node.binop.op;
    Value left = _interpret_expr(binop->node.binop.left);

    if (left.type == V_ERROR) return left;

    size_t row = binop->row;
    size_t col = binop->col;
    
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
            return operator_and(left, right, row, col);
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
            return operator_or(left, right, row, col);
        }
    }
    // other operators
    Value right = _interpret_expr(binop->node.binop.right);
    if (right.type == V_ERROR) return right;

    if (streq(op, "+")) {
        return operator_plus(left, right, row, col);
    }
    else if (streq(op, "-")) {
        return operator_minus(left, right, row, col);
    }
    else if (streq(op, "*")) {
        return operator_mul(left, right, row, col);
    }
    else if (streq(op, "/")) {
        return operator_divide(left, right, row, col);
    }
    else if (streq(op, "==")) {
        return operator_eq(left, right, row, col);
    }
    else if (streq(op, "<")) {
        return operator_les(left, right, row, col);
    }
    else if (streq(op, ">")) {
        return operator_gre(left, right, row, col);
    }
    else if (streq(op, "<=")) {
        return operator_le(left, right, row, col);
    }
    else if (streq(op, ">=")) {
        return operator_ge(left, right, row, col);
    }
    else if (streq(op, "!=")) {
        return operator_neq(left, right, row, col);
    }
    else
        return _value_create_error("Unkown operator", row, col);
}

Value _interpret_unar(ANode* unar) {
    if (!_try_handle_parse_error(unar->node.unar.term))
        return _value_create_error("Invalid expression", unar->node.unar.term->row, unar->node.unar.term->col);

    char* op = unar->node.unar.op;
    Value term = _interpret_expr(unar->node.unar.term);

    if (streq(op, "-"))
        return operator_neg(term, unar->row, unar->col);
    else if (streq(op, "not"))
        return operator_not(term, unar->row, unar->col);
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
    Value res = _scope_get(var_name, ident->row, ident->col);

    return res;
}

Value _interpret_list(ANode* list) {
    Vector* elements = vector(sizeof(Value), NULL, NULL);

    for (size_t i = 0; i < vecsize(list->node.list.elements); i++) {
        ANode** el = vecat(list->node.list.elements, i);
        Value el_val = _interpret_expr(*el);

        // проверяем, что элемент списка - не ошибка
        if ((*el)->type == N_ERROR) {
            vecdes(elements);
            return el_val;
        }    
        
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

        // если в аргументе не присваиание - бросаем ошибку
        if (assign->type != N_ASSIGN) {
            vecdes(call_args);
            return _value_create_error(assign->node.error.msg, assign->row, assign->col);
        }

        Arg call_arg = {0};
        call_arg.field = assign->node.assign.name->node.dot.fields;
        call_arg.value = _interpret_expr(assign->node.assign.value);
        vecpush(call_args, &call_arg);
    }

    Value res = call_helper(graph, call_name, call_args);

    // free
    for (size_t i = 0; i < vecsize(call_args); i++) {    
        Arg arg = *(Arg*)vecat(call_args, i);
        _value_free(arg.value);
    }
    vecdes(call_args);

    return res;
}

Value _interpret_field(ANode* node) {
    ANode* name = *(ANode**)vecat(node->node.dot.fields, 0);
    Value res = _scope_get(name->node.string.value, node->row, node->col);

    // если есть поле - значит target
    if (vecsize(node->node.dot.fields) > 1) {
        // если все же не target, бросаем ошибку
        if (res.type != V_TARGET)
            return _value_create_error("Var has no field", node->row, node->col);

        ANode* field = *(ANode**)vecat(node->node.dot.fields, 1);
        return _value_get_target(res.data.target, field);
    }
    else
        return res;
}