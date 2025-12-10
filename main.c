#include <stdio.h>
#include <stdlib.h>

// Link to the modular header files
#include "constants.h"
#include "input_validation.h"
#include "unit_conversions.h"
#include "semiconductor_equations.h"
#include "optoelectronics_equations.h"

// --- Data Structures ---
// Struct: IntrinsicCarrierState
// Purpose: Encapsulates to keep data grouped.
typedef struct {
    double Nc;
    double Nv;
    double Eg;
    double T;
    double result_ni;
} IntrinsicCarrierState;

// Struct: BuiltinPotentialState
// Purpose: Holds state for the PN junction potential calculation.
typedef struct {
    double Na;
    double Nd;
    double ni;
    double T;
    double result_V0;
} BuiltinPotentialState;

// Struct: DepletionWidthState
// Purpose: Holds state for depletion width, including bias and permittivity inputs.
typedef struct {
    double Na;
    double Nd;
    double V0;
    double V_bias;
    double eps_r;
    double result_W;
} DepletionWidthState;

// Struct: PhotonEnergyState
// Purpose: State for wavelength to energy conversion.
typedef struct {
    double lambda_m;
    double result_energy_ev;
} PhotonEnergyState;

// Struct: CriticalAngleState
// Purpose: State for Snell's law critical angle calculation.
typedef struct {
    double n1;
    double n2;
    double result_angle_deg;
} CriticalAngleState;

// Struct: QuantumWellState
// Purpose: State for Particle-in-a-Box energy level calculations.
typedef struct {
    double width_L;
    double mass_ratio;
    int quantum_n;
    double result_energy_ev;
} QuantumWellState;

// Struct: ConversionState
// Purpose: Encapsulates generic input/output for the unit converter tool.
typedef struct {
    double input_val;
    double result_val;
} ConversionState;

void run_semiconductor_mode();
void run_opto_mode();
void run_unit_converter();

// --- Main Controller ---

// Function: main
// Purpose: Initializes the application and runs the primary event loop.

int main() {
    printf("==================================================\n");
    printf("  Semiconductor & Optoelectronics Calculator\n");
    printf("==================================================\n");

    // Infinite loop allows multiple calculations without restarting
    while (1) {
        // Top Level Menu
        printf("\n=== MAIN MENU ===\n");
        printf("1. Semiconductor Physics Module\n");
        printf("2. Optoelectronics Module\n");
        printf("3. Unit Converter Tool\n");
        printf("4. Exit Application\n");

        // will use input_validation.c 
        int main_choice = get_valid_int("Please select a module (1-4): ");

        switch (main_choice) {
            case 1:
                run_semiconductor_mode();
                break;
            case 2:
                run_opto_mode();
                break;
            case 3:
                run_unit_converter();
                break;
            case 4:
                printf("\nExiting application. Goodbye!\n");
                return 0;
            default:
                printf("Error: Invalid selection. Please try again.\n");
        }
    }

    return 0;

}

// --- Sub-Menu Functions ---

// Function: run_semiconductor_mode
// Purpose: Displays the semiconductor physics menu and routes logic to specific solvers.
void run_semiconductor_mode() {
    int choice;
    printf("\n--- Semiconductor Physics Menu ---\n");
    printf("1. Calculate Intrinsic Carrier Density (ni)\n");
    printf("2. Calculate Built-in Potential (V0)\n");
    printf("3. Calculate Depletion Width (W)\n");
    printf("4. Return to Main Menu\n");
    
    choice = get_valid_int("Select an equation (1-4): ");

    if (choice == 1) {
        // Encapsulation: Instantiate a struct to hold the state for this specific calculation
        IntrinsicCarrierState state;
        IntrinsicCarrierState *p = &state;

        printf("\n>> Calculating Intrinsic Carrier Density (ni)\n");
        
        // Input Phase: Collect physical parameters
        p->Nc = get_value_with_prefix("Enter Effective DOS at CB edge (Nc) [m^-3]");
        p->Nv = get_value_with_prefix("Enter Effective DOS at VB edge (Nv) [m^-3]");
        // Eg is typically small (eV), so standard double parsing is sufficient
        p->Eg = get_valid_double("Enter Bandgap Energy (Eg) [eV]: "); 
        p->T  = get_valid_double("Enter Temperature (T) [Kelvin]: ");

        // Perform calculation using data from struct
        p->result_ni = calculate_intrinsic_density(p->Nc, p->Nv, p->Eg, p->T);
        
        //Output
        printf("----------------------------------------\n");
        printf("Result: ni = %.4e electrons/m^3\n", p->result_ni);
        printf("----------------------------------------\n");

    } else if (choice == 2) {
        // Encapsulation: Built-in Potential
        BuiltinPotentialState state;
        BuiltinPotentialState *p = &state;

        printf("\n>> Calculating Built-in Potential (V0)\n");

        p->Na = get_value_with_prefix("Enter Acceptor Doping (Na) [m^-3]");
        p->Nd = get_value_with_prefix("Enter Donor Doping (Nd) [m^-3]");
        p->ni = get_value_with_prefix("Enter Intrinsic Density (ni) [m^-3]");
        p->T  = get_valid_double("Enter Temperature (T) [Kelvin]: ");

        p->result_V0 = calculate_builtin_potential(p->Na, p->Nd, p->ni, p->T);

        printf("----------------------------------------\n");
        printf("Result: V0 = %.4f Volts\n", p->result_V0);
        printf("----------------------------------------\n");

    } else if (choice == 3) {
        // Encapsulation: Depletion Width
        DepletionWidthState state;
        DepletionWidthState *p = &state;

        printf("\n>> Calculating Depletion Width (W)\n");

        p->Na = get_value_with_prefix("Enter Acceptor Doping (Na) [m^-3]");
        p->Nd = get_value_with_prefix("Enter Donor Doping (Nd) [m^-3]");
        p->V0 = get_valid_double("Enter Built-in Potential (V0) [V]: ");
        p->V_bias = get_valid_double("Enter Applied Bias (V_bias) [V] (+ for forward, - for reverse): ");
        p->eps_r = get_valid_double("Enter Relative Permittivity (epsilon_r): ");

        p->result_W = calculate_depletion_width(p->Na, p->Nd, p->V0, p->V_bias, p->eps_r);

        if (p->result_W > 0.0) {
            printf("----------------------------------------\n");
            printf("Result: W = %.4e meters\n", p->result_W);
            printf("      : W = %.4f micrometers\n", p->result_W * 1e6);
            printf("----------------------------------------\n");
        }
    }
}

// Function: run_opto_mode
// Purpose: Displays the Optoelectronics menu and handles specific light-matter calculations.
void run_opto_mode() {
    int choice;
    printf("\n--- Optoelectronics Menu ---\n");
    printf("1. Photon Energy (Wavelength -> eV)\n");
    printf("2. Critical Angle (Snell's Law)\n");
    printf("3. Quantum Well Energy Levels (Particle in a box)\n");
    printf("4. Return to Main Menu\n");

    choice = get_valid_int("Select an equation (1-4): ");

if (choice == 1) {
        PhotonEnergyState state;
        PhotonEnergyState *p = &state;

        printf("\n>> Calculating Photon Energy\n");
        
        // Special helper for wavelength (handles nm, um easily)
        p->lambda_m = get_wavelength_in_meters("Enter Wavelength"); 
        
        p->result_energy_ev = calculate_photon_energy_ev(p->lambda_m);
        
        printf("----------------------------------------\n");
        printf("Result: Energy = %.4f eV\n", p->result_energy_ev);
        printf("----------------------------------------\n");

    } else if (choice == 2) {
        CriticalAngleState state;
        CriticalAngleState *p = &state;

        printf("\n>> Calculating Critical Angle for Light Extraction\n");
        
        p->n1 = get_valid_double("Enter Refractive Index of Semiconductor (n1): ");
        p->n2 = get_valid_double("Enter Refractive Index of Surroundings (n2): ");
        
        p->result_angle_deg = calculate_critical_angle(p->n1, p->n2);
        
        printf("----------------------------------------\n");
        printf("Result: Critical Angle = %.2f degrees\n", p->result_angle_deg);
        printf("----------------------------------------\n");

    } else if (choice == 3) {
        QuantumWellState state;
        QuantumWellState *p = &state;

        printf("\n>> Calculating Quantum Well Energy Levels\n");
        
        p->width_L = get_value_with_prefix("Enter Well Width (L) [m]");
        p->mass_ratio = get_valid_double("Enter Effective Mass Ratio (m*/m0) [e.g., 0.067 for GaAs]: ");
        p->quantum_n = get_valid_int("Enter Quantum Number (n) [Integer]: ");
        
        p->result_energy_ev = calculate_quantum_well_energy(p->width_L, p->mass_ratio, p->quantum_n);
        
        printf("----------------------------------------\n");
        printf("Result: E_%d = %.4f eV\n", p->quantum_n, p->result_energy_ev);
        printf("----------------------------------------\n");
    }
}

// Function: run_unit_converter
// Purpose: Utility function to verify unit conversions independently of physics logic.
void run_unit_converter() {
// Encapsulate conversion state
    ConversionState state;
    ConversionState *p = &state;

    printf("\n--- Unit Converter Utility ---\n");
    printf("1. Convert Joules to eV\n");
    printf("2. Convert eV to Joules\n");
    
    int choice = get_valid_int("Select option (1-2): ");
    
    if (choice == 1) {
        p->input_val = get_value_with_prefix("Enter energy in Joules");
        p->result_val = joules_to_ev(p->input_val);
        printf("Result: %.4f eV\n", p->result_val);
    } else if (choice == 2) {
        p->input_val = get_valid_double("Enter energy in eV: ");
        p->result_val = ev_to_joules(p->input_val);
        printf("Result: %.4e J\n", p->result_val);
    }
}
