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
    char* str = "app = exe(\n"
                "\tname=\"app_1\",\n"
                "\tsources=[\"example_src\"],\n"
                "\tincludes=[\"include\"],\n"
                "\tcflags=[\"-g\"]\n"
                "\n)";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Vector* graph = interpret(ast);

    // Act
    int status = resolve(graph);

    // Assert
    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(graph), 5);
    graph_print(graph);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}