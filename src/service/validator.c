#include "validator.h"
#include <math.h>
#include <stddef.h>

bool is_valid_grid_size(int rows, int cols) {
    return rows >= 10 && rows <= 500 && cols >= 10 && cols <= 500;
}

bool is_valid_wavelength(double wavelength) {
    return isfinite(wavelength) && wavelength > 0.0 && wavelength <= 100.0;
}

bool is_valid_slit_distance(double slit_distance, int rows) {
    return isfinite(slit_distance) && slit_distance > 0.0 && slit_distance < rows;
}

bool is_valid_speed(double speed) {
    return isfinite(speed) && speed > 0.0 && speed <= 100.0;
}

bool is_valid_time_step(double dt) {
    return isfinite(dt) && dt > 0.0 && dt <= 1.0;
}

bool is_valid_params(const SimParams* p) {
    if (p == NULL) {
        return false;
    }
    if (!is_valid_grid_size(p->rows, p->cols)) {
        return false;
    }
    if (!is_valid_wavelength(p->wavelength)) {
        return false;
    }
    if (!is_valid_slit_distance(p->slit_distance, p->rows)) {
        return false;
    }
    if (!is_valid_speed(p->speed)) {
        return false;
    }
    if (!is_valid_time_step(p->dt)) {
        return false;
    }
    return true;
}