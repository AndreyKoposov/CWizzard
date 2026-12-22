#include <time.h>

#include "reader.h"
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"


int main() {
    char* data = reader_read_file("example.cwzrd");
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    
    clock_t start = clock();
    lexer_parse(data, tokens);
    clock_t end = clock();
    float seconds = (float)(end - start) / CLOCKS_PER_SEC;
    printf("\nLexer: %f\n", seconds);

    printf("Tokens num: %zu\n", vecsize(tokens));

    start = clock();
    ANode* ast = parser_parse(tokens);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    printf("\nParser: %f\n", seconds);

    start = clock();
    interpret(ast);
    end = clock();
    seconds = (float)(end - start) / CLOCKS_PER_SEC;
    printf("\nInterpreter: %f\n", seconds);

    return 0;
}