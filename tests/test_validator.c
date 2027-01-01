#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"
#include "interpreter.h"
#include "printer.h"
#include "validator.h"


void test_validator_cycle(void) {
    // Arrange
    char* str = "app1 = exe(name=\"app1\")\napp2 = exe(name=\"app2\")\napp1.deps = [app2]\napp2.deps = [app1]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Graph* graph = interpret(ast, NULL);

    // Act
    int status = validate(graph);

    // Assert
    CU_ASSERT_EQUAL(status, -1);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
void test_validator_no_cycle(void) {
    // Arrange
    char* str = "app1 = exe(name=\"app1\")\napp2 = exe(name=\"app2\")\napp1.deps = [app2]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Graph* graph = interpret(ast, NULL);

    // Act
    int status = validate(graph);

    // Assert
    CU_ASSERT_EQUAL(status, 0);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
void test_validator_long_cycle(void) {
    // Arrange
    char* str = "app4 = exe(name=\"app4\")\n"
                "app3 = exe(name=\"app3\", deps=[app4])\n"
                "app2 = exe(name=\"app2\", deps=[app3])\n"
                "app1 = exe(name=\"app1\", deps=[app2])\n"
                "app4.deps = [app1]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Graph* graph = interpret(ast, NULL);

    // Act
    int status = validate(graph);

    // Assert
    CU_ASSERT_EQUAL(status, -1);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
void test_validator_duplicates(void) {
    // Arrange
    char* str = "app1 = exe(name=\"app1\")\n"
                "app2 = exe(name=\"app1\")\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);
    Graph* graph = interpret(ast, NULL);

    // Act
    int status = validate(graph);

    // Assert
    CU_ASSERT_EQUAL(status, -1);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}