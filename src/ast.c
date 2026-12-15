#include "ast.h"


ANode* ast_create() {
    ANode* head = (ANode*)malloc(sizeof(ANode));
    if (!head) return NULL;

    head->type = N_PROG;

    return head;
}