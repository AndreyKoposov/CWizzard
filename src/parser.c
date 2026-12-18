#include <string.h>
#include <stdio.h>

#include "lexer.h"
#include "parser.h"
#include "ast.h"


static Vector* _tokens = NULL;
static size_t i = 0;

void _free_if(ANode* node) {
    vecdes(node->node.if_stmt.body);
    vecdes(node->node.if_stmt.else_body);

    free(node->node.if_stmt.cond->node.binop.left);
    free(node->node.if_stmt.cond->node.binop.right);

    free(node->node.if_stmt.cond);
    free(node);
}

void _free_for(ANode* node) {
    vecdes(node->node.for_stmt.body);
    free(node->node.for_stmt.ident);
    free(node);
}

void _free_call(ANode* node) {
    free(node->node.call.ident);
    free(node);
}

char* _get_value(Vector* value) {
    return vecat(value, 0);
}

Token* _eat_curr() {
    if (i >= vecsize(_tokens)) 
        return vecat(_tokens, vecsize(_tokens) - 1);

    return vecat(_tokens, i++);
}

Token* _look_n(size_t n) {
    if (i+n >= vecsize(_tokens)) 
        return vecat(_tokens, vecsize(_tokens) - 1);

    return vecat(_tokens, i+n);
}

ANode* _create_error(Token* token, char* msg) {
    ANode* node = malloc(sizeof(ANode));
    if (!node) exit(1);

    node->type = N_ERROR;
    snprintf(node->node.error.msg, 64, "Error at line: %ld, %s", token->row, msg);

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
    // Сбрасываем статические переменные
    _tokens = tokens;
    i = 0;
    // Создаем верхний узел ast
    ANode* head = ast_create();
    if (!head) return NULL;
    // Запускаем парсинг программы
    Vector* children = _program();
    head->node.program.children = children;
    
    return head;
}

Vector* _program() {
    Vector* children = vector(sizeof(ANode*), NULL, NULL);

    Token* curr = _look_n(0);
    ANode* node = NULL;
    // statement*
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
    // compound_stmt
    if (curr->type == IF || curr->type == FOR)
        node = _compound_stmt();
    // EOL
    else if (curr->type == EOL) {
        node = malloc(sizeof(ANode));
        if (!node) exit(1);
        node->type = N_PASS;
        _eat_curr();
    }
    // simple_stmt
    else {
        node = _simple_stmt();
        if (_look_n(0)->type == EOL)
            _eat_curr();
    }

    return node;
}

ANode* _simple_stmt() {
    Token* curr = _look_n(0);
    // pass
    if (curr->type == PASS) {
        _eat_curr();
        ANode* node = malloc(sizeof(ANode));
        if (!node) exit(1);

        node->type = N_PASS;

        return node;
    }
    // assign
    else if (curr->type == IDENT)
        return _assign();
    else {
        _eat_curr();
        return _create_error(curr, "Expected ident");
    }
}

ANode* _compound_stmt() {
    Token* curr = _look_n(0);
    ANode* node = NULL;
    // if
    if (curr->type == IF)
        node = _if_stmt();
    // for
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
    if (_if->type != IF) {
        _free_if(node);
        return _create_error(_if, "Expected 'if'");
    }
    // EXPR
    node->node.if_stmt.cond = _expr();
    // COLON
    Token* colon = _eat_curr();
    if (colon->type != COLON) {
        _free_if(node);
        return _create_error(colon, "Expected ':'");
    }
    // EOL
    Token* eol = _eat_curr();
    if (eol->type != EOL) {
        _free_if(node);
        return _create_error(eol, "Expected new line");
    }
    // TAB
    Token* tab = _eat_curr();
    if (tab->type != TAB) {
        _free_if(node);
        return _create_error(tab, "Expected 'tab'");
    }
    // STATETMENT+
    do {
        ANode* stmt = _statement();
        vecpush(node->node.if_stmt.body, &stmt);
    }
    while (_look_n(0)->type != UNTAB);
    // UNTAB
    Token* untab = _eat_curr();
    if (untab->type != UNTAB) {
        _free_if(node);
        return _create_error(untab, "Expected end of block");
    }

    if (_look_n(0)->type != ELSE)
        return node;

    // ELSE
    Token* _else = _eat_curr();
    if (_else->type != ELSE) {
        _free_if(node);
        return _create_error(_if, "Expected else");
    }
    // COLON
    colon = _eat_curr();
    if (colon->type != COLON) {
        _free_if(node);
        return _create_error(colon, "Expected ':'");
    }
    // EOL
    eol = _eat_curr();
    if (eol->type != EOL) {
        _free_if(node);
        return _create_error(eol, "Expected '\\n'");
    }
    // TAB
    tab = _eat_curr();
    if (tab->type != TAB) {
        _free_if(node);
        return _create_error(tab, "Expected 'tab'");
    }
    // STATEMENT+
    do {
        ANode* stmt = _statement();
        vecpush(node->node.if_stmt.else_body, &stmt);
    }
    while (_look_n(0)->type != UNTAB);
    // UNTAB
    untab = _eat_curr();
    if (untab->type != UNTAB) {
        _free_if(node);
        return _create_error(untab, "Expected end of block");
    }

    return node;
}

ANode* _for_stmt() {
    ANode* node = malloc(sizeof(ANode));
    if (!node) exit(1);
    node->node.for_stmt.body = vector(sizeof(ANode*), NULL, NULL);
    node->type = N_FOR;

    // FOR
    Token* _for = _eat_curr();
    if (_for->type != FOR) {
        _free_for(node);
        return _create_error(_for, "Expected 'for'");
    }
    // IDENT
    node->node.for_stmt.ident = _ident();
    // IN
    Token* in = _eat_curr();
    if (in->type != IN) {
        _free_for(node);
        return _create_error(in, "Expected 'in'");
    }
    // STRING
    node->node.for_stmt.string = _string();
    // COLON
    Token* colon = _eat_curr();
    if (colon->type != COLON) {
        _free_for(node);
        return _create_error(colon, "Expected ':'");
    }
    // EOL
    Token* eol = _eat_curr();
    if (eol->type != EOL) {
        _free_for(node);
        return _create_error(eol, "Expected '\\n'");
    }
    // TAB
    Token* tab = _eat_curr();
    if (tab->type != TAB) {
        _free_for(node);
        return _create_error(tab, "Expected 'tab'");
    }
    // STATETMENT+
    do {
        ANode* stmt = _statement();
        vecpush(node->node.for_stmt.body, &stmt);
    }
    while (_look_n(0)->type != UNTAB);
    // UNTAB
    Token* untab = _eat_curr();
    if (untab->type != UNTAB) {
        _free_for(node);
        return _create_error(untab, "Expected end of block");
    }

    return node;
}

ANode* _assign() {
    // field
    ANode* field = _field();
    // =
    Token* assign = _eat_curr();
    if (assign->type != ASSIGN) 
        return _create_error(assign, "Expected '='");
    // expr
    ANode* expr = _expr();

    ANode* node = malloc(sizeof(ANode));
    if (!node) exit(1);
    node->type = N_ASSIGN;
    node->node.assign.name = field;
    node->node.assign.value = expr;

    return node;
}

ANode* _field() {
    // ident
    ANode* left = _ident();
    // .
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
    // call
    if (curr->type == IDENT && _look_n(1)->type == R_BRACKET_L)
        return _call();
    // expr1
    ANode* left = _expr1();
    curr = _look_n(0);

    if (curr->type != OPERATOR)
        return left;

    char* oper = _get_value(curr->value);
    while (curr->type == OPERATOR) {
        oper = _get_value(curr->value);
        if (strcmp(oper, "+") != 0 && 
            strcmp(oper, "-") != 0 && 
            strcmp(oper, "or") != 0)
            break;

        ANode* bin = malloc(sizeof(ANode));
        if (!bin) exit(1);

        oper = _get_value(curr->value);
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
    while (curr->type == OPERATOR) {
        oper = _get_value(curr->value);
        if (strcmp(oper, "+") == 0 || 
            strcmp(oper, "-") == 0 || 
            strcmp(oper, "or") == 0)
            break;

        ANode* bin = malloc(sizeof(ANode));
        if (!bin) exit(1);
        
        oper = _get_value(curr->value);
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
        Token* curr = _eat_curr(); // ]
        if (curr->type != S_BRACKET_R) 
            return _create_error(curr, "Expected ']'");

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

    Token* left = _eat_curr(); // (
    if (left->type != R_BRACKET_L) {
        _free_call(call);
        return _create_error(left, "Expected '('");
    }

    call->node.call.args = _args();

    Token* right = _eat_curr(); // )
    if (right->type != R_BRACKET_R) {
        _free_call(call);
        return _create_error(right, "Expected ')'");
    }

    return call;
}

Vector* _args() {
    Vector* args = vector(sizeof(ANode*), NULL, NULL);
    // (
    Token* curr = _look_n(0);
    if (curr->type == R_BRACKET_R)
        return args;
    // assign
    ANode* arg = _assign();
    vecpush(args, &arg);
    // , arg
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
    // ]
    Token* curr = _look_n(0);
    if (curr->type == S_BRACKET_R)
        return elements;
    // term
    ANode* arg = _term();
    vecpush(elements, &arg);
    // , term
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
    if (curr->type != IDENT)
        return _create_error(curr, "Expected indetificator");

    ANode* ident = malloc(sizeof(ANode));
    if (!ident) exit(1);

    ident->type = N_IDE;
    ident->node.ident.value = _get_value(curr->value);

    return ident;
}

ANode* _number() {
    Token* curr = _eat_curr();
    if (curr->type != NUMBER)
        return _create_error(curr, "Expected number");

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
    if (curr->type != STRING)
        return _create_error(curr, "Expected string");

    ANode* string = malloc(sizeof(ANode));
    if (!string) exit(1);

    string->type = N_STR;
    string->node.string.value = _get_value(curr->value);

    return string;
}

char* _operator() {
    Token* oper = _eat_curr();
    if (oper->type != OPERATOR)
        return "";

    return _get_value(oper->value);
}