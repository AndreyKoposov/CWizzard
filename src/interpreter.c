#include <string.h>

#include <interpreter.h>

#define streq(str1, str2) (strcmp(str1, str2) == 0)


HashMap* scope = NULL;
HashMap* whitelist = NULL;


char* _interpret_ident(ANode* ident) {
    return ident->node.ident.value;
}

Value* _interpret_number(ANode* number) {
    Value* val = malloc(sizeof(Value));
    val->type = V_NUMBER;
    val->data.num = number->node.number.value; 

    return val;
}

Value* _interpret_string(ANode* string) {
    Value* val = malloc(sizeof(Value));
    val->type = V_STRING;
    val->data.str = string->node.string.value;

    return val;
}

Value* _interpret_expr(ANode* expr) {
    char* op = expr->node.binop.op;
    Value* left;
    Value* right;

    NodeType left_t = expr->node.binop.left->type;
    NodeType right_t = expr->node.binop.right->type;
    
    if (left_t == N_NUM)
        left = _interpret_number(expr->node.binop.left);
    if (left_t == N_STR)
        left = _interpret_string(expr->node.binop.left);

    if (right_t == N_NUM)
        right = _interpret_number(expr->node.binop.right);
    if (right_t == N_STR)
        right = _interpret_string(expr->node.binop.right);

    if (left->type != right->type) exit(1);

    Value* res = malloc(sizeof(Value));

    if (streq(op, "+")) {
        Value* res = malloc(sizeof(Value));
        res->data.num = left->data.num + right->data.num;
    }

    return res;
}

char* _interpret_field(ANode* field) {
    return _interpret_ident(field->node.dot.value);
}

void _interpret_assign(ANode* field, ANode* expr, void* graph) {
    char* var = _interpret_field(field);
    Value* value = _interpret_expr(expr);

    mapput(scope, &var, &value);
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

void* interpret(ANode* head) {
    if (!head) return NULL;

    scope = hashmap(sizeof(char*), sizeof(Value*), comparator_string, hash_string, NULL);
    whitelist = hashmap(sizeof(char*), sizeof(void*), comparator_string, hash_string, NULL);

    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode* node = *(ANode**)vecat(head->node.program.children, i);
        _interpret_stmt(node, NULL);
    }

    return NULL;
}