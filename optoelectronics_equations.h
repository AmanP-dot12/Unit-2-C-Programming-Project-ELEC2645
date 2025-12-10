#ifndef OPTOELECTRONICS_EQUATIONS_H
#define OPTOELECTRONICS_EQUATIONS_H

// Calculates photon energy in eV from wavelength
double calculate_photon_energy_ev(double wavelength_m);

// Calculates Critical Angle for LED extraction
double calculate_critical_angle(double n1, double n2);

// Calculates energy levels in an infinite quantum well
double calculate_quantum_well_energy(double width_m, double effective_mass_ratio, int n);

// Calculates Fabry-Perot mode spacing
double calculate_mode_spacing(double wavelength_m, double refractive_index, double length_m);

#endif