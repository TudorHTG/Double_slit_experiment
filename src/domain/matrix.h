#ifndef MATRIX_H
#define MATRIX_H
#include "vector.h"

typedef struct {
    int rows;
    int cols;
    double* data;

}matrix;

matrix* create_matrix(int rows, int cols);
void destroy_matrix(matrix* m);

int get_matrix_rows(const matrix* m);
int get_matrix_cols(const matrix* m);
double get_matrix_at(const matrix* m, int row, int col);
void set_matrix_at(matrix* m, int row, int col, double value);

matrix* add_matrices(const matrix* a, const matrix* b);
matrix* scale_matrix(const matrix* m, double scalar);
vector* multiply_matrix_vector(const matrix* m, const vector* v);
matrix* multiply_matrices(const matrix* a, const matrix* b);

#endif