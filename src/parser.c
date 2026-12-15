#include <string.h>
#include "cstructsv2/structs/vector.h"

#include "lexer.h"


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

int _program();     // statement* EOI
int _statement();   // assign | expr
int _assign();      // IDENT ASSIGN expr EOL
int _expr();        // term (OPERATOR term)*
int _term();        // primary (DOT IDENT)*
int _primary();     // STRING | NUMBER | IDENT | (expr) | [expr]

int _operator() {
    Token* oper = _eat_curr();
    if (!oper || (oper->type != OPERATOR && oper->type != OR && oper->type != AND))
        return -1;

    char* value = _get_value(oper->value);
    if (strcmp(value, "==") == 0) {

    }
    else if (strcmp(value, "<") == 0) {

    }
    else if (strcmp(value, ">") == 0) {

    } 
    else if (strcmp(value, "<=") == 0) {

    } 
    else if (strcmp(value, ">=") == 0) {

    }
    else if (oper->type == AND) {

    } 
    else if (oper->type == OR) {

    } 
    else
        return -1;

    return 0;
}

int _primary() {
    Token* curr = _eat_curr();

    if (curr->type == IDENT) {

    }
    else if (curr->type == STRING) {
        
    }
    else if (curr->type == NUMBER) {
        
    }
    else if (curr->type == R_BRACKET_L) {
        _expr();

        Token* br = _eat_curr();
        if (!br || br->type != R_BRACKET_R)
            return -1;
    }
    else if (curr->type == S_BRACKET_L) {
        _expr();

        Token* br = _eat_curr();
        if (!br || br->type != S_BRACKET_R)
            return -1;
    }

    return 0;
}

int _term() {
    _primary();

    while (_look_n(0)->type == DOT) {
        Token* dot = _eat_curr();
        if (!dot || dot->type != DOT)
            return -1;

        Token* ident = _eat_curr();
        if (!ident || ident->type !=IDENT)
            return -1;
    }

    return 0;
}

int _expr() { 
    _term();

    Token* curr = _look_n(0);
    if (!curr) return -1;

    while (curr->type == OPERATOR || 
           curr->type == AND || 
           curr->type == OR) 
    {
        _operator();
        _term();
    }

    return 0;
}

int _assign() {
    Token* ident = _eat_curr();
    if (!ident || ident->type != IDENT)
        return -1;

    Token* assign = _eat_curr();
    if (!assign || assign->type != ASSIGN)
        return -1;

   _expr();

    Token* eol = _eat_curr();
    if (!eol || eol->type != EOL)
        return -1;

    return 0;
}

int _statement() {
    Token* next = _look_n(1);
    if (!next) return -1;

    if (next->type == ASSIGN)
        _assign();
    else
        _expr();

    return 0;
}

int _program() {
    Token* curr = _look_n(0);

    while (curr->type != EOI) {
        _statement();
        curr = _look_n(0);
        if (!curr) return -1;
    }

    return 0;
}

int parser_parse(Vector* tokens) {
    if (!tokens) return -1;
    _tokens = tokens;
    
    _program();

    return 0;
}