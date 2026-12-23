#include <stdio.h>

#include "printer.h"


void printer_error(char* msg, size_t row, size_t col) {
    printf("\033[31mERROR: \"%s\", at line %ld, col %ld\n|\nV\n\033[0m", msg, row, col);
}