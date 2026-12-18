#ifndef SIMULATION_H
#define SIMULATION_H

#include <stdbool.h>
#include "matrix.h"
#include "vector.h"
#include "validator.h"

typedef struct {
    SimParams params;
    matrix* grid;
    double time;
} Simulation;

Simulation* create_simulation(SimParams params);
void destroy_simulation(Simulation* sim);

bool compute_wave_frame(Simulation* sim);
bool step_simulation(Simulation* sim);
vector* get_screen_intensity(const Simulation* sim);

#endif