#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"

// if + list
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
// for + call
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
// operator priority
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
// if + eol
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
// tabs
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
// assign error
void test_parser_6(void) {
    // Arrange
    char* str = "app = ";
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
// if error
void test_parser_7(void) {
    // Arrange
    char* str = "if a <  7\n\tvar = 3";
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
// pass
void test_parser_8(void) {
    // Arrange
    char* str = "if a < 7:\n\tpass";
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
// mul/div over add/sub
void test_parser_9(void) {
    // Arrange
    char* str = "number = 2+3*7-4/2";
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