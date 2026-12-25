#ifndef AST_H
#define AST_H

#include <stdio.h>
#include "cstructsv2/structs/vector.h"

#include "tokens.h"


typedef enum node_type {
    N_NUM, N_STR, N_IDE, N_BINOP, N_UNAR,
    N_ASSIGN, N_PROG, N_DOT, N_ERROR,
    N_IF, N_FOR, N_PASS, N_CALL, N_LIST
} NodeType;

typedef struct node {
    NodeType type;
    size_t row;
    size_t col;
    union {
        struct { Vector* children; } program;
        struct { struct node* name; struct node* value; } assign;
        struct { struct node* left; char* op; struct node* right; } binop;
        struct { struct node* term; char* op; } unar;
        struct { Vector* fields; } dot;

        struct { struct node* cond; Vector* body; Vector* else_body; } if_stmt;
        struct { struct node* ident; struct node* expr; Vector* body; } for_stmt;

        struct { struct node* ident; Vector* args; } call;
        struct { Vector* elements; } list;

        struct { int   value; } number;
        struct { char* value; } ident;
        struct { char* value; } string;
        struct { char msg[64]; } error;
        struct { void* pass; } pass;
    } node;
} ANode;

ANode* ast_create_error(Token* token, char* msg);
ANode* ast_create(NodeType type);
ANode* ast_deepcopy_field(ANode* field);
void ast_print(FILE*, ANode* head, int offset);
void ast_destroy(ANode* head);


#endif