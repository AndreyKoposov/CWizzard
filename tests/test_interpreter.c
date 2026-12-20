#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"
#include "interpreter.h"


void test_interpreter_1(void) {
    // Arrange
    char* str = "x = -3 + 3 + 2\nstr = \"test_string\"\ny = x + 1\nl = [1, x, y, (3+7), [3, 5]]\napp = exe(name=\"new_app\")";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Vector* graph = interpret(ast);

    // Assert

    // Clean up
    vecdes(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}