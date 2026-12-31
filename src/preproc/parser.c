#include <string.h>
#include <stdio.h>

#include "tokens.h"
#include "parser.h"
#include "ast.h"


static Vector* _tokens = NULL;
static size_t i = 0;

void _free_call(ANode* node) {
    free(node->node.call.ident);
    free(node);
}

// Возвращает копию данных
char* _get_value(Vector* value) {
    return vectoarr(value);
}

// Возвращает ссылку на данные
char* _read_value(Vector* value) {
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
ANode* _unar(); 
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
    ANode* head = ast_create(N_PROG);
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
        node = ast_create(N_PASS);
        node->row = curr->row;
        node->col = curr->col;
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
        ANode* node = ast_create(N_PASS);
        node->row = curr->row;
        node->col = curr->col;
        _eat_curr();

        return node;
    }
    // assign
    else if (curr->type == IDENT)
        return _assign();
    else {
        _eat_curr();
        return ast_create_error(curr, "Expected ident");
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
        node = ast_create_error(curr, "if or for expected");

    return node;
}

ANode* _if_stmt() {
    ANode* node = ast_create(N_IF);
    node->node.if_stmt.body = vector(sizeof(ANode*), NULL, NULL);
    node->node.if_stmt.else_body = vector(sizeof(ANode*), NULL, NULL);

    // IF
    Token* _if = _eat_curr();
    node->row = _if->row;
    node->col = _if->col;
    if (_if->type != IF) {
        ast_destroy(node);
        return ast_create_error(_if, "Expected 'if'");
    }
    // EXPR
    node->node.if_stmt.cond = _expr();
    // COLON
    Token* colon = _eat_curr();
    if (colon->type != COLON) {
        ast_destroy(node);
        return ast_create_error(colon, "Expected ':'");
    }
    // EOL
    Token* eol = _eat_curr();
    if (eol->type != EOL) {
        ast_destroy(node);
        return ast_create_error(eol, "Expected new line");
    }
    // TAB
    Token* tab = _eat_curr();
    if (tab->type != TAB) {
        ast_destroy(node);
        return ast_create_error(tab, "Expected 'tab'");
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
        ast_destroy(node);
        return ast_create_error(untab, "Expected end of block");
    }

    if (_look_n(0)->type != ELSE)
        return node;

    // ELSE
    Token* _else = _eat_curr();
    if (_else->type != ELSE) {
        ast_destroy(node);
        return ast_create_error(_if, "Expected else");
    }
    // COLON
    colon = _eat_curr();
    if (colon->type != COLON) {
        ast_destroy(node);
        return ast_create_error(colon, "Expected ':'");
    }
    // EOL
    eol = _eat_curr();
    if (eol->type != EOL) {
        ast_destroy(node);
        return ast_create_error(eol, "Expected '\\n'");
    }
    // TAB
    tab = _eat_curr();
    if (tab->type != TAB) {
        ast_destroy(node);
        return ast_create_error(tab, "Expected 'tab'");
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
        ast_destroy(node);
        return ast_create_error(untab, "Expected end of block");
    }

    return node;
}

ANode* _for_stmt() {
    ANode* node = ast_create(N_FOR);
    node->node.for_stmt.body = vector(sizeof(ANode*), NULL, NULL);

    // FOR
    Token* _for = _eat_curr();
    node->row = _for->row;
    node->col = _for->col;
    if (_for->type != FOR) {
        ast_destroy(node);
        return ast_create_error(_for, "Expected 'for'");
    }
    // IDENT
    node->node.for_stmt.ident = _ident();
    // IN
    Token* in = _eat_curr();
    if (in->type != IN) {
        ast_destroy(node);
        return ast_create_error(in, "Expected 'in'");
    }
    // EXPR
    node->node.for_stmt.expr = _expr();
    // COLON
    Token* colon = _eat_curr();
    if (colon->type != COLON) {
        ast_destroy(node);
        return ast_create_error(colon, "Expected ':'");
    }
    // EOL
    Token* eol = _eat_curr();
    if (eol->type != EOL) {
        ast_destroy(node);
        return ast_create_error(eol, "Expected '\\n'");
    }
    // TAB
    Token* tab = _eat_curr();
    if (tab->type != TAB) {
        ast_destroy(node);
        return ast_create_error(tab, "Expected 'tab'");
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
        ast_destroy(node);
        return ast_create_error(untab, "Expected end of block");
    }

    return node;
}

ANode* _assign() {
    // field
    ANode* field = _field();
    // = / operator
    Token* assign = _eat_curr();
    // expr
    ANode* expr = _expr();

    ANode* node = ast_create(N_ASSIGN);
    node->row = field->row;
    node->col = field->col;
    node->node.assign.name = field;

    if (assign->type == OPERATOR) {
        ANode* incr = ast_create(N_BINOP);

        incr->node.binop.left = ast_deepcopy_field(field);
        incr->node.binop.op = _get_value(assign->value);
        incr->node.binop.right = expr;

        node->node.assign.value = incr;
    }
    else if (assign->type == ASSIGN) {
        node->node.assign.value = expr;
    }
    else {
        ast_destroy(expr);
        ast_destroy(node);
        return ast_create_error(assign, "Expected '=' or operator");
    }

    return node;
}

ANode* _field() {
    // ident
    ANode* field = ast_create(N_DOT);

    Vector* fields = vector(sizeof(ANode*), NULL, NULL);
    ANode* left = _ident();
    vecpush(fields, &left);
    // .
    Token* curr = _look_n(0);
    while (curr->type == DOT) {
        _eat_curr();

        ANode* next = _ident();
        vecpush(fields, &next);

        curr = _look_n(0);
    }

    field->node.dot.fields = fields;
    field->row = left->row;
    field->col = left->col;

    return field;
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

    char* oper = _read_value(curr->value);
    while (curr->type == OPERATOR) {
        oper = _read_value(curr->value);
        if (strcmp(oper, "+") != 0 && 
            strcmp(oper, "-") != 0 && 
            strcmp(oper, "or") != 0)
            break;

        ANode* bin = ast_create(N_BINOP);

        bin->row = curr->row;
        bin->col = curr->col;
        bin->node.binop.left = left;
        bin->node.binop.op = _operator();
        bin->node.binop.right = _expr1();
        left = bin;

        curr = _look_n(0);
    }

    return left;
}

ANode* _expr1() { 
    ANode* left = _unar();
    Token* curr = _look_n(0);
    if (curr->type != OPERATOR)
        return left;

    char* oper = _read_value(curr->value);
    while (curr->type == OPERATOR) {
        oper = _read_value(curr->value);
        if (strcmp(oper, "+") == 0 || 
            strcmp(oper, "-") == 0 || 
            strcmp(oper, "or") == 0)
            break;

        ANode* bin = ast_create(N_BINOP);

        bin->row = curr->row;
        bin->col = curr->col;
        bin->node.binop.left = left;
        bin->node.binop.op = _operator();
        bin->node.binop.right = _unar();
        left = bin;

        curr = _look_n(0);
    }

    return left;
}

ANode* _unar() {
    Token* curr = _look_n(0);
    if (curr->type != OPERATOR)
        return _term();

    char* value = _read_value(curr->value);

    ANode* unar = ast_create(N_UNAR);
    unar->row = curr->row;
    unar->col = curr->col;

    if (strcmp(value, "not") == 0 || strcmp(value, "-") == 0) {
        unar->node.unar.op = _operator();
        unar->node.unar.term = _term();
    }
    else {
        ast_destroy(unar);
        return ast_create_error(curr, "Expected unar operator");
    }

    return unar;
}

ANode* _term() {
    Token* curr = _look_n(0);

    // field
    if (curr->type == IDENT && _look_n(1)->type == DOT)
        return _field();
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
            ast_destroy(node);
            return ast_create_error(curr, "Expected ')'");
        }
        return node;
    }
    // []
    else if (curr->type == S_BRACKET_L) {
        ANode* list = ast_create(N_LIST);
        list->row = curr->row;
        list->col = curr->col;

        _eat_curr(); // [
        list->node.list.elements = _list();
        Token* curr = _eat_curr(); // ]
        if (curr->type != S_BRACKET_R) {
            ast_destroy(list);
            return ast_create_error(curr, "Expected ']'");
        }

        return list;
    }
    else
        return ast_create_error(curr, "Expected term");
}

ANode* _call() {
    ANode* call = ast_create(N_CALL);
    ANode* ident = _ident();

    call->node.call.ident = ident;
    call->row = ident->row;
    call->col = ident->col;

    Token* left = _eat_curr(); // (
    if (left->type != R_BRACKET_L) {
        ast_destroy(call);
        return ast_create_error(left, "Expected '('");
    }

    call->node.call.args = _args();

    Token* right = _eat_curr(); // )
    if (right->type != R_BRACKET_R) {
        ast_destroy(call);
        return ast_create_error(right, "Expected ')'");
    }

    return call;
}

Vector* _args() {
    Vector* args = vector(sizeof(ANode*), NULL, NULL);
    // (
    Token* curr = _look_n(0);
    if (curr->type == R_BRACKET_R)
        return args;
    // Check for assignment
    if (curr->type != IDENT || _look_n(1)->type != ASSIGN) {
        ANode* error = ast_create_error(curr, "Expected argument");
        vecpush(args, &error);
        return args;
    }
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
    ANode* arg = _unar();
    vecpush(elements, &arg);
    // , term
    curr = _look_n(0);
    while (curr->type == COMMA) {
        _eat_curr(); // ,
        arg = _unar();
        vecpush(elements, &arg);
        curr = _look_n(0);
    }

    return elements;
}

ANode* _ident() {
    Token* curr = _eat_curr();
    if (curr->type != IDENT)
        return ast_create_error(curr, "Expected ident");

    ANode* ident = ast_create(N_IDE);
    ident->node.ident.value = _get_value(curr->value);
    ident->row = curr->row;
    ident->col = curr->col;

    return ident;
}

ANode* _number() {
    Token* curr = _eat_curr();
    if (curr->type != NUMBER)
        return ast_create_error(curr, "Expected number");

    char* value = _read_value(curr->value);
    int int_value = 0;

    // true -> 1 | false -> 0
    if (strcmp("True", value) == 0)
        int_value = 1;
    else if (strcmp("False", value) == 0)
        int_value = 0;
    else
        int_value = atoi(value);

    ANode* number = ast_create(N_NUM);
    number->node.number.value = int_value;
    number->row = curr->row;
    number->col = curr->col;
    
    return number;
}

ANode* _string() {
    Token* curr = _eat_curr();
    if (curr->type != STRING)
        return ast_create_error(curr, "Expected string");

    ANode* string = ast_create(N_STR);
    string->node.string.value = _get_value(curr->value);
    string->row = curr->row;
    string->col = curr->col;
    
    return string;
}

char* _operator() {
    Token* oper = _eat_curr();

    return _get_value(oper->value);
}