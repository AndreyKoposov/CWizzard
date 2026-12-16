#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"


void test_parser_1(void) {
    // Arrange
    char* str = "app.conf = (10-3)+4\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);

    // Act
    ANode* ast = parser_parse(tokens);

    // Assert
    CU_ASSERT_PTR_NOT_NULL(ast);

    ast_print(ast);

    // Clean up
    free(ast);
    vecdes(tokens);
}