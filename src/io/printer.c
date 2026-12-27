#include <stdio.h>

#include "printer.h"


Verbose mode = M_ERROR;

void printer_set_mode(Verbose m) {
    mode = m;
}

void printer_syntax_error(char* msg, size_t row, size_t col) {
    if (mode != M_QUIET)
        printf("\033[31mERROR: \"%s\", at line %ld, col %ld\n|\nV\n\033[0m", msg, row, col);
}

void printer_validation_error(char* msg) {
    if (mode != M_QUIET)
        printf("\033[31mERROR: \"%s\"\n|\nV\n\033[0m", msg);
}