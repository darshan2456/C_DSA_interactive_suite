#ifndef SAFE_INPUT_H
#define SAFE_INPUT_H
#include <stddef.h>

#define INPUT_EXIT_SIGNAL -111
#define INPUT_BUFFER_SIZE 100

int safe_input_int(int* input, const char* prompt, int min_val, int max_val);
int safe_input_double(double* input, const char* prompt, double min_val, double max_val);
int validate_infix_expr(char* buff, size_t size, const char* prompt);
int validate_postfix_expr(char* buff, size_t size, const char* prompt);
int safe_input_string(char* buffer, size_t buffer_size, const char* prompt);

#include "io_utility.h"

#endif