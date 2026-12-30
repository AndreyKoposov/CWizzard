#include <stdio.h>
#include <string.h>
#include <cstructsv2/structs/list.h>

#include "ast.h"


void _print_prefix(FILE* file, int offset) {
    for (int i = 0; i < offset; i++)
        fprintf(file, "--");
}

ANode* ast_create_error(Token* token, char* msg) {
    ANode* node = ast_create(N_ERROR);
    node->row = token->row;
    node->col = token->col;
    snprintf(node->node.error.msg, 64, "%s", msg);

    return node;
}

ANode* ast_create(NodeType type) {
    ANode* head = (ANode*)malloc(sizeof(ANode));
    if (!head) return NULL;

    memset(head, 0, sizeof(ANode));

    head->type = type;
    head->row = 1;
    head->col = 1;

    return head;
}

ANode* ast_deepcopy_field(ANode* field) {
    ANode* field_copy = ast_create(N_DOT);
    field_copy->node.dot.fields = vector(sizeof(ANode*), NULL, NULL);

    // field copy
    for (size_t i = 0; i < vecsize(field->node.dot.fields); i++) {
        ANode* node = *(ANode**)vecat(field->node.dot.fields, i);
        // copy text
        char* text = node->node.ident.value;
        char* text_copy = malloc(strlen(text)+1);
        strcpy(text_copy, text);
        // copy ident node
        ANode* new = ast_create(N_IDE);
        new->node.ident.value = text_copy;
        // push
        vecpush(field_copy->node.dot.fields, &new);
    }

    return field_copy;
}

void ast_print(FILE* file, ANode* node, int offset) {
    _print_prefix(file, offset);

    switch (node->type)
    {
    case N_PROG:
        fprintf(file, "\nProgram\n");
        for (size_t i = 0; i < vecsize(node->node.program.children); i++) {
            ANode* child = *(ANode**)vecat(node->node.program.children, i);
            ast_print(file, child, 1+offset);
        }
        break;
    case N_ASSIGN:
        fprintf(file, "Assign\n");
        ast_print(file, node->node.assign.name, 1+offset);
        ast_print(file, node->node.assign.value, 1+offset);
        break;
    case N_BINOP:
        fprintf(file, "BINOP(%s)\n", node->node.binop.op);
        ast_print(file, node->node.binop.left, 1+offset);
        ast_print(file, node->node.binop.right, 1+offset);
        break;
    case N_UNAR:
        fprintf(file, "UNAR(%s)\n", node->node.unar.op);
        ast_print(file, node->node.unar.term, 1+offset);
        break;
    case N_DOT:
        fprintf(file, "DOT\n");
        for (size_t i = 0; i < vecsize(node->node.dot.fields); i++) {
            ANode** field = vecat(node->node.dot.fields, i);
            ast_print(file, *field, offset+1);
        }
        break;
    case N_IF:
        fprintf(file, "IF\n");
        ast_print(file, node->node.if_stmt.cond, 1+offset);
        for (size_t i = 0; i < vecsize(node->node.if_stmt.body); i++) {
            ANode** stmt = vecat(node->node.if_stmt.body, i);
            ast_print(file, *stmt, 1+offset);
        }
        for (size_t i = 0; i < vecsize(node->node.if_stmt.else_body); i++) {
            ANode** stmt = vecat(node->node.if_stmt.else_body, i);
            ast_print(file, *stmt, 1+offset);
        }
        break;
    case N_CALL:
        fprintf(file, "CALL\n");
        ast_print(file, node->node.call.ident, 1+offset);
        for (size_t i = 0; i < vecsize(node->node.call.args); i++) {
            ANode** stmt = vecat(node->node.call.args, i);
            ast_print(file, *stmt, offset+1);
        }
        break;
    case N_LIST:
        fprintf(file, "LIST\n");
        for (size_t i = 0; i < vecsize(node->node.list.elements); i++) {
            ANode** stmt = vecat(node->node.list.elements, i);
            ast_print(file, *stmt, 1+offset);
        }
        break;
    case N_FOR:
        fprintf(file, "FOR\n");
        ast_print(file, node->node.for_stmt.ident, 1+offset);
        ast_print(file, node->node.for_stmt.expr, 1+offset);
        for (size_t i = 0; i < vecsize(node->node.for_stmt.body); i++) {
            ANode** stmt = vecat(node->node.for_stmt.body, i);
            ast_print(file, *stmt, 1+offset);
        }
        break;
    case N_IDE:
        fprintf(file, "%s\n", node->node.ident.value);
        break;
    case N_NUM:
        fprintf(file, "%d\n", node->node.number.value);
        break;
    case N_STR:
        fprintf(file, "%s\n", node->node.string.value);
        break;
    case N_ERROR:
        fprintf(file, "%s\n", node->node.error.msg);
        break;
    case N_PASS:
        fprintf(file, "pass\n");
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
            if (head->node.program.children) {
                for (size_t i = 0; i < vecsize(head->node.program.children); i++) {
                    ANode** child = vecat(head->node.program.children, i);
                    vecpush(stack, child);
                }
                vecdes(head->node.program.children);
            }

            free(node);
            break;
        case N_ASSIGN:
            if (node->node.assign.name)
                vecpush(stack, &node->node.assign.name);
            if (node->node.assign.value)
                vecpush(stack, &node->node.assign.value);

            free(node);
            break;
        case N_BINOP:
            if (node->node.binop.left)
                vecpush(stack, &node->node.binop.left);
            if (node->node.binop.right)
                vecpush(stack, &node->node.binop.right);
            if (node->node.binop.op)
                free(node->node.binop.op);

            free(node);
            break;
        case N_UNAR:
            if (node->node.unar.term)
                vecpush(stack, &node->node.unar.term);
            if (node->node.unar.op)
                free(node->node.unar.op);

            free(node);
            break;
        case N_DOT:
            if (node->node.dot.fields) {
                for (size_t i = 0; i < vecsize(node->node.dot.fields); i++) {
                    ANode** field = vecat(node->node.dot.fields, i);
                    vecpush(stack, field);
                }
                vecdes(node->node.dot.fields);
            }

            free(node);
            break;
        case N_IF:
            if (node->node.if_stmt.body) {
                for (size_t i = 0; i < vecsize(node->node.if_stmt.body); i++) {
                    ANode** stmt = vecat(node->node.if_stmt.body, i);
                    vecpush(stack, stmt);
                }
                vecdes(node->node.if_stmt.body);
            }
            if (node->node.if_stmt.else_body) {
                for (size_t i = 0; i < vecsize(node->node.if_stmt.else_body); i++) {
                    ANode** stmt = vecat(node->node.if_stmt.else_body, i);
                    vecpush(stack, stmt);
                }
                vecdes(node->node.if_stmt.else_body);
            }
            if (node->node.if_stmt.cond)
                vecpush(stack, &node->node.if_stmt.cond);
            
            free(node);
            break;
        case N_CALL:
            if (node->node.call.ident)
                vecpush(stack, &node->node.call.ident);
            if (node->node.call.args) {
                for (size_t i = 0; i < vecsize(node->node.call.args); i++) {
                    ANode** stmt = vecat(node->node.call.args, i);
                    vecpush(stack, stmt);
                }
                vecdes(node->node.call.args);
            }

            free(node);
            break;
        case N_LIST:
            if (node->node.list.elements) {
                for (size_t i = 0; i < vecsize(node->node.list.elements); i++) {
                    ANode** stmt = vecat(node->node.list.elements, i);
                    vecpush(stack, stmt);
                }
                vecdes(node->node.list.elements);
            }

            free(node);
            break;
        case N_FOR:
            if (node->node.for_stmt.body) {
                for (size_t i = 0; i < vecsize(node->node.for_stmt.body); i++) {
                    ANode** stmt = vecat(node->node.for_stmt.body, i);
                    vecpush(stack, stmt);
                }
                vecdes(node->node.for_stmt.body);
            }
            if (node->node.for_stmt.ident)
                vecpush(stack, &node->node.for_stmt.ident);
            if (node->node.for_stmt.expr)
                vecpush(stack, &node->node.for_stmt.expr);

            free(node);
            break;
        case N_IDE:
            if (node->node.ident.value)
                free(node->node.ident.value);

            free(node);
            break;
        case N_NUM:
            free(node);
            break;
        case N_STR:
            if (node->node.string.value)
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