
#include "matrix.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

static bool is_valid_matrix(const matrix* m) {
    return m != NULL && m->data != NULL && m->rows > 0 && m->cols > 0;
}

static bool is_valid_position(const matrix* m, int row, int col) {
    return is_valid_matrix(m) && row >= 0 && row < m->rows && col >= 0 && col < m->cols;
}

matrix* create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return NULL;
    }

    matrix* m = (matrix*)malloc(sizeof(matrix));
    if (m == NULL) {
        return NULL;
    }

    m->data = (double*)calloc((size_t)rows * (size_t)cols, sizeof(double));
    if (m->data == NULL) {
        free(m);
        return NULL;
    }

    m->rows = rows;
    m->cols = cols;
    return m;
}

void destroy_matrix(matrix* m) {
    if (m != NULL) {
        free(m->data);
        m->data = NULL;
        m->rows = 0;
        m->cols = 0;
        free(m);
    }
}

int get_matrix_rows(const matrix* m) {
    if (!is_valid_matrix(m)) {
        return -1;
    }
    return m->rows;
}

int get_matrix_cols(const matrix* m) {
    if (!is_valid_matrix(m)) {
        return -1;
    }
    return m->cols;
}

double get_matrix_at(const matrix* m, int row, int col) {
    if (!is_valid_position(m, row, col)) {
        return NAN;
    }
    return m->data[row * m->cols + col];
}

void set_matrix_at(matrix* m, int row, int col, double value) {
    if (!is_valid_position(m, row, col) || !isfinite(value)) {
        return;
    }
    m->data[row * m->cols + col] = value;
}

matrix* add_matrices(const matrix* a, const matrix* b) {
    if (!is_valid_matrix(a) || !is_valid_matrix(b)) {
        return NULL;
    }
    if (a->rows != b->rows || a->cols != b->cols) {
        return NULL;
    }

    matrix* result = create_matrix(a->rows, a->cols);
    if (result == NULL) {
        return NULL;
    }

    int total = a->rows * a->cols;
    for (int i = 0; i < total; i++) {
        result->data[i] = a->data[i] + b->data[i];
    }
    return result;
}

matrix* scale_matrix(const matrix* m, double scalar) {
    if (!is_valid_matrix(m) || !isfinite(scalar)) {
        return NULL;
    }

    matrix* result = create_matrix(m->rows, m->cols);
    if (result == NULL) {
        return NULL;
    }

    int total = m->rows * m->cols;
    for (int i = 0; i < total; i++) {
        result->data[i] = m->data[i] * scalar;
    }
    return result;
}

vector* multiply_matrix_vector(const matrix* m, const vector* v) {
    if (!is_valid_matrix(m) || v == NULL || v->data == NULL || v->size <= 0) {
        return NULL;
    }
    if (m->cols != v->size) {
        return NULL;
    }

    vector* result = create_vector(m->rows);
    if (result == NULL) {
        return NULL;
    }

    for (int r = 0; r < m->rows; r++) {
        double sum = 0.0;
        for (int c = 0; c < m->cols; c++) {
            sum += m->data[r * m->cols + c] * v->data[c];
        }
        result->data[r] = sum;
    }
    return result;
}

matrix* multiply_matrices(const matrix* a, const matrix* b) {
    if (!is_valid_matrix(a) || !is_valid_matrix(b)) {
        return NULL;
    }
    if (a->cols != b->rows) {
        return NULL;
    }

    matrix* result = create_matrix(a->rows, b->cols);
    if (result == NULL) {
        return NULL;
    }

    for (int r = 0; r < a->rows; r++) {
        for (int c = 0; c < b->cols; c++) {
            double sum = 0.0;
            for (int k = 0; k < a->cols; k++) {
                sum += a->data[r * a->cols + k] * b->data[k * b->cols + c];
            }
            result->data[r * b->cols + c] = sum;
        }
    }
    return result;
}