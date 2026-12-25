#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"
#include "interpreter.h"


// Basic
void test_interpreter_1(void) {
    // Arrange
    char* str = "x = -3 + 3 + 2\nstr = \"test_string\"\ny = x + 1\n"
                "l = [1, x, y, (3+7), [3, 5]]\napp = exe(name=\"appname\")"
                "app.name = \"anothername\"\nz = 3 / 3 - 7 * 8\nconcat = \"str1\" + \"str2\""
                "dir = \"dir1\" / \"dir2\"\nbool1 = not 1\nbool1 = x == 2\ncmp = \"1.0.17\" < \"1.2.1\"\n"
                "apps = [app]\napp.name = \"newname\"\napp.name = str\nvar = true and 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// if
void test_interpreter_2(void) {
    // Arrange
    char* str = "a = 2\nb = 3\nif a > b:\n\tapp = exe(name=\"newapp\")\nelse:\n\tapp = exe(name=\"another name\")\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// for + list sum
void test_interpreter_3(void) {
    // Arrange
    char* str = "list1 = [1,2]\nlist1 = [3,4]\nstr1 = \"hello\"\nstr1 = \"world\""
                "app = exe(name=\"app1\")\nlib = exe(name=\"app2\")\n"
                "\nsum = [1,2,[8,9]] + [4,5,[7]]\nfor i in 5:\n\tb = i";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// deep copies
void test_interpreter_4(void) {
    // Arrange
    char* str = "list1 = [1,2,3]\nlist2 = list1\nlist2 = list2 + [4,5,6]\nlist3 = list1\n"
                "list4 = [9, 0, 10, list1, \"element\"]\nfor el in list4:\n\tb = el\ntest = el";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// errors
void test_interpreter_5(void) {
    // Arrange
    char* str = "x = 3\nx = 37 and \"string\"\nt = \ng = $\nvar = "
                "(3 + 8\t\n = 4)\nfor a in 5\n\tc = 7\nif a == :\n\tc = 17\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// deps
void test_interpreter_6(void) {
    // Arrange
    char* str = "lib1 = exe(name=\"lib1\")\nlib2 = exe(name=\"lib2\")\napp = exe(name=\"app\")\napp.deps = [lib1, lib2]"
                "\nnewapp = exe(\nname=\"newname\",\ndeps=[lib1, lib2]\n)";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    graph_print(graph);
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        vecdes(t->deps);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// field as expr
void test_interpreter_7(void) {
    // Arrange
    char* str = "lib = exe(name=\"lib_name\")\nname = lib.name + \"postfix\"\nlist = lib.deps + [1, 2, 3]\n"
                "lib.name = lib.name + \"_1\"\nanother_lib = lib";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    graph_print(graph);
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// increment
void test_interpreter_8(void) {
    // Arrange
    char* str = "app = exe(name=\"app1\")\napp.name + \"test\"\nvar = app.name";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    graph_print(graph);
    for (size_t i = 0; i < vecsize(graph); i++) {
        Target* t = *(Target**)vecat(graph, i);
        free(t->name);
        free(t);
    }
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}