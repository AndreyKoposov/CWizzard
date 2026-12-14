#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "lexer.h"


void test_1(void) {
    // Arrange
    char* str = "app = exe()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 6);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);
    //CU_ASSERT_STRING_EQUAL(vectoarr(token1.value), "app");

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);
    CU_ASSERT_PTR_NULL(token2.value);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);
    //CU_ASSERT_STRING_EQUAL(vectoarr(token3.value), "exe");

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, R_BRACKET_L);
    CU_ASSERT_PTR_NULL(token4.value);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, R_BRACKET_R);
    CU_ASSERT_PTR_NULL(token5.value);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, EOI);
    CU_ASSERT_PTR_NULL(token6.value);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}