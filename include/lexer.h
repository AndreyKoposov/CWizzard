#ifndef LEXER_H
#define LEXER_H

#include "cstructsv2/structs/vector.h"


typedef enum token_type {
    IDENT, STRING, EOL, EOI, TAB, UNTAB, OPERATOR,
    R_BRACKET_L, R_BRACKET_R, ASSIGN, COMMA, 
    NUMBER, DOT, S_BRACKET_L, S_BRACKET_R,
    NOT, IF, FOR, AND, OR, IN, COLON, ELSE, PASS
} TokenType;

typedef struct token {
    TokenType type;
    Vector* value;
    size_t row;
} Token;

int lexer_parse(char* str, Vector* tokens);
void lexer_destroy_tokens(Vector* tokens);


#endif