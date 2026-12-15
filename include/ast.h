#ifndef AST_H
#define AST_H

#include <stdlib.h>
#include "cstructsv2/structs/vector.h"


typedef enum node_type {
    N_NUM, N_STR, N_IDE, N_BINOP, N_ASSIGN, N_PROG
} NodeType;

typedef struct node {
    NodeType type;
    union {
        struct { char* name; Vector* children; } program;
        struct { char* name; struct node* value; } assign;
        struct { struct node* left; char* op; struct node* right; } binop;
        struct { struct node* term_left; char* operator; struct node* right_left; } expr;
        struct { struct node* value; struct node* field; } dot;

        struct { char* value; } number;
        struct { char* value; } ident;
        struct { char* value; } string;
    } node;
} ANode;

ANode* ast_create() {
    ANode* head = (ANode*)malloc(sizeof(ANode));

    head->node.program.name = "program";
    head->type = N_PROG;

    return head;
}


#endif