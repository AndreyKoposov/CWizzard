#define _DEFAULT_SOURCE

#include <time.h>
#include <string.h>

#include "reader.h"
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "resolver.h"
#include "translater.h"
#include "printer.h"
#include "validator.h"


void _parse_env(int i, int argc, char* argv[], Vector* env) {
    for (; i < argc; i++) {
        char* entry = argv[i];
        char* del = strstr(entry, "=");
        *del = '\0';

        char* name = entry;
        char* value = del+1;
    
        Value val = {0};
        val.type = V_STRING;
        val.data.str = strdup(value);

        Var var = {0};
        var.name = strdup(name);
        var.value = val;

        vecpush(env, &var);
    }
}

void _parse_args(int argc, char* argv[], char** target, bool* dry_run, Verbose* verbose, Vector* env) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--verbose") == 0) {
            if (strcmp(argv[i+1], "err") == 0)
                *verbose = M_ERROR;
            else if (strcmp(argv[i+1], "info") == 0)
                *verbose = M_INFO;
            else if (strcmp(argv[i+1], "quiet") == 0)
                *verbose = M_QUIET;
            else if (strcmp(argv[i+1], "warn") == 0)
                *verbose = M_WARNING;
            else {
                printf("usage: cwzrd <target> [--verbose <mode>] [--dry-run] [--env <name=value>]\n");
                exit(1);
            }
            i++;
        }
        else if (strcmp(argv[i], "--dry-run") == 0)
            *dry_run = true;
        else if (strcmp(argv[i], "--env") == 0)
            _parse_env(i+1, argc, argv, env);
        else
            *target = argv[i];
    }
}

void _error_summary() {
    printer_summary();
    exit(1);
}

int main(int argc, char* argv[]) {
    float total_time = 0;
    char* target;
    bool dry_run = false;
    Verbose verbose = M_WARNING;
    Vector* env = vector(sizeof(Var), NULL, NULL);

    _parse_args(argc, argv, &target, &dry_run, &verbose, env);

    printer_set_mode(verbose);

    // read file
    char* data = reader_read_file("cwzrd.py");

    // lexer
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    clock_t start = clock();
    lexer_parse(data, tokens);
    clock_t end = clock();
    float seconds = (float)(end - start) / CLOCKS_PER_SEC;
    total_time += seconds;
    printf("Lexer...\t%f\n", seconds);

    // parser
    start = clock();
    ANode* ast = parser_parse(tokens);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    total_time += seconds;
    printf("Parser...\t%f\n", seconds);

    lexer_destroy_tokens(tokens);

    // interpreter
    start = clock();
    Graph* graph = interpret(ast, env);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    total_time += seconds;
    printf("Interpreter...\t%f\n", seconds);

    if (!graph)
        _error_summary();

    // validator
    start = clock();
    int is_valid = validate(graph);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    total_time += seconds;
    printf("Validator...\t%f\n", seconds);

    if (is_valid != 0)
        _error_summary();

    // resolver
    start = clock();
    int status = resolve(graph);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    total_time += seconds;
    printf("Resolver...\t%f\n", seconds);

    ast_destroy(ast);

    if (status == -1)
        _error_summary();

    // translater
    start = clock();
    Vector* commands = translate(graph, graph);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    total_time += seconds;
    printf("Translater...\t%f\n", seconds);
    printf("===========================\n");
    printf("Total...\t%f\n", total_time);

    graph_free(graph);
    for (size_t i = 0; i < vecsize(commands); i++) {
        char* cmd = *(char**)vecat(commands, i);
        printf("%s\n", cmd);
        free(cmd);
    }
    vecdes(commands);
    vecdes(env);

    printer_summary();

    return 0;
}