#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <stdbool.h>

typedef struct {
    int rows;
    int cols;
    double wavelength;
    double slit_distance;
    double speed;
    double dt;
} SimParams;

bool is_valid_grid_size(int rows, int cols);
bool is_valid_wavelength(double wavelength);
bool is_valid_slit_distance(double slit_distance, int rows);
bool is_valid_speed(double speed);
bool is_valid_time_step(double dt);
bool is_valid_params(const SimParams* p);

#endif