#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "lexer.h"


// Simple test
void test_1(void) {
    // Arrange
    char* str = "app = exe()";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 6);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);
    char* value1 = vectoarr(token1.value);
    CU_ASSERT_STRING_EQUAL(value1, "app");

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);
    CU_ASSERT_PTR_NULL(token2.value);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);
    char* value2 = vectoarr(token3.value);
    CU_ASSERT_STRING_EQUAL(value2, "exe");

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
    free(value1);
    free(value2);
}
// New line and string test
void test_2(void) {
    // Arrange
    char* str = "app = 31\nlib = \"string\"";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 8);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);
    char* value1 = vectoarr(token1.value);
    CU_ASSERT_STRING_EQUAL(value1, "app");

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, NUMBER);
    char* value2 = vectoarr(token3.value);
    CU_ASSERT_STRING_EQUAL(value2, "31");

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOL);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, IDENT);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, ASSIGN);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, STRING);
    char* value3 = vectoarr(token7.value);
    CU_ASSERT_STRING_EQUAL(value3, "string");

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, EOI);


    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
    free(value1);
    free(value2);
    free(value3);
}
// TAB test
void test_3(void) {
    // Arrange
    char* str = "app = 31\n    lib[]";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 9);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, NUMBER);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOL);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, TAB);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, IDENT);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, S_BRACKET_L);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, S_BRACKET_R);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, EOI);


    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// Comment test
void test_4(void) {
    // Arrange
    char* str = "app = 31 # some text\napp = exe";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 8);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, NUMBER);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOL);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, IDENT);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, ASSIGN);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, IDENT);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, EOI);


    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// Dot and Comma
void test_5(void) {
    // Arrange
    char* str = "app = exe(file, lib.a)";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 11);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, R_BRACKET_L);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, IDENT);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, COMMA);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, IDENT);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, DOT);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, IDENT);

    Token token10 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token10.type, R_BRACKET_R);

    Token token11 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token11.type, EOI);


    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// Error
void test_6(void) {
    // Arrange
    char* str = "app = exe\n@";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 4);
    CU_ASSERT_EQUAL(status, 2);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOL);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// TAB
void test_7(void) {
    // Arrange
    char* str = "app = exe\n"
                "\tapp = exe\n"
                "    app = exe\n"
                "app = exe";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 19);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOL);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, TAB);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, IDENT);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, ASSIGN);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, IDENT);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, EOL);

    Token token10 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token10.type, TAB);

    Token token11 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token11.type, IDENT);

    Token token12 = *(Token*)vecat(tokens, 11);
    CU_ASSERT_EQUAL(token12.type, ASSIGN);

    Token token13 = *(Token*)vecat(tokens, 12);
    CU_ASSERT_EQUAL(token13.type, IDENT);

    Token token14 = *(Token*)vecat(tokens, 13);
    CU_ASSERT_EQUAL(token14.type, EOL);

    Token token15 = *(Token*)vecat(tokens, 14);
    CU_ASSERT_EQUAL(token15.type, UNTAB);

    Token token16 = *(Token*)vecat(tokens, 15);
    CU_ASSERT_EQUAL(token16.type, IDENT);

    Token token17 = *(Token*)vecat(tokens, 16);
    CU_ASSERT_EQUAL(token17.type, ASSIGN);

    Token token18 = *(Token*)vecat(tokens, 17);
    CU_ASSERT_EQUAL(token18.type, IDENT);

    Token token19 = *(Token*)vecat(tokens, 18);
    CU_ASSERT_EQUAL(token19.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// UNTABS
void test_8(void) {
    // Arrange
    char* str = "app = exe\n"
                "\t    app = exe\n"
                "app = exe";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 16);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOL);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, TAB);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, TAB);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, IDENT);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, ASSIGN);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, IDENT);

    Token token10 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token10.type, EOL);

    Token token11 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token11.type, UNTAB);

    Token token12 = *(Token*)vecat(tokens, 11);
    CU_ASSERT_EQUAL(token12.type, UNTAB);

    Token token13 = *(Token*)vecat(tokens, 12);
    CU_ASSERT_EQUAL(token13.type, IDENT);

    Token token14 = *(Token*)vecat(tokens, 13);
    CU_ASSERT_EQUAL(token14.type, ASSIGN);

    Token token15 = *(Token*)vecat(tokens, 14);
    CU_ASSERT_EQUAL(token15.type, IDENT);

    Token token16 = *(Token*)vecat(tokens, 15);
    CU_ASSERT_EQUAL(token16.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// UNTABS
void test_9(void) {
    // Arrange
    char* str = "        app = exe\n"
                "    app = exe\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 13);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, TAB);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, TAB);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, ASSIGN);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, IDENT);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, EOL);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, TAB);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, UNTAB);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, IDENT);

    Token token10 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token10.type, ASSIGN);

    Token token11 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token11.type, IDENT);

    Token token12 = *(Token*)vecat(tokens, 11);
    CU_ASSERT_EQUAL(token12.type, EOL);

    Token token13 = *(Token*)vecat(tokens, 12);
    CU_ASSERT_EQUAL(token13.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// LONG OPERATOR
void test_10(void) {
    // Arrange
    char* str = "version >= 12 =";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 5);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, OPERATOR);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, NUMBER);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, ASSIGN);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// LONG EQUALS
void test_11(void) {
    // Arrange
    char* str = "version == 12";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 4);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IDENT);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, OPERATOR);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, NUMBER);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// KEY WORDS
void test_12(void) {
    // Arrange
    char* str = "if version <= 31 and version >= 35";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 9);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IF);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, IDENT);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, OPERATOR);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, NUMBER);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, AND);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, IDENT);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, OPERATOR);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, NUMBER);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// UNTABS
void test_13(void) {
    // Arrange
    char* str = "if num <= 7:\n\tif ver >= 35:\n\t\tapp = call\napp = call";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 25);
    CU_ASSERT_EQUAL(status, 0);

    Token token1 = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token1.type, IF);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, IDENT);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, OPERATOR);

    Token token4 = *(Token*)vecat(tokens, 3);
    CU_ASSERT_EQUAL(token4.type, NUMBER);

    Token token5 = *(Token*)vecat(tokens, 4);
    CU_ASSERT_EQUAL(token5.type, COLON);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, EOL);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, TAB);

    Token token8 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token8.type, IF);

    Token token9 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token9.type, IDENT);

    Token token10 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token10.type, OPERATOR);

    Token token11 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token11.type, NUMBER);

    Token token12 = *(Token*)vecat(tokens, 11);
    CU_ASSERT_EQUAL(token12.type, COLON);

    Token token13 = *(Token*)vecat(tokens, 12);
    CU_ASSERT_EQUAL(token13.type, EOL);

    Token token14 = *(Token*)vecat(tokens, 13);
    CU_ASSERT_EQUAL(token14.type, TAB);

    Token token15 = *(Token*)vecat(tokens, 14);
    CU_ASSERT_EQUAL(token15.type, TAB);

    Token token16 = *(Token*)vecat(tokens, 15);
    CU_ASSERT_EQUAL(token16.type, IDENT);

    Token token17 = *(Token*)vecat(tokens, 16);
    CU_ASSERT_EQUAL(token17.type, ASSIGN);

    Token token18 = *(Token*)vecat(tokens, 17);
    CU_ASSERT_EQUAL(token18.type, IDENT);

    Token token19 = *(Token*)vecat(tokens, 18);
    CU_ASSERT_EQUAL(token19.type, EOL);

    Token token20 = *(Token*)vecat(tokens, 19);
    CU_ASSERT_EQUAL(token20.type, UNTAB);

    Token token21 = *(Token*)vecat(tokens, 20);
    CU_ASSERT_EQUAL(token21.type, UNTAB);

    Token token22 = *(Token*)vecat(tokens, 21);
    CU_ASSERT_EQUAL(token22.type, IDENT);

    Token token23 = *(Token*)vecat(tokens, 22);
    CU_ASSERT_EQUAL(token23.type, ASSIGN);

    Token token24 = *(Token*)vecat(tokens, 23);
    CU_ASSERT_EQUAL(token24.type, IDENT);

    Token token25 = *(Token*)vecat(tokens, 24);
    CU_ASSERT_EQUAL(token25.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}