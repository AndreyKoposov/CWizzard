#include <stdio.h>

#include "printer.h"


Verbose mode = M_ERROR;
int err_count = 0;
int warn_count = 0;

void printer_set_mode(Verbose m) {
    mode = m;
}

void printer_syntax_error(char* msg, size_t row, size_t col) {
    err_count++;
    if (mode != M_QUIET)
        printf("\n\033[31mERROR: \"%s\", at line %ld, col %ld\n\033[0m", msg, row, col);
}

void printer_validation_error(char* msg) {
    err_count++;
    if (mode != M_QUIET)
        printf("\n\033[31mERROR: \"%s\"\n\033[0m", msg);
}

void printer_warning(char* msg) {
    warn_count++;
    if (mode != M_QUIET && mode != M_ERROR)
        printf("\n\033[33mWARNING: \"%s\"\n\033[0m", msg);
}

void printer_summary() {
    int color = 0;
    if (err_count > 0)
        color = 31;
    else if (warn_count > 0)
        color = 33;

    if (mode != M_QUIET)
        printf("\n\033[%dmSUMMARY: %d errors; %d warnings\033[0m\n", color, err_count, warn_count);
}

int printer_err_count() {
    return err_count;
}