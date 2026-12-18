#ifndef LEXER_H
#define LEXER_H

#include "cstructsv2/structs/vector.h"


int lexer_parse(char* str, Vector* tokens);
void lexer_destroy_tokens(Vector* tokens);


#endif