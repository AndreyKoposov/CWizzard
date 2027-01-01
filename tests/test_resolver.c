#include <CUnit/Basic.h>
#include <cstructsv2/structs/vector.h>

#include "resolver.h"
#include "tokens.h"
#include "ast.h"
#include "graph.h"
#include "parser.h"
#include "lexer.h"
#include "interpreter.h"
#include "translater.h"


void _btree_print(void* dir, void* ctx) {
    (void)ctx;

    printf(" %s", *(char**)dir);
}

void test_resolver_sources(void) {
    // Arrange
    char* str = "app = exe(\n"
                "\tname=\"app_1\",\n"
                "\tsources=[\"example\"],\n"
                "\tincludes=[\"include\"],\n"
                "\tcflags=[\"-g\", \"-O0\"],\n"
                "\tbuild=\"build\"\n"
                ")\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Graph* graph = interpret(ast);

    // Act
    int status = resolve(graph);
    Vector* commands = translate(graph, graph);

    // Assert
    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(graph->nodes), 5);
    graph_print(graph);
    for (size_t i = 0; i < vecsize(commands); i++) {
        char* cmd = *(char**)vecat(commands, i);
        printf("\n%s", cmd);
        free(cmd);
    }
    btreefor(graph->dirs, _btree_print, NULL);
    // Clean up
    vecdes(commands);
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}