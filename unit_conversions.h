#ifndef UNIT_CONVERSIONS_H
#define UNIT_CONVERSIONS_H

// Prompts user for a value with an optional SI prefix (n, u, m, k, M, G)
// Returns the value in base SI units.
double get_value_with_prefix(const char *prompt);

// Conversion functions
double joules_to_ev(double joules);
double ev_to_joules(double ev);

// Helper to convert wavelength to meters if user enters nm, um, etc.
double get_wavelength_in_meters(const char *prompt);

#endif