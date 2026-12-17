#include <string.h>
#include <stdio.h>

#include "lexer.h"
#include "parser.h"
#include "ast.h"


static Vector* _tokens = NULL;
static size_t i = 0;

char* _get_value(Vector* value) {
    return vecat(value, 0);
}

Token* _eat_curr() {
    if (i >= vecsize(_tokens)) exit(1);

    return vecat(_tokens, i++);
}

Token* _look_n(size_t n) {
    if (i+n >= vecsize(_tokens)) exit(1);

    return vecat(_tokens, i+n);
}

ANode* _create_error(Token* token, char* msg) {
    ANode* node = malloc(sizeof(ANode));
    if (!node) exit(1);

    node->type = N_ERROR;
    snprintf(node->node.error.msg, 32, "Error at line: %ld, %s", token->row, msg);

    return node;
}

Vector* _program(); 
ANode* _statement();
ANode* _simple_stmt();
ANode* _compound_stmt();
ANode* _if_stmt();
ANode* _for_stmt();
ANode* _assign();   
ANode* _field();
ANode* _expr();     
ANode* _expr1(); 
ANode* _term();
ANode* _call(); 
Vector* _args();
Vector* _list();
ANode* _string(); 
ANode* _number(); 
ANode* _ident(); 
char* _operator();

ANode* parser_parse(Vector* tokens) {
    if (!tokens) return NULL;
    _tokens = tokens;
    i = 0;
    
    ANode* head = ast_create();
    if (!head) return NULL;
    
    Vector* children = _program();
    head->node.program.children = children;
    
    return head;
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

ANode* _statement() {
    Token* curr = _look_n(0);
    ANode* node = NULL;

    if (curr->type == IF || curr->type == FOR)
        node = _compound_stmt();
    else if (curr->type == EOL) {
        node = malloc(sizeof(ANode));
        if (!node) exit(1);
        node->type = N_PASS;
        _eat_curr();
    }
    else {
        node = _simple_stmt();
        if (_look_n(0)->type == EOL)
            _eat_curr();
    }

    return node;
}

ANode* _simple_stmt() {
    Token* curr = _look_n(0);

    if (curr->type == PASS) {
        ANode* node = malloc(sizeof(ANode));
        if (!node) exit(1);

        node->type = N_PASS;

        return node;
    }
    else if (curr->type == IDENT)
        return _assign();
    else
        return _create_error(curr, "Expected ident");
}

ANode* _compound_stmt() {
    Token* curr = _look_n(0);
    ANode* node = NULL;
    
    if (curr->type == IF)
        node = _if_stmt();
    else if (curr->type == FOR)
        node = _for_stmt();
    else
        node = _create_error(curr, "if or for expected");

    return node;
}

ANode* _if_stmt() {
    ANode* node = malloc(sizeof(ANode));
    if (!node) exit(1);
    node->node.if_stmt.body = vector(sizeof(ANode*), NULL, NULL);
    node->node.if_stmt.else_body = vector(sizeof(ANode*), NULL, NULL);
    node->type = N_IF;

    // IF
    Token* _if = _eat_curr();
    if (_if->type != IF) 
        return _create_error(_if, "Expected 'if'");
    // EXPR
    node->node.if_stmt.cond = _expr();
    // COLON
    Token* colon = _eat_curr();
    if (colon->type != COLON) 
        return _create_error(colon, "Expected ':'");
    // EOL
    Token* eol = _eat_curr();
    if (eol->type != EOL) 
        return _create_error(eol, "Expected '\\n'");
    // TAB
    Token* tab = _eat_curr();
    if (tab->type != TAB) 
        return _create_error(tab, "Expected 'tab'");
    // STATETMENT+
    do {
        ANode* stmt = _statement();
        vecpush(node->node.if_stmt.body, &stmt);
    }
    while (_look_n(0)->type != UNTAB);
    // UNTAB
    Token* untab = _eat_curr();
    if (untab->type != UNTAB) 
        return _create_error(untab, "Expected end of block");

    if (_look_n(0)->type != ELSE)
        return node;

    // ELSE
    Token* _else = _eat_curr();
    if (_else->type != ELSE) 
        return _create_error(_if, "Expected else");
    // COLON
    colon = _eat_curr();
    if (colon->type != COLON) 
        return _create_error(colon, "Expected ':'");
    // EOL
    eol = _eat_curr();
    if (eol->type != EOL) 
        return _create_error(eol, "Expected '\\n'");
    // TAB
    tab = _eat_curr();
    if (tab->type != TAB) 
        return _create_error(tab, "Expected 'tab'");
    // STATEMENT+
    do {
        ANode* stmt = _statement();
        vecpush(node->node.if_stmt.else_body, &stmt);
    }
    while (_look_n(0)->type != UNTAB);
    // UNTAB
    untab = _eat_curr();
    if (untab->type != UNTAB) 
        return _create_error(untab, "Expected end of block");

    return node;
}

ANode* _for_stmt() {
    ANode* node = malloc(sizeof(ANode));
    if (!node) exit(1);
    node->node.for_stmt.body = vector(sizeof(ANode*), NULL, NULL);
    node->type = N_FOR;

    // FOR
    Token* _for = _eat_curr();
    if (_for->type != FOR) 
        return _create_error(_for, "Expected 'for'");
    // IDENT
    node->node.for_stmt.ident = _ident();
    // IN
    Token* in = _eat_curr();
    if (in->type != IN) 
        return _create_error(in, "Expected 'in'");
    // STRING
    node->node.for_stmt.string = _string();
    // COLON
    Token* colon = _eat_curr();
    if (colon->type != COLON) 
        return _create_error(colon, "Expected ':'");
    // EOL
    Token* eol = _eat_curr();
    if (eol->type != EOL) 
        return _create_error(eol, "Expected '\\n'");
    // TAB
    Token* tab = _eat_curr();
    if (tab->type != TAB) 
        return _create_error(tab, "Expected 'tab'");
    // STATETMENT+
    do {
        ANode* stmt = _statement();
        vecpush(node->node.for_stmt.body, &stmt);
    }
    while (_look_n(0)->type != UNTAB);
    // UNTAB
    Token* untab = _eat_curr();
    if (untab->type != UNTAB) 
        return _create_error(untab, "Expected end of block");

    return node;
}

ANode* _assign() {
    ANode* field = _field();

    Token* assign = _eat_curr();
    if (assign->type != ASSIGN) 
        return _create_error(assign, "Expected '='");

    ANode* expr = _expr();

    ANode* node = malloc(sizeof(ANode));
    node->type = N_ASSIGN;
    node->node.assign.name = field;
    node->node.assign.value = expr;

    return node;
}

ANode* _field() {
    ANode* left = _ident();
    Token* curr = _look_n(0);

    while (curr->type == DOT) {
        _eat_curr();
        ANode* field = malloc(sizeof(ANode));
        if (!field) exit(1);

        field->type = N_DOT;
        field->node.dot.value = left;
        field->node.dot.field = _field();
        left = field;

        curr = _look_n(0);
    }

    return left;
}

ANode* _expr() { 
    Token* curr = _look_n(0);
    if (curr->type == IDENT && _look_n(1)->type == R_BRACKET_L)
        return _call();

    ANode* left = _expr1();
    curr = _look_n(0);

    if (curr->type != OPERATOR)
        return left;

    char* oper = _get_value(curr->value);
    while (curr->type == OPERATOR && 
            (strcmp(oper, "+") == 0 || 
             strcmp(oper, "-") == 0 || 
            strcmp(oper, "or") == 0)) {
        ANode* bin = malloc(sizeof(ANode));
        if (!bin) exit(1);

        bin->type = N_BINOP;
        bin->node.binop.left = left;
        bin->node.binop.op = _operator();
        bin->node.binop.right = _expr1();
        left = bin;

        curr = _look_n(0);
    }

    return left;
}

ANode* _expr1() { 
    ANode* left = _term();
    Token* curr = _look_n(0);
    if (curr->type != OPERATOR)
        return left;

    char* oper = _get_value(curr->value);
    while (curr->type == OPERATOR && 
            (strcmp(oper, "+") != 0 && 
             strcmp(oper, "-") != 0 &&
            strcmp(oper, "or") != 0)) {
        ANode* bin = malloc(sizeof(ANode));
        if (!bin) exit(1);

        bin->type = N_BINOP;
        bin->node.binop.left = left;
        bin->node.binop.op = _operator();
        bin->node.binop.right = _term();
        left = bin;

        curr = _look_n(0);
    }

    return left;
}

ANode* _term() {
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
        if (curr->type != R_BRACKET_R) 
            return _create_error(curr, "Expected ')'");
        return node;
    }
    // []
    else if (curr->type == S_BRACKET_L) {
        ANode* list = malloc(sizeof(ANode));
        if (!list) exit(1);
        list->type = N_LIST;

        _eat_curr(); // [
        list->node.list.elements = _list();
        _eat_curr(); // ]

        return list;
    }
    else
        return _create_error(curr, "Expected term");
}

ANode* _call() {
    ANode* call = malloc(sizeof(ANode));
    if (!call) exit(1);
    call->type = N_CALL;

    call->node.call.ident = _ident();
    _eat_curr(); // (
    call->node.call.args = _args();
    _eat_curr(); // )

    return call;
}

Vector* _args() {
    Vector* args = vector(sizeof(ANode*), NULL, NULL);

    Token* curr = _look_n(0);
    if (curr->type == R_BRACKET_R)
        return args;

    ANode* arg = _assign();
    vecpush(args, &arg);

    curr = _look_n(0);
    while (curr->type == COMMA) {
        _eat_curr(); // ,
        arg = _assign();
        vecpush(args, &arg);
        curr = _look_n(0);
    }

    return args;
}

Vector* _list() {
    Vector* elements = vector(sizeof(ANode*), NULL, NULL);

    Token* curr = _look_n(0);
    if (curr->type == S_BRACKET_R)
        return elements;

    ANode* arg = _term();
    vecpush(elements, &arg);

    curr = _look_n(0);
    while (curr->type == COMMA) {
        _eat_curr(); // ,
        arg = _term();
        vecpush(elements, &arg);
        curr = _look_n(0);
    }

    return elements;
}

ANode* _ident() {
    Token* curr = _eat_curr();

    ANode* ident = malloc(sizeof(ANode));
    if (!ident) exit(1);

    ident->type = N_IDE;
    ident->node.ident.value = _get_value(curr->value);

    return ident;
}

ANode* _number() {
    Token* curr = _eat_curr();

    ANode* number = malloc(sizeof(ANode));
    if (!number) exit(1);

    number->type = N_NUM;

    char* value = _get_value(curr->value);

    if (strcmp("true", value) == 0)
        number->node.number.value = 1;
    else if (strcmp("false", value) == 0)
        number->node.number.value = 0;
    else
        number->node.number.value = atoi(_get_value(curr->value));

    return number;
}

ANode* _string() {
    Token* curr = _eat_curr();

    ANode* string = malloc(sizeof(ANode));
    if (!string) exit(1);

    string->type = N_STR;
    string->node.string.value = _get_value(curr->value);

    return string;
}

char* _operator() {
    Token* oper = _eat_curr();
    return _get_value(oper->value);
}