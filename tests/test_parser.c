#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"


void test_parser_1(void) {
    // Arrange
    char* str = "if a < 2:\n\tapp = exe(dir=\"src\", deps=[\"mylib\", \"mylib2\"])\nmylib = lib\nversion = [3,6,8]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    ast_print(ast, 0);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}

void test_parser_2(void) {
    // Arrange
    char* str = "for file in \"my/dir/\":\n\tnewFile = call(file=file)\napp = exe()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    ast_print(ast, 0);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}

void test_parser_3(void) {
    // Arrange
    char* str = "number = 2+3*7";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    ast_print(ast, 0);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}

void test_parser_4(void) {
    // Arrange
    char* str = "if num <= 7:\n\tapp = exe()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    ast_print(ast, 0);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}

void test_parser_5(void) {
    // Arrange
    char* str = "if num <= true:\n\tif ver >= false:\n\t\tapp = cal()\n\tlib = lib()\nlib2 = lib()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    ast_print(ast, 0);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}