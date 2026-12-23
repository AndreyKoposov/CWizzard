#ifndef TOKENS_H
#define TOKENS_H

#include <cstructsv2/structs/vector.h>


typedef enum token_type {
    IDENT, STRING, EOL, EOI, TAB, UNTAB, OPERATOR,
    R_BRACKET_L, R_BRACKET_R, ASSIGN, COMMA, 
    NUMBER, DOT, S_BRACKET_L, S_BRACKET_R,
    IF, FOR, IN, COLON, ELSE, PASS, ERROR
} TokenType;

typedef struct token {
    TokenType type;
    Vector* value;
    size_t row;
    size_t col;
} Token;


#endif