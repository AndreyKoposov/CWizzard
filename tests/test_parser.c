#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"


int test_num = 1;

FILE* _open_parser_file() {
    return fopen("parser.txt", "a");
}

void _write_parser_file(FILE* file, char* str, ANode* ast) {
    fprintf(file, "\nTEST #%d\n===\n%s", test_num, str);
    ast_print(file, ast, 0);
    fprintf(file, "===\n");
    test_num++;
}

// if + list
void test_parser_1(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a < 2:\n\tapp = exe(dir=\"src\", deps=[\"mylib\", \"mylib2\"])\nmylib = lib\nversion = [3,6,8]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// for + call
void test_parser_2(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "for file in \"my/dir/\":\n\tnewFile = call(file=file)\napp = exe()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// operator priority
void test_parser_3(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "number = 2+3*7";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// if + eol
void test_parser_4(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if num <= 7:\n\tapp = exe()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// tabs
void test_parser_5(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if num <= true:\n\tif ver >= false:\n\t\tapp = cal()\n\tlib = lib()\nlib2 = lib()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// assign error
void test_parser_6(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "app = ";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// if error
void test_parser_7(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a <  7\n\tvar = 3";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// pass
void test_parser_8(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a < 7:\n\tpass";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// mul/div over add/sub
void test_parser_9(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "number = 2+3*7-4/2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// comparison operators
void test_parser_10(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a == b:\n\tx = 1";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// logical and/or
void test_parser_11(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a or b and c:\n\tx = 1";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// if-else
void test_parser_12(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a < 2:\n\tx = 1\nelse:\n\tx = 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// if-else with multiple statements in both branches
void test_parser_13(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a < 2:\n\tx = 1\n\ty = 2\nelse:\n\tx = 3\n\ty = 4";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// nested if-else
void test_parser_14(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a:\n\tif b:\n\t\tx = 1\n\telse:\n\t\tx = 2\nelse:\n\tx = 3";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// nested for
void test_parser_15(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "for a in \"x\":\n\tfor b in \"y\":\n\t\tx = 1";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// nested lists
void test_parser_16(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "x = [[1, 2], [3, 4], []]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// nested calls
void test_parser_17(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "x = foo(a=bar(x=1), b=baz(y=2))";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// chained dots
void test_parser_18(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "a.b.c.d = x";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// empty lines between statements
void test_parser_19(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "a = 1\n\n\nb = 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// error: if without body
void test_parser_20(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a < 2:\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}

// unar
void test_parser_21(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if not x:\n\tb = -3";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// multiline args and list
void test_parser_22(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "list = [\n\tel1,\n\tel2]\na = fun(\n\targ1=1,\n\targ2=2\n)";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// for with expr
void test_parser_23(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "for a in files():\n\ta = filter()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// error: for without 'in'
void test_parser_24(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "for f \"dir\":\n\tx = 1";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// error: if without body
void test_parser_25(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "if a == 2:\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// error: unclosed parenthesis
void test_parser_26(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "x = (1 + 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// error: call without closing paren
void test_parser_27(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "x = foo(1, 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// field in expr
void test_parser_28(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "app.deps = lib.version + 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}
// increment
void test_parser_29(void) {
    // Arrange
    FILE* file = _open_parser_file();
    char* str = "app = exe(name=\"app1\")\napp.name + \"test\"\nvar = app.name";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    _write_parser_file(file, str, ast);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
    fclose(file);
}