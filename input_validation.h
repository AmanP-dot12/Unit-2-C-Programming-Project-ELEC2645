#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H

// Function to read a raw string safely from stdin
void get_input_string(char *buffer, int size);

// Function to get a valid integer from user
int get_valid_int(const char *prompt);

// Function to get a valid double from user (no units)
double get_valid_double(const char *prompt);

#endif