#ifndef PARSER_H
#define PARSER_H

#include "cstructsv2/structs/vector.h"

#include "ast.h"


ANode* parser_parse(Vector* tokens);


#endif