#include <string.h>

#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "parse_error.h"


static Vector* _errors = NULL;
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

Vector* _program();    // statement* EOI
ANode* _statement();   // assign | expr
ANode* _assign();      // IDENT ASSIGN expr EOL
ANode* _expr();        // term (OPERATOR term)*
ANode* _term();        // primary (DOT IDENT)*
ANode* _primary();     // STRING | NUMBER | IDENT | (expr) | [expr]

char* _operator() {
    Token* oper = _eat_curr();

    if (oper->type == AND) {
        return "and";
    } 
    else if (oper->type == OR) {
        return "or";
    }
    else {
        return _get_value(oper->value);
    }
}

ANode* _ident() {
    Token* curr = _eat_curr();

    ANode* ident = malloc(sizeof(ANode));
    if (!ident) {
        // ERROR HANDLING
    }

    ident->type = N_IDE;
    ident->node.ident.value = _get_value(curr->value);

    return ident;
}

ANode* _number() {
    Token* curr = _eat_curr();

    ANode* number = malloc(sizeof(ANode));
    if (!number) {
        // ERROR HANDLING
    }

    number->type = N_NUM;
    number->node.number.value = atoi(_get_value(curr->value));

    return number;
}

ANode* _string() {
    Token* curr = _eat_curr();

    ANode* string = malloc(sizeof(ANode));
    if (!string) {
        // ERROR HANDLING
    }

    string->type = N_STR;
    string->node.string.value = _get_value(curr->value);

    return string;
}

ANode* _primary() {
    Token* curr = _look_n(0);

    if (curr->type == IDENT)
        return _ident();
    else if (curr->type == NUMBER)
        return _number();
    else if (curr->type == STRING)
        return _string();
    // ()
    else if (curr->type == R_BRACKET_L) {
        _eat_curr();
        ANode* node = _expr();
        Token* curr = _eat_curr();
        if (curr->type != R_BRACKET_R) {
            // ERROR HANDLING
        }
        return node;
    }
    // []
    else if (curr->type == S_BRACKET_L) {
        _eat_curr();
        ANode* node = _expr();
        Token* curr = _eat_curr();
        if (curr->type != S_BRACKET_R) {
            // ERROR HANDLING
        }
        return node;
    }

    return NULL;
}

ANode* _term() {
    ANode* left = _primary();

    Token* curr = _look_n(0);
    if (curr->type != DOT)
        return left;

    while (curr->type == DOT) {
        _eat_curr();
        ANode* field = malloc(sizeof(ANode));
        if (!field) {
            // ERROR HANDLING
        }
        field->type = N_DOT;
        field->node.dot.value = left;
        field->node.dot.field = _ident();
        left = field;

        curr = _look_n(0);
    }

    return left;
}

ANode* _expr() { 
    ANode* left = _term();
    Token* curr = _look_n(0);
    if (curr->type != OPERATOR && curr->type != AND && curr->type != OR)
        return left;

    while (curr->type == OPERATOR || curr->type == AND || curr->type == OR) {
        ANode* bin = malloc(sizeof(ANode));
        if (!bin) {
            // ERROR HANDLING
        }

        bin->type = N_BINOP;
        bin->node.binop.left = left;
        bin->node.binop.op = _operator();
        bin->node.binop.right = _term();
        left = bin;

        curr = _look_n(0);
    }

    return left;
}

ANode* _assign() {
    Token* ident = _eat_curr();
    if (ident->type != IDENT) {
        // ERROR HANDLING
    }

    Token* assign = _eat_curr();
    if (assign->type != ASSIGN) {
        // ERROR HANDLING
    }

    ANode* expr = _expr();

    Token* eol = _eat_curr();
    if (eol->type != EOL) {
        // ERROR HANDLING
    }

    ANode* node = malloc(sizeof(ANode));
    node->type = N_ASSIGN;
    node->node.assign.name = _get_value(ident->value);
    node->node.assign.value = expr;

    return node;
}

ANode* _statement() {
    Token* curr = _look_n(0);
    Token* next = _look_n(1);
    ANode* node = NULL;

    if (curr->type == IDENT && next->type == ASSIGN)
        node = _assign();
    else
        node = _expr();

    return node;
}

Vector* _program() {
    Vector* children = vector(sizeof(ANode*), NULL, NULL);

    Token* curr = _look_n(0);
    ANode* node = NULL;

    while (curr && curr->type != EOI) {
        node = _statement();
        vecpush(children, &node);
        curr = _look_n(0);
    }

    return children;
}

ANode* parser_parse(Vector* tokens) {
    if (!tokens) return NULL;
    _tokens = tokens;
    _errors = vector(sizeof(Error), NULL, NULL);
    
    ANode* head = ast_create();
    if (!head) return NULL;

    Vector* children = _program();
    head->node.program.children = children;

    return head;
}