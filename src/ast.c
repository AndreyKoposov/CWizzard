#include <stdio.h>
#include <cstructsv2/structs/list.h>

#include "ast.h"


ANode* ast_create() {
    ANode* head = (ANode*)malloc(sizeof(ANode));
    if (!head) return NULL;

    head->type = N_PROG;

    return head;
}

void ast_print(ANode* head) {
    Vector* children = head->node.program.children;
    List* queue = list(sizeof(ANode*), NULL, NULL);

    for (size_t i = 0; i < vecsize(children); i++) {
        ANode* child = *(ANode**)vecat(children, i);
        listpushb(queue, &child);
    }
    printf("\n\nprogram~");

    ANode* node;
    while (listsize(queue) > 0) {
        listpopf(queue, &node);

        switch (node->type)
        {
        case N_ASSIGN:
            printf("Assign~");
            listpushb(queue, &node->node.assign.name);
            listpushb(queue, &node->node.assign.value);
            break;
        case N_BINOP:
            printf("BINOP %s~", node->node.binop.op);
            listpushb(queue, &node->node.binop.left);
            listpushb(queue, &node->node.binop.right);
            break;
        case N_DOT:
            printf("DOT~");
            listpushb(queue, &node->node.dot.value);
            listpushb(queue, &node->node.dot.field);
            break;
        case N_IF:
            printf("IF~");
            for (size_t i = 0; i < vecsize(node->node.if_stmt.body); i++) {
                ANode** stmt = vecat(node->node.if_stmt.body, i);
                listpushb(queue, stmt);
            }
            for (size_t i = 0; i < vecsize(node->node.if_stmt.else_body); i++) {
                ANode** stmt = vecat(node->node.if_stmt.else_body, i);
                listpushb(queue, stmt);
            }
            listpushb(queue, &node->node.if_stmt.cond);
            break;
        case N_CALL:
            printf("CALL~");
            listpushb(queue, &node->node.call.ident);
            for (size_t i = 0; i < vecsize(node->node.call.args); i++) {
                ANode** stmt = vecat(node->node.call.args, i);
                listpushb(queue, stmt);
            }
            break;
        case N_LIST:
            printf("LIST~");
            for (size_t i = 0; i < vecsize(node->node.list.elements); i++) {
                ANode** stmt = vecat(node->node.list.elements, i);
                listpushb(queue, stmt);
            }
            break;
        case N_FOR:
            printf("FOR~");
            for (size_t i = 0; i < vecsize(node->node.for_stmt.body); i++) {
                ANode** stmt = vecat(node->node.for_stmt.body, i);
                listpushb(queue, stmt);
            }
            listpushb(queue, &node->node.for_stmt.ident);
            listpushb(queue, &node->node.for_stmt.string);
            break;
        case N_IDE:
            printf("%s~", node->node.ident.value);
            break;
        case N_NUM:
            printf("%d~", node->node.number.value);
            break;
        case N_STR:
            printf("%s~", node->node.string.value);
            break;
        case N_ERROR:
            printf("%s~", node->node.error.msg);
            break;
        
        default:
            break;
        }
    }

    listdes(queue);
}

void ast_destroy(ANode* head) {
    Vector* stack = vector(sizeof(ANode*), NULL, NULL);

    for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
        ANode** child = vecat(head->node.program.children, i);
        vecpush(stack, child);
    }

    ANode* node;
    while (vecsize(stack) > 0) {
        vecpop(stack, &node);

        switch (node->type)
        {
        case N_ASSIGN:
            vecpush(stack, &node->node.assign.name);
            vecpush(stack, &node->node.assign.value);
            free(node);
            break;
        case N_BINOP:
            vecpush(stack, &node->node.binop.left);
            vecpush(stack, &node->node.binop.right);
            free(node);
            break;
        case N_DOT:
            vecpush(stack, &node->node.dot.value);
            vecpush(stack, &node->node.dot.field);
            free(node);
            break;
        case N_IF:
            for (size_t i = 0; i < vecsize(node->node.if_stmt.body); i++) {
                ANode** stmt = vecat(node->node.if_stmt.body, i);
                vecpush(stack, stmt);
            }
            for (size_t i = 0; i < vecsize(node->node.if_stmt.else_body); i++) {
                ANode** stmt = vecat(node->node.if_stmt.else_body, i);
                vecpush(stack, stmt);
            }
            vecpush(stack, &node->node.if_stmt.cond);
            
            vecdes(node->node.if_stmt.body);
            vecdes(node->node.if_stmt.else_body);
            free(node);
            break;
        case N_CALL:
            vecpush(stack, &node->node.call.ident);
            for (size_t i = 0; i < vecsize(node->node.call.args); i++) {
                ANode** stmt = vecat(node->node.call.args, i);
                vecpush(stack, stmt);
            }

            vecdes(node->node.call.args);
            free(node);
            break;
        case N_LIST:
            for (size_t i = 0; i < vecsize(node->node.list.elements); i++) {
                ANode** stmt = vecat(node->node.list.elements, i);
                vecpush(stack, stmt);
            }

            vecdes(node->node.list.elements);
            free(node);
            break;
        case N_FOR:
            for (size_t i = 0; i < vecsize(node->node.for_stmt.body); i++) {
                ANode** stmt = vecat(node->node.for_stmt.body, i);
                vecpush(stack, stmt);
            }
            vecpush(stack, &node->node.for_stmt.ident);
            vecpush(stack, &node->node.for_stmt.string);

            vecdes(node->node.for_stmt.body);
            free(node);
            break;
        case N_IDE:
            free(node);
            break;
        case N_NUM:
            free(node);
            break;
        case N_STR:
            free(node);
            break;
        case N_ERROR:
            free(node);
            break;
        case N_PASS:
            free(node);
            break;
        
        default:
            break;
        }
    }
    vecdes(stack);
    vecdes(head->node.program.children);
    free(head);
}