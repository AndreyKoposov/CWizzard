#include <stdio.h>
#include <cstructsv2/structs/list.h>

#include "ast.h"


void _print_prefix(int offset) {
    for (int i = 0; i < offset; i++)
        printf("--");
}

ANode* ast_create_error(Token* token, char* msg) {
    ANode* node = ast_create(N_ERROR);
    snprintf(node->node.error.msg, 64, "Error at line: %ld, %s", token->row, msg);

    return node;
}

ANode* ast_create(NodeType type) {
    ANode* head = (ANode*)malloc(sizeof(ANode));
    if (!head) return NULL;

    head->type = type;
    head->row = 1;
    head->col = 1;

    return head;
}

void ast_print(ANode* node, int offset) {
    _print_prefix(offset);

    switch (node->type)
    {
    case N_PROG:
        printf("\nProgram\n");
        for (size_t i = 0; i < vecsize(node->node.program.children); i++) {
            ANode* child = *(ANode**)vecat(node->node.program.children, i);
            ast_print(child, 1+offset);
        }
        break;
    case N_ASSIGN:
        printf("Assign\n");
        ast_print(node->node.assign.name, 1+offset);
        ast_print(node->node.assign.value, 1+offset);
        break;
    case N_BINOP:
        printf("BINOP(%s)\n", node->node.binop.op);
        ast_print(node->node.binop.left, 1+offset);
        ast_print(node->node.binop.right, 1+offset);
        break;
    case N_UNAR:
        printf("UNAR(%s)\n", node->node.unar.op);
        ast_print(node->node.unar.term, 1+offset);
        break;
    case N_DOT:
        printf("DOT\n");
        ast_print(node->node.dot.value, 1+offset);
        ast_print(node->node.dot.field, 1+offset);
        break;
    case N_IF:
        printf("IF\n");
        ast_print(node->node.if_stmt.cond, 1+offset);
        for (size_t i = 0; i < vecsize(node->node.if_stmt.body); i++) {
            ANode** stmt = vecat(node->node.if_stmt.body, i);
            ast_print(*stmt, 1+offset);
        }
        for (size_t i = 0; i < vecsize(node->node.if_stmt.else_body); i++) {
            ANode** stmt = vecat(node->node.if_stmt.else_body, i);
            ast_print(*stmt, 1+offset);
        }
        break;
    case N_CALL:
        printf("CALL\n");
        ast_print(node->node.call.ident, 1+offset);
        for (size_t i = 0; i < vecsize(node->node.call.args); i++) {
            ANode** stmt = vecat(node->node.call.args, i);
            ast_print(*stmt, offset+1);
        }
        break;
    case N_LIST:
        printf("LIST\n");
        for (size_t i = 0; i < vecsize(node->node.list.elements); i++) {
            ANode** stmt = vecat(node->node.list.elements, i);
            ast_print(*stmt, 1+offset);
        }
        break;
    case N_FOR:
        printf("FOR\n");
        ast_print(node->node.for_stmt.ident, 1+offset);
        ast_print(node->node.for_stmt.string, 1+offset);
        for (size_t i = 0; i < vecsize(node->node.for_stmt.body); i++) {
            ANode** stmt = vecat(node->node.for_stmt.body, i);
            ast_print(*stmt, 1+offset);
        }
        break;
    case N_IDE:
        printf("%s\n", node->node.ident.value);
        break;
    case N_NUM:
        printf("%d\n", node->node.number.value);
        break;
    case N_STR:
        printf("%s\n", node->node.string.value);
        break;
    case N_ERROR:
        printf("%s\n", node->node.error.msg);
        break;
    case N_PASS:
        printf("pass\n");
        break;
    
    default:
        break;
    }
}

void ast_destroy(ANode* head) {
    if (!head) return;

    Vector* stack = vector(sizeof(ANode*), NULL, NULL);
    vecpush(stack, &head);

    ANode* node;
    while (vecsize(stack) > 0) {
        vecpop(stack, &node);

        switch (node->type)
        {
        case N_PROG:
            for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
                ANode** child = vecat(head->node.program.children, i);
                vecpush(stack, child);
            }
            vecdes(head->node.program.children);
            free(node);
            break;
        case N_ASSIGN:
            vecpush(stack, &node->node.assign.name);
            vecpush(stack, &node->node.assign.value);
            free(node);
            break;
        case N_BINOP:
            vecpush(stack, &node->node.binop.left);
            vecpush(stack, &node->node.binop.right);
            free(node->node.binop.op);
            free(node);
            break;
        case N_UNAR:
            vecpush(stack, &node->node.unar.term);
            free(node->node.unar.op);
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
            free(node->node.ident.value);
            free(node);
            break;
        case N_NUM:
            free(node);
            break;
        case N_STR:
            free(node->node.string.value);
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
}