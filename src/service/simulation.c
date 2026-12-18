#include "simulation.h"
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

static double distance(double r1, double c1, double r2, double c2) {
    double dr = r1 - r2;
    double dc = c1 - c2;
    return sqrt(dr * dr + dc * dc);
}

Simulation* create_simulation(SimParams params) {
    if (!is_valid_params(&params)) {
        return NULL;
    }

    Simulation* sim = (Simulation*)malloc(sizeof(Simulation));
    if (sim == NULL) {
        return NULL;
    }

    sim->grid = create_matrix(params.rows, params.cols);
    if (sim->grid == NULL) {
        free(sim);
        return NULL;
    }

    sim->params = params;
    sim->time = 0.0;

    compute_wave_frame(sim);
    return sim;
}

void destroy_simulation(Simulation* sim) {
    if (sim != NULL) {
        destroy_matrix(sim->grid);
        sim->grid = NULL;
        free(sim);
    }
}

bool compute_wave_frame(Simulation* sim) {
    if (sim == NULL || sim->grid == NULL || !is_valid_params(&sim->params)) {
        return false;
    }
    if (!isfinite(sim->time)) {
        return false;
    }

    int rows = sim->params.rows;
    int cols = sim->params.cols;

    double center_row = (rows - 1) / 2.0;
    double slit1_row = center_row - sim->params.slit_distance / 2.0;
    double slit2_row = center_row + sim->params.slit_distance / 2.0;

    double k = 2.0 * PI / sim->params.wavelength;
    double omega = k * sim->params.speed;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            double d1 = distance(r, c, slit1_row, 0.0);
            double d2 = distance(r, c, slit2_row, 0.0);

            double wave1 = sin(k * d1 - omega * sim->time);
            double wave2 = sin(k * d2 - omega * sim->time);

            set_matrix_at(sim->grid, r, c, wave1 + wave2);
        }
    }

    return true;
}

bool step_simulation(Simulation* sim) {
    if (sim == NULL || !is_valid_params(&sim->params)) {
        return false;
    }

    sim->time += sim->params.dt;
    return compute_wave_frame(sim);
}

vector* get_screen_intensity(const Simulation* sim) {
    if (sim == NULL || sim->grid == NULL) {
        return NULL;
    }

    int rows = get_matrix_rows(sim->grid);
    int last_col = get_matrix_cols(sim->grid) - 1;
    if (rows <= 0 || last_col < 0) {
        return NULL;
    }

    vector* screen = create_vector(rows);
    if (screen == NULL) {
        return NULL;
    }

    for (int r = 0; r < rows; r++) {
        double amp = get_matrix_at(sim->grid, r, last_col);
        set_vector_at(screen, r, amp * amp);
    }

    return screen;
}