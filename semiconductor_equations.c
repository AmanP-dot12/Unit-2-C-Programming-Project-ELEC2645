#include <math.h>
#include <stdio.h>
#include "semiconductor_equations.h"
#include "constants.h"
#include "unit_conversions.h"

double calculate_intrinsic_density(double Nc, double Nv, double Eg_eV, double T_Kelvin) {
    // Formula: ni^2 = Nc * Nv * exp(-Eg / kT)
    // kT must be in eV for this calculation to match Eg_eV
    
    double kT_eV = (KB * T_Kelvin) / Q;
    
    double ni_squared = Nc * Nv * exp(-Eg_eV / kT_eV);
    return sqrt(ni_squared);
}

double calculate_builtin_potential(double Na, double Nd, double ni, double T_Kelvin) {
    // Formula: V0 = (kT/q) * ln((Na * Nd) / ni^2)
    
    double Vt = (KB * T_Kelvin) / Q; // Thermal voltage
    double V0 = Vt * log((Na * Nd) / (ni * ni));
    return V0;
}

double calculate_depletion_width(double Na, double Nd, double V0, double V_bias, double epsilon_r) {
    // Formula: W = sqrt( (2 * eps * (Na + Nd) * (V0 - V_bias)) / (q * Na * Nd) )
    
    double eps = epsilon_r * EPS_0;
    double voltage_term = V0 - V_bias;
    
    // Check for forward bias exceeding V0 (physical limit in simple model)
    if (voltage_term <= 0) {
        printf("Warning: Forward bias exceeds built-in potential. Model invalid.\n");
        return 0.0;
    }

    double numerator = 2.0 * eps * (Na + Nd) * voltage_term;
    double denominator = Q * Na * Nd;
    
    return sqrt(numerator / denominator);
}

double calculate_thermal_voltage(double T_Kelvin) {
    return (KB * T_Kelvin) / Q;
}