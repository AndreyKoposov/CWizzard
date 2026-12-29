#include <CUnit/Basic.h>
#include <cstructsv2/structs/vector.h>

#include "resolver.h"
#include "tokens.h"
#include "ast.h"
#include "graph.h"
#include "parser.h"
#include "lexer.h"
#include "interpreter.h"


void test_resolver_sources(void) {
    // Arrange
    char* str = "app = exe(name=\"app_1\", sources=[\"example_src\"])\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Vector* graph = interpret(ast);

    // Act
    int status = resolve(graph);

    // Assert
    CU_ASSERT_EQUAL(status, 0);
    Target* t = *(Target**)vecat(graph, 0);
    for (size_t i = 0; i < vecsize(t->inputs); i++) {
        char* input = *(char**)vecat(t->inputs, i);
        printf("\n%s, ", input);
    }

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}