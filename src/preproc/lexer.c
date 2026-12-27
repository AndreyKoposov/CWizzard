#include <ctype.h>
#include <string.h>

#include "lexer.h"
#include "tokens.h"
#include "printer.h"

#define TAB_SPACES 4


void _add_token(Vector* tokens, TokenType type, Vector* value, size_t row, size_t col) {
    Token token = {type, value, row, col};
    vecpush(tokens, &token);
}

bool _isoperator(char c) {
    if (c == '!' || c == '+' || 
        c == '-' || c == '/' ||
        c == '*' || c == '%' ||
        c == '<' || c == '>')
        return true;
    else
        return false;
}

TokenType _get_keyword(char* value) {
    if (strcmp(value, "or") == 0)
        return OPERATOR;
    else if (strcmp(value, "and") == 0)
        return OPERATOR;
    else if (strcmp(value, "in") == 0)
        return IN;
    else if (strcmp(value, "if") == 0)
        return IF;
    else if (strcmp(value, "for") == 0)
        return FOR;
    else if (strcmp(value, "not") == 0)
        return OPERATOR;
    else if (strcmp(value, "else") == 0)
        return ELSE;
    else if (strcmp(value, "pass") == 0)
        return PASS;
    else if (strcmp(value, "True") == 0)
        return NUMBER;
    else if (strcmp(value, "False") == 0)
        return NUMBER;
    else
        return IDENT;
}

void lexer_destroy_tokens(Vector* tokens) {
    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        if (token.value)
            vecdes(token.value);
    }
    vecdes(tokens);
}

int lexer_parse(char* str, Vector* tokens) {
    if (!tokens || !str) return -1;

    // Str length
    size_t len = strlen(str);
    // counters
    char c = 0;
    int row = 1;
    int offset = 0;
    int tabs_global = 0;
    int in_brackets = 0;
    // Token data
    Vector* value = NULL;
    TokenType type = 0;
    int token_start = 0;
    // Terminator
    char terminator = '\0';
    // Begin state 
    bool begin = true;

    for (size_t i = 0; i < len; i++) {
        c = str[i];
        value = NULL;
        token_start = i;

        // Line begin
        if (begin && !in_brackets) {
            int tabs_local = 0;
            int spaces = 0;
            // Считаем число пробелов
            while (i < len && (str[i] == ' ' || str[i] == '\t')) {
                if (str[i] == ' ')
                    spaces++;
                else
                    spaces += 4;
                i++;
            }
            // Считаем число полных табуляций
            tabs_local = spaces / TAB_SPACES;
            // Вычисляем разницу между глобальным и локальным количеством табов
            int diff = tabs_local - tabs_global;
            // Если больше - добавляем TABы, если меньше - убираем TABы, если столько же - оставляем как есть
            // TABS
            for (int j = 0; j < diff; j++)
                _add_token(tokens, TAB, NULL, row, 1);
            // UNTABS (Если diff положительный, то для -diff j всегда будет больше)
            for (int j = 0; j < -diff; j++)
                _add_token(tokens, UNTAB, NULL, row, 1);
            // Увеличиваем/уменьшаем число табуляций в коде
            tabs_global += diff;
            i--;
            begin = false;
            continue;
        }
        // IDENT
        if (isalpha(c) || c == '_') {
            value = vector(sizeof(char), NULL, NULL);
            do
                vecpush(value, &str[i++]);
            while (i < len && (isalpha(str[i]) || isdigit(str[i]) || str[i] == '_'));
            vecpush(value, &terminator);
            i--;

            type = _get_keyword(vecat(value, 0));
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
            in_brackets++;
            type = R_BRACKET_L;
        }
        // RIGHT ROUND BRACKET
        else if (c == ')') {
            in_brackets--;
            type = R_BRACKET_R;
        }
        // LEFT SQUARE BRACKET
        else if (c == '[') {
            in_brackets++;
            type = S_BRACKET_L;
        }
        // RIGHT SQUARE BRACKET
        else if (c == ']') {
            in_brackets--;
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
        // COLON
        else if (c == ':') {
            type = COLON;
        }
        // EOL
        else if (c == '\n') {
            if (!in_brackets)
                _add_token(tokens, EOL, NULL, row, token_start-offset+1);
            row++;
            begin = true;
            offset = i+1;
            continue;
        }
        // STRING
        else if (c == '"') {
            type = STRING;
            value = vector(sizeof(char), NULL, NULL);
            while (++i < len && str[i] != '"')
                vecpush(value, &str[i]);
            vecpush(value, &terminator);
        }
        // OPERATOR
        else if (_isoperator(c)) {
            type = OPERATOR;
            value = vector(sizeof(char), NULL, NULL);
            vecpush(value, &c);

            if (i < len-1 && (_isoperator(str[i+1]) || str[i+1] == '='))
                vecpush(value, &str[++i]);
            vecpush(value, &terminator);
        }
        // ASSIGN
        else if (c == '=') {
            if (i < len-1 && str[i+1] == '=') {
                type = OPERATOR;
                value = vector(sizeof(char), NULL, NULL);
                vecpush(value, &str[i]);
                vecpush(value, &str[++i]);
                vecpush(value, &terminator);
            }
            else
                type = ASSIGN;
        }
        // TO SKIP
        else if (c == '\t' || c == '\r' || c == ' ') {
            continue;
        }
        // COMMENT
        else if (c == '#') {
            while (++i < len && str[i] != '\n');
            i--;
            continue;
        }
        // Unexpected token
        else {
            printer_syntax_error("Unexpected token", row, token_start-offset+1);
            type = ERROR;
        }

        // Добавляем токен
        _add_token(tokens, type, value, row, token_start-offset+1);
        begin = false;
    }

    // Если остались незакрытые TAB-ы, то проставляем нужное количество UNTAB
    for (int j = 0; j < tabs_global; j++)
        _add_token(tokens, UNTAB, NULL, row, 1);

    // Добавляем конец ввода
    _add_token(tokens, EOI, NULL, row, token_start-offset+1+1);

    return 0;
}