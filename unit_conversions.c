#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "unit_conversions.h"
#include "input_validation.h"
#include "constants.h"

double get_value_with_prefix(const char *prompt) {
    char buffer[64];
    char *endptr;
    double val;
    double multiplier = 1.0;

    while (1) {
        printf("%s (e.g., 10n, 5k, 2.5): ", prompt);
        get_input_string(buffer, sizeof(buffer));

        if (buffer[0] == '\0') continue;

        val = strtod(buffer, &endptr);

        if (endptr == buffer) {
            printf("Error: Invalid number format.\n");
            continue;
        }

        // Skip whitespaces to find the prefix
        while (isspace((unsigned char)*endptr)) endptr++;

        // Check prefix
        if (*endptr != '\0') {
            switch (*endptr) {
                case 'f': multiplier = 1e-15; break; // femto
                case 'p': multiplier = 1e-12; break; // pico
                case 'n': multiplier = 1e-9;  break; // nano
                case 'u': multiplier = 1e-6;  break; // micro
                case 'm': multiplier = 1e-3;  break; // milli
                case 'k': multiplier = 1e3;   break; // kilo
                case 'M': multiplier = 1e6;   break; // mega
                case 'G': multiplier = 1e9;   break; // giga
                default:
                    printf("Error: Unknown prefix '%c'. Use f, p, n, u, m, k, M, G.\n", *endptr);
                    continue; 
            }
        }

        return val * multiplier;
    }
}

double joules_to_ev(double joules) {
    return joules / Q;
}

double ev_to_joules(double ev) {
    return ev * Q;
}

double get_wavelength_in_meters(const char *prompt) {
    printf("--- Wavelength Entry ---\n");
    return get_value_with_prefix(prompt);
}