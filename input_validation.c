#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "input_validation.h"

void get_input_string(char *buffer, int size) {
    // fgets reads up to size-1 characters from stdin
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        // Handle empty input or error
        buffer[0] = '\0';
    }
}

int get_valid_int(const char *prompt) {
    char buffer[64];
    char *endptr;
    long val;
    
    while (1) {
        printf("%s", prompt);
        get_input_string(buffer, sizeof(buffer));
        
        // Check for empty input
        if (buffer[0] == '\0') continue;

        // Convert string to long integer
        val = strtol(buffer, &endptr, 10);

        // Check if no digits were found
        if (endptr == buffer) {
            printf("Error: Please enter a valid integer.\n");
            continue;
        }
        
        // Check for trailing garbage (e.g., "5abc")
        while (isspace((unsigned char)*endptr)) endptr++;
        
        if (*endptr != '\0') {
            printf("Error: Invalid characters after number.\n");
            continue;
        }

        return (int)val;
    }
}

double get_valid_double(const char *prompt) {
    char buffer[64];
    char *endptr;
    double val;

    while (1) {
        printf("%s", prompt);
        get_input_string(buffer, sizeof(buffer));

        if (buffer[0] == '\0') continue;

        // Convert string to double
        val = strtod(buffer, &endptr);

        if (endptr == buffer) {
            printf("Error: Please enter a valid number.\n");
            continue;
        }
        
        // Check for trailing garbage
        while (isspace((unsigned char)*endptr)) endptr++;
        
        if (*endptr != '\0') {
            printf("Error: Invalid characters. Just enter the number here.\n");
            continue;
        }

        return val;
    }
}
