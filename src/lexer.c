#include <ctype.h>
#include <string.h>

#include "lexer.h"


int parse(char* str, Vector* tokens) {
    if (!tokens || !str) return -1;

    size_t len = strlen(str);
    char c = 0;
    int row = 0;
    Vector* value = NULL;
    TokenType type = 0;
    char terminator = '\0';

    for (size_t i = 0; i < len; i++) {
        c = str[i];
        value = NULL;
        // IDENT
        if (isalpha(c)) {
            value = vector(sizeof(char), NULL, NULL);
            type = IDENT;
            do
                vecpush(value, &str[i++]);
            while (i < len && (isalpha(str[i]) || isdigit(str[i])));
            vecpush(value, &terminator);
            i--;
        }
        // NUMBER
        else if (isdigit(c)) {
            value = vector(sizeof(char), NULL, NULL);
            type = NUMBER;
            do
                vecpush(value, &str[i++]);
            while (i < len && isdigit(str[i]));
            vecpush(value, &terminator);
            i--;
        }
        // LEFT ROUND BRACKET
        else if (c == '(') {
            type = R_BRACKET_L;
        }
        // RIGHT ROUND BRACKET
        else if (c == ')') {
            type = R_BRACKET_R;
        }
        // LEFT SQUARE BRACKET
        else if (c == '[') {
            type = S_BRACKET_L;
        }
        // RIGHT SQUARE BRACKET
        else if (c == ']') {
            type = S_BRACKET_R;
        }
        // DOT
        else if (c == '.') {
            type = DOT;
        }
        // COMMA
        else if (c == ',') {
            type = COMMA;
        }
        // EOL
        else if (c == '\n') {
            type = EOL;
            row++;

            int spaces = 0;
            while (++i < len && str[i] == ' ') {
                spaces++;
                if (spaces == 4) {
                    Token token = {TAB, NULL, row};
                    vecpush(tokens, &token);
                    spaces = 0;
                }
            }
            i--;
        }
        // TAB
        else if (c == '\t') {
            type = TAB;
        }
        // STRING
        else if (c == '"') {
            type = STRING;
            value = vector(sizeof(char), NULL, NULL);
            while (++i < len && str[i] != '"')
                vecpush(value, &str[i]);
            vecpush(value, &terminator);
        }
        // ASSIGN
        else if (c == '=') {
            type = ASSIGN;
        }
        // SPACE
        else if (c == ' ') {
            continue;
        }
        // COMMENT
        else if (c == '#') {
            while (++i < len && str[i] != '\n');
            i--;
            continue;
        }
        else {
            return -1;
        }

        Token token = {type, value, row};
        vecpush(tokens, &token);
    }

    Token token = {EOI, NULL, row};
    vecpush(tokens, &token);

    return 0;
}