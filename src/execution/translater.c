#include <stdio.h>

#include "translater.h"
#include "graph.h"

#define MAX_CMD_LEN 4096


void _translate_node(Target* node, int* colors, Vector* commands) {
    if (colors[node->id] == 1)
        return;
    else
        colors[node->id] = 1;

    char* command = malloc(MAX_CMD_LEN);
    if (!command) exit(1);
    int total = 0;
    switch (node->kind)
    {
    case EXE:
        total += snprintf(command, MAX_CMD_LEN, "gcc");

        for (size_t i = 0; i < vecsize(node->cflags); i++) {
            char* arg = *(char**)vecat(node->cflags, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " %s", arg);
        }

        for (size_t i = 0; i < vecsize(node->includes); i++) {
            char* include = *(char**)vecat(node->includes, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " -I%s", include);
        }

        for (size_t i = 0; i < vecsize(node->inputs); i++) {
            char* input = *(char**)vecat(node->inputs, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " %s", input);
        }

        total += snprintf(command+total, MAX_CMD_LEN-total, " -o");

        for (size_t i = 0; i < vecsize(node->outputs); i++) {
            char* output = *(char**)vecat(node->outputs, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " %s", output);
        }

        break;
    
    case OBJ:
        total += snprintf(command, MAX_CMD_LEN, "gcc");

        for (size_t i = 0; i < vecsize(node->cflags); i++) {
            char* arg = *(char**)vecat(node->cflags, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " %s", arg);
        }

        for (size_t i = 0; i < vecsize(node->includes); i++) {
            char* include = *(char**)vecat(node->includes, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " -I%s", include);
        }

        for (size_t i = 0; i < vecsize(node->inputs); i++) {
            char* input = *(char**)vecat(node->inputs, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " %s", input);
        }

        total += snprintf(command+total, MAX_CMD_LEN-total, " -o");

        for (size_t i = 0; i < vecsize(node->outputs); i++) {
            char* output = *(char**)vecat(node->outputs, i);
            total += snprintf(command+total, MAX_CMD_LEN-total, " %s", output);
        }
        break;

    default:
        break;
    }

    vecpush(commands, &command);

    for (size_t i = 0; i < vecsize(node->deps); i++) {
        Target* next = *(Target**)vecat(node->deps, i);
        _translate_node(next, colors, commands);
    }
}

Vector* translate(Graph* graph, Graph* nodes) {
    Vector* commands = vector(sizeof(char*), NULL, NULL);
    int colors[vecsize(nodes->nodes)];

    for (size_t i = 0; i < vecsize(nodes->nodes); i++)
        colors[i] = 0;

    if (vecsize(nodes->nodes) > 0)
        _translate_node(*(Target**)vecat(nodes->nodes, 0), colors, commands);
    
    return commands;
}