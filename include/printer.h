#ifndef PRINTER_H
#define PRINTER_H

#include <stddef.h>


typedef enum verbose {
    M_QUIET, M_ERROR, M_WARNING, M_INFO
} Verbose;

void printer_set_mode(Verbose);
void printer_error(char* msg, size_t row, size_t col);


#endif