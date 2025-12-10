#ifndef SEMICONDUCTOR_EQUATIONS_H
#define SEMICONDUCTOR_EQUATIONS_H

// Calculates intrinsic carrier density (ni) for a given bandgap and Temp
double calculate_intrinsic_density(double Nc, double Nv, double Eg_eV, double T_Kelvin);

// Calculates Built-in Potential (V0) of a PN junction
double calculate_builtin_potential(double Na, double Nd, double ni, double T_Kelvin);

// Calculates Depletion Width (W) at equilibrium or under bias
// Set V_bias = 0 for equilibrium width (W0)
double calculate_depletion_width(double Na, double Nd, double V0, double V_bias, double epsilon_r);

// Calculates Thermal Voltage (kT/q)
double calculate_thermal_voltage(double T_Kelvin);

#endif