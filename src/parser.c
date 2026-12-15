#include <string.h>

#include "lexer.h"
#include "parser.h"
#include "ast.h"


static Vector* _tokens = NULL;
static size_t i = 0;

char* _get_value(Vector* value) {
    return vecat(value, 0);
}

Token* _eat_curr() {
    if (i >= vecsize(_tokens))
        return NULL;

    return vecat(_tokens, i++);
}

Token* _look_n(size_t n) {
    if (i+n >= vecsize(_tokens))
        return NULL;

    return vecat(_tokens, i+n);
}

Vector* _program();     // statement* EOI
ANode* _statement();   // assign | expr
ANode* _assign();      // IDENT ASSIGN expr EOL
ANode* _expr();        // term (OPERATOR term)*
ANode* _term();        // primary (DOT IDENT)*
ANode* _primary();     // STRING | NUMBER | IDENT | (expr) | [expr]

char* _operator() {
    Token* oper = _eat_curr();
    if (!oper || (oper->type != OPERATOR && oper->type != OR && oper->type != AND))
        return NULL;

    if (oper->type == AND) {
        return "and";
    } 
    else if (oper->type == OR) {
        return "or";
    }
    else {
        char* value = _get_value(oper->value);
        return value;
    }
}

ANode* _primary() {
    Token* curr = _eat_curr();
    if (!curr) return NULL;

    ANode* node = malloc(sizeof(ANode));
    if (!node) return NULL;

    if (curr->type == IDENT) {
        node->type = N_IDE;
        node->node.ident.value = _get_value(curr->value);
    }
    else if (curr->type == STRING) {
        node->type = N_STR;
        node->node.ident.value = _get_value(curr->value);
    }
    else if (curr->type == NUMBER) {
        node->type = N_NUM;
        node->node.ident.value = _get_value(curr->value);
    }
    else if (curr->type == R_BRACKET_L) {
        node = _expr();

        Token* br = _eat_curr();
        if (!br || br->type != R_BRACKET_R)
            return -1;
    }
    else if (curr->type == S_BRACKET_L) {
        node = _expr();

        Token* br = _eat_curr();
        if (!br || br->type != S_BRACKET_R)
            return -1;
    }

    return node;
}

ANode* _term() {
    ANode* node = _primary();

    ANode* dot_node = malloc(sizeof(ANode));
    if (!dot_node) return NULL;

    dot_node->node.dot.value = node;

    while (_look_n(0)->type == DOT) {
        Token* dot = _eat_curr();
        if (!dot || dot->type != DOT)
            return NULL;

        Token* ident = _eat_curr();
        if (!ident || ident->type !=IDENT)
            return NULL;

        ANode* field = malloc(sizeof(ANode));
        if (!field) return NULL;

        dot_node->node.dot.field = field;
    }

    return node;
}

ANode* _expr() { 
    ANode* node = malloc(sizeof(ANode));
    if (!node) return NULL;

    node->node.binop.left = _term();

    Token* curr = _look_n(0);
    if (!curr) return NULL;

    while (curr->type == OPERATOR || 
           curr->type == AND || 
           curr->type == OR) 
    {
        node->node.binop.op = _operator();
        node->node.binop.right = _term();
    }

    return node;
}

ANode* _assign() {
    Token* ident = _eat_curr();
    if (!ident || ident->type != IDENT)
        return -1;

    ANode* node = malloc(sizeof(ANode));
    if (!node) return NULL;

    node->type = N_IDE;
    node->node.assign.name = _get_value(ident->value);

    Token* assign = _eat_curr();
    if (!assign || assign->type != ASSIGN)
        return -1;

   node->node.assign.value = _expr();

    Token* eol = _eat_curr();
    if (!eol || eol->type != EOL)
        return NULL;

    return node;
}

ANode* _statement() {
    Token* next = _look_n(1);
    if (!next) return NULL;

    ANode* node = NULL;

    if (next->type == ASSIGN)
        node = _assign();
    else
        node = _expr();

    return node;
}

Vector* _program() {
    Vector* children = vector(sizeof(ANode*), NULL, NULL);

    Token* curr = _look_n(0);
    ANode* node = NULL;

    while (curr->type != EOI) {
        node = _statement();
        if (!node) return NULL;

        vecpush(children, &node);

        curr = _look_n(0);
        if (!curr) return NULL;
    }

    return children;
}

ANode* parser_parse(Vector* tokens) {
    if (!tokens) return -1;
    _tokens = tokens;
    
    ANode* head = ast_create();
    if (!head) return NULL;

    Vector* children = _program();
    head->node.program.children = children;

    return head;
}