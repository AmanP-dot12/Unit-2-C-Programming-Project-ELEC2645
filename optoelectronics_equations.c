#include <math.h>
#include <stdio.h>
#include "optoelectronics_equations.h"
#include "constants.h"
#include "unit_conversions.h"

double calculate_photon_energy_ev(double wavelength_m) {
    // E = hc / lambda
    // Result in Joules, convert to eV
    double energy_joules = (H * C) / wavelength_m;
    return joules_to_ev(energy_joules);
}

double calculate_critical_angle(double n_semiconductor, double n_surrounding) {
    // Snell's law: sin(theta_c) = n2 / n1
    if (n_semiconductor <= n_surrounding) {
        return 90.0; // No TIR if light goes to denser medium
    }
    double angle_rad = asin(n_surrounding / n_semiconductor);
    return angle_rad * (180.0 / PI); // Convert to degrees
}

double calculate_quantum_well_energy(double width_m, double effective_mass_ratio, int n) {
    // E_n = (h^2 * n^2) / (8 * m* * L^2)
    
    double m_star = effective_mass_ratio * M0;
    double numerator = pow(H, 2) * pow(n, 2);
    double denominator = 8 * m_star * pow(width_m, 2);
    
    double energy_joules = numerator / denominator;
    return joules_to_ev(energy_joules); // Usually desired in eV
}

double calculate_mode_spacing(double wavelength_m, double refractive_index, double length_m) {
    // Delta_lambda = lambda^2 / (2 * n * L)
    return (wavelength_m * wavelength_m) / (2 * refractive_index * length_m);
}