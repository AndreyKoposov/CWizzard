#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "lexer.h"
#include "tokens.h"
#include "printer.h"


static void assert_token(Vector* tokens, size_t idx, TokenType type, const char* value) {
    Token t = *(Token*)vecat(tokens, idx);
    CU_ASSERT_EQUAL(t.type, type);
    if (value == NULL) {
        CU_ASSERT_PTR_NULL(t.value);
    } else {
        CU_ASSERT_PTR_NOT_NULL(t.value);
        char* v = vectoarr(t.value);
        CU_ASSERT_STRING_EQUAL(v, value);
        free(v);
    }
}

static Vector* lex(const char* str, int* status) {
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    *status = lexer_parse((char*)str, tokens);
    return tokens;
}

static void destroy_tokens(Vector* tokens) {
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token t = *(Token*)vecat(tokens, i);
        if (t.value)
            vecdes(t.value);
    }
    vecdes(tokens);
}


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
    CU_ASSERT_EQUAL(token1.col, 1);

    Token token2 = *(Token*)vecat(tokens, 1);
    CU_ASSERT_EQUAL(token2.type, ASSIGN);
    CU_ASSERT_PTR_NULL(token2.value);
    CU_ASSERT_EQUAL(token2.col, 5);

    Token token3 = *(Token*)vecat(tokens, 2);
    CU_ASSERT_EQUAL(token3.type, IDENT);
    char* value2 = vectoarr(token3.value);
    CU_ASSERT_STRING_EQUAL(value2, "exe");
    CU_ASSERT_EQUAL(token3.col, 7);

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
    CU_ASSERT_EQUAL(token5.col, 1);

    Token token6 = *(Token*)vecat(tokens, 5);
    CU_ASSERT_EQUAL(token6.type, ASSIGN);

    Token token7 = *(Token*)vecat(tokens, 6);
    CU_ASSERT_EQUAL(token7.type, STRING);
    char* value3 = vectoarr(token7.value);
    CU_ASSERT_STRING_EQUAL(value3, "string");
    CU_ASSERT_EQUAL(token7.col, 7);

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
    CU_ASSERT_EQUAL(vecsize(tokens), 10);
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
    CU_ASSERT_EQUAL(token9.type, UNTAB);

    Token token10 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token10.type, EOI);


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
    printer_set_mode(M_QUIET);
    char* str = "app = exe\n@";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    // Act
    int status = lexer_parse(str, tokens);

    // Assert
    CU_ASSERT_EQUAL(vecsize(tokens), 6);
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
    CU_ASSERT_EQUAL(token5.type, ERROR);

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
    CU_ASSERT_EQUAL(vecsize(tokens), 18);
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

    Token token11 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token11.type, IDENT);

    Token token12 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token12.type, ASSIGN);

    Token token13 = *(Token*)vecat(tokens, 11);
    CU_ASSERT_EQUAL(token13.type, IDENT);

    Token token14 = *(Token*)vecat(tokens, 12);
    CU_ASSERT_EQUAL(token14.type, EOL);

    Token token15 = *(Token*)vecat(tokens, 13);
    CU_ASSERT_EQUAL(token15.type, UNTAB);

    Token token16 = *(Token*)vecat(tokens, 14);
    CU_ASSERT_EQUAL(token16.type, IDENT);

    Token token17 = *(Token*)vecat(tokens, 15);
    CU_ASSERT_EQUAL(token17.type, ASSIGN);

    Token token18 = *(Token*)vecat(tokens, 16);
    CU_ASSERT_EQUAL(token18.type, IDENT);

    Token token19 = *(Token*)vecat(tokens, 17);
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
    CU_ASSERT_EQUAL(token13.col, 1);

    Token token14 = *(Token*)vecat(tokens, 13);
    CU_ASSERT_EQUAL(token14.type, ASSIGN);

    Token token15 = *(Token*)vecat(tokens, 14);
    CU_ASSERT_EQUAL(token15.type, IDENT);
    CU_ASSERT_EQUAL(token15.col, 7);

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
    CU_ASSERT_EQUAL(token7.type, UNTAB);

    Token token9 = *(Token*)vecat(tokens, 7);
    CU_ASSERT_EQUAL(token9.type, IDENT);

    Token token10 = *(Token*)vecat(tokens, 8);
    CU_ASSERT_EQUAL(token10.type, ASSIGN);

    Token token11 = *(Token*)vecat(tokens, 9);
    CU_ASSERT_EQUAL(token11.type, IDENT);

    Token token12 = *(Token*)vecat(tokens, 10);
    CU_ASSERT_EQUAL(token12.type, EOL);

    Token token13 = *(Token*)vecat(tokens, 11);
    CU_ASSERT_EQUAL(token13.type, UNTAB);

    Token token14 = *(Token*)vecat(tokens, 12);
    CU_ASSERT_EQUAL(token14.type, EOI);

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
    CU_ASSERT_EQUAL(token5.type, OPERATOR);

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
    CU_ASSERT_EQUAL(vecsize(tokens), 24);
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

    Token token15 = *(Token*)vecat(tokens, 13);
    CU_ASSERT_EQUAL(token15.type, TAB);

    Token token16 = *(Token*)vecat(tokens, 14);
    CU_ASSERT_EQUAL(token16.type, IDENT);

    Token token17 = *(Token*)vecat(tokens, 15);
    CU_ASSERT_EQUAL(token17.type, ASSIGN);

    Token token18 = *(Token*)vecat(tokens, 16);
    CU_ASSERT_EQUAL(token18.type, IDENT);

    Token token19 = *(Token*)vecat(tokens, 17);
    CU_ASSERT_EQUAL(token19.type, EOL);

    Token token20 = *(Token*)vecat(tokens, 18);
    CU_ASSERT_EQUAL(token20.type, UNTAB);

    Token token21 = *(Token*)vecat(tokens, 19);
    CU_ASSERT_EQUAL(token21.type, UNTAB);

    Token token22 = *(Token*)vecat(tokens, 20);
    CU_ASSERT_EQUAL(token22.type, IDENT);

    Token token23 = *(Token*)vecat(tokens, 21);
    CU_ASSERT_EQUAL(token23.type, ASSIGN);

    Token token24 = *(Token*)vecat(tokens, 22);
    CU_ASSERT_EQUAL(token24.type, IDENT);

    Token token25 = *(Token*)vecat(tokens, 23);
    CU_ASSERT_EQUAL(token25.type, EOI);

    // Clean
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}
// Empty
void test_14(void) {
    int status;
    Vector* tokens = lex("", &status);

    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(tokens), 1);
    assert_token(tokens, 0, EOI, NULL);

    destroy_tokens(tokens);
}
// White spaces
void test_15(void) {
    int status;
    Vector* tokens = lex("   \n\t\n  \n", &status);

    CU_ASSERT_EQUAL(status, 0);
    Token last = *(Token*)vecat(tokens, vecsize(tokens) - 1);
    CU_ASSERT_EQUAL(last.type, EOI);

    destroy_tokens(tokens);
}
// Keywords
void test_16(void) {
    int status;
    Vector* tokens = lex("or and in if for not else pass", &status);

    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(tokens), 9);
    assert_token(tokens, 0, OPERATOR, "or");
    assert_token(tokens, 1, OPERATOR, "and");
    assert_token(tokens, 2, IN,       "in");
    assert_token(tokens, 3, IF,       "if");
    assert_token(tokens, 4, FOR,      "for");
    assert_token(tokens, 5, OPERATOR, "not");
    assert_token(tokens, 6, ELSE,     "else");
    assert_token(tokens, 7, PASS,     "pass");
    assert_token(tokens, 8, EOI,      NULL);

    destroy_tokens(tokens);
}
// Ident with digits
void test_17(void) {
    int status;
    Vector* tokens = lex("var1 var2x x9y", &status);

    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(tokens), 4);
    assert_token(tokens, 0, IDENT, "var1");
    assert_token(tokens, 1, IDENT, "var2x");
    assert_token(tokens, 2, IDENT, "x9y");
    assert_token(tokens, 3, EOI,   NULL);

    destroy_tokens(tokens);
}
// Numbers
void test_18(void) {
    int status;
    Vector* tokens = lex("0 7 123 007 999999", &status);

    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(tokens), 6);
    assert_token(tokens, 0, NUMBER, "0");
    assert_token(tokens, 1, NUMBER, "7");
    assert_token(tokens, 2, NUMBER, "123");
    assert_token(tokens, 3, NUMBER, "007");
    assert_token(tokens, 4, NUMBER, "999999");
    assert_token(tokens, 5, EOI,    NULL);

    destroy_tokens(tokens);
}
// Double operators
void test_19(void) {
    int status;
    Vector* tokens = lex("!= <= >= == !+ ++ +-", &status);

    CU_ASSERT_EQUAL(status, 0);
    // !=, <=, >=, == — двойные; !+, ++, +- — тоже склеятся, т.к. _isoperator для обоих
    assert_token(tokens, 0, OPERATOR, "!=");
    assert_token(tokens, 1, OPERATOR, "<=");
    assert_token(tokens, 2, OPERATOR, ">=");
    assert_token(tokens, 3, OPERATOR, "==");
    assert_token(tokens, 4, OPERATOR, "!+");
    assert_token(tokens, 5, OPERATOR, "++");
    assert_token(tokens, 6, OPERATOR, "+-");
    assert_token(tokens, 7, EOI,      NULL);

    destroy_tokens(tokens);
}
// Triple operators
void test_20(void) {
    int status;
    Vector* tokens = lex("=== <==", &status);

    CU_ASSERT_EQUAL(status, 0);
    // "==" + "=" → OPERATOR("=="), ASSIGN
    // "<=" + "=" → OPERATOR("<="), ASSIGN
    assert_token(tokens, 0, OPERATOR, "==");
    assert_token(tokens, 1, ASSIGN,   NULL);
    assert_token(tokens, 2, OPERATOR, "<=");
    assert_token(tokens, 3, ASSIGN,   NULL);
    assert_token(tokens, 4, EOI,      NULL);

    destroy_tokens(tokens);
}
// Strings
void test_21(void) {
    int status;
    Vector* tokens = lex("\"\" \"hello world\" \"a+b=c\"", &status);

    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(vecsize(tokens), 4);
    assert_token(tokens, 0, STRING, "");
    assert_token(tokens, 1, STRING, "hello world");
    assert_token(tokens, 2, STRING, "a+b=c");
    assert_token(tokens, 3, EOI,    NULL);

    destroy_tokens(tokens);
}
// String without terminator
void test_22(void) {
    int status;
    Vector* tokens = lex("app = \"oops", &status);

    // Лексер не считает это ошибкой — просто съест до конца.
    // Проверяем, что не падает и выдаёт STRING("oops") + EOI.
    CU_ASSERT_EQUAL(status, 0);
    // IDENT, ASSIGN, STRING, EOI
    CU_ASSERT_EQUAL(vecsize(tokens), 4);
    assert_token(tokens, 0, IDENT,  "app");
    assert_token(tokens, 1, ASSIGN, NULL);
    assert_token(tokens, 2, STRING, "oops");
    assert_token(tokens, 3, EOI,    NULL);

    destroy_tokens(tokens);
}
// Comment without \n
void test_23(void) {
    int status;
    Vector* tokens = lex("app = 1 # comment", &status);

    CU_ASSERT_EQUAL(status, 0);
    // IDENT, ASSIGN, NUMBER, EOI
    CU_ASSERT_EQUAL(vecsize(tokens), 4);
    assert_token(tokens, 0, IDENT,  "app");
    assert_token(tokens, 1, ASSIGN, NULL);
    assert_token(tokens, 2, NUMBER, "1");
    assert_token(tokens, 3, EOI,    NULL);

    destroy_tokens(tokens);
}
// \r\n
void test_24(void) {
    int status;
    Vector* tokens = lex("app = 1\r\nlib = 2", &status);

    CU_ASSERT_EQUAL(status, 0);
    // \r пропускается, \n даёт EOL
    // IDENT, ASSIGN, NUMBER, EOL, IDENT, ASSIGN, NUMBER, EOI
    CU_ASSERT_EQUAL(vecsize(tokens), 8);
    assert_token(tokens, 0, IDENT,  "app");
    assert_token(tokens, 1, ASSIGN, NULL);
    assert_token(tokens, 2, NUMBER, "1");
    assert_token(tokens, 3, EOL,    NULL);
    assert_token(tokens, 4, IDENT,  "lib");
    assert_token(tokens, 5, ASSIGN, NULL);
    assert_token(tokens, 6, NUMBER, "2");
    assert_token(tokens, 7, EOI,    NULL);

    destroy_tokens(tokens);
}
// Unknown character
void test_25(void) {
    printer_set_mode(M_QUIET);
    int status;
    Vector* tokens = lex("app = 1\nlib @ 2", &status);

    CU_ASSERT_EQUAL(status, 0);
    // До @ успели добавить: IDENT, ASSIGN, NUMBER, EOL, IDENT
    CU_ASSERT_EQUAL(vecsize(tokens), 8);
    assert_token(tokens, 0, IDENT,  "app");
    assert_token(tokens, 1, ASSIGN, NULL);
    assert_token(tokens, 2, NUMBER, "1");
    assert_token(tokens, 3, EOL,    NULL);
    assert_token(tokens, 4, IDENT,  "lib");
    assert_token(tokens, 5, ERROR,  NULL);
    assert_token(tokens, 6, NUMBER, "2");

    destroy_tokens(tokens);
}
// TABS and spaces
void test_26(void) {
    int status;
    Vector* tokens = lex(
        "a = 1\n"
        "\t    b = 2\n"
        "c = 3", &status);

    CU_ASSERT_EQUAL(status, 0);
    // a=1 EOL (4) TAB TAB b=2 EOL (6) UNTAB UNTAB c=3 (5) EOI (1) = 16
    CU_ASSERT_EQUAL(vecsize(tokens), 16);
    assert_token(tokens, 0,  IDENT,  "a");
    assert_token(tokens, 1,  ASSIGN, NULL);
    assert_token(tokens, 2,  NUMBER, "1");
    assert_token(tokens, 3,  EOL,    NULL);
    assert_token(tokens, 4,  TAB,    NULL);
    assert_token(tokens, 5,  TAB,    NULL);
    assert_token(tokens, 6,  IDENT,  "b");
    assert_token(tokens, 7,  ASSIGN, NULL);
    assert_token(tokens, 8,  NUMBER, "2");
    assert_token(tokens, 9,  EOL,    NULL);
    assert_token(tokens, 10, UNTAB,  NULL);
    assert_token(tokens, 11, UNTAB,  NULL);
    assert_token(tokens, 12, IDENT,  "c");
    assert_token(tokens, 13, ASSIGN, NULL);
    assert_token(tokens, 14, NUMBER, "3");
    assert_token(tokens, 15, EOI,    NULL);

    destroy_tokens(tokens);
}
// pass
void test_27(void) {
    int status;
    Vector* tokens = lex("if i < 3:\n\tpass", &status);

    CU_ASSERT_EQUAL(status, 0);

    CU_ASSERT_EQUAL(vecsize(tokens), 10);
    assert_token(tokens, 0,  IF,        "if");
    assert_token(tokens, 1,  IDENT,     "i");
    assert_token(tokens, 2,  OPERATOR,  "<");
    assert_token(tokens, 3,  NUMBER,    "3");
    assert_token(tokens, 4,  COLON,     NULL);
    assert_token(tokens, 5,  EOL,       NULL);
    assert_token(tokens, 6,  TAB,       NULL);
    assert_token(tokens, 7,  PASS,      "pass");
    assert_token(tokens, 8,  UNTAB,     NULL);
    assert_token(tokens, 9,  EOI,       NULL);

    destroy_tokens(tokens);
}
// multi line args and list
void test_28(void) {
    int status;
    Vector* tokens = lex("list = [\n\tel1,\n\tel2]\nfun(\n\targ1=1,\n\targ2=2\n)", &status);

    CU_ASSERT_EQUAL(status, 0);

    CU_ASSERT_EQUAL(vecsize(tokens), 19);
    assert_token(tokens, 0,  IDENT,       "list");
    assert_token(tokens, 1,  ASSIGN,      NULL);
    assert_token(tokens, 2,  S_BRACKET_L, NULL);
    assert_token(tokens, 3,  IDENT,       "el1");
    assert_token(tokens, 4,  COMMA,       NULL);
    assert_token(tokens, 5,  IDENT,       "el2");
    assert_token(tokens, 6,  S_BRACKET_R, NULL);
    assert_token(tokens, 7,  EOL,         NULL);
    assert_token(tokens, 8,  IDENT,       "fun");
    assert_token(tokens, 9,  R_BRACKET_L, NULL);
    assert_token(tokens, 10, IDENT,       "arg1");
    assert_token(tokens, 11, ASSIGN,       NULL);
    assert_token(tokens, 12, NUMBER,       "1");
    assert_token(tokens, 13, COMMA,        NULL);
    assert_token(tokens, 14, IDENT,        "arg2");
    assert_token(tokens, 15, ASSIGN,       NULL);
    assert_token(tokens, 16, NUMBER,       "2");
    assert_token(tokens, 17, R_BRACKET_R,  NULL);
    assert_token(tokens, 18, EOI,          NULL);

    destroy_tokens(tokens);
}
