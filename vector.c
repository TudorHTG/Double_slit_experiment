#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


vector* create_vector(int _size) {
    vector* v = (vector*)malloc(sizeof(vector));
    v->size = _size;
    v->data = (double*)malloc(_size * sizeof(double));

    for (int i = 0; i < _size; i++) {
        v->data[i] = 0.0;
    }
    return v;
}

vector* create_vector_from_array(int _size, double _values[]) {
    vector* v = create_vector(_size);
    for (int i = 0; i < _size; i++) {
        v->data[i] = _values[i];
    }
    return v;
}

void destroy_vector(vector* v) {
    if (v != NULL) {
        free(v->data); // FIRST: free the inner array of doubles
        free(v);       // SECOND: free the struct itself
    }
}

int get_vector_size(vector* v) {
    return v->size;
}

double get_vector_at(vector* v, int index) {
    return v->data[index];
}

void set_vector_at(vector* v, int index, double value) {
    v->data[index] = value;
}

void print_vector(vector* v) {
    printf("[ ");
    for (int i = 0; i < v->size; i++) {
        printf("%.2f ", v->data[i]);
    }
    printf("]\n");
}

vector* add_vectors(vector* v1, vector* v2) {
    if (v1->size != v2->size) {
        fprintf(stderr, "Error: cannot add vectors of different sizes (%d vs %d)\n", v1->size, v2->size);
        return NULL;
    }
    vector* result = create_vector(v1->size);
    for (int i = 0; i < v1->size; i++) {
        result->data[i] = v1->data[i] + v2->data[i];
    }
    return result;
}

vector* scale_vector(vector* v, double scalar) {
    vector* result = create_vector(v->size);
    for (int i = 0; i < v->size; i++) {
        result->data[i] = v->data[i] * scalar;
    }
    return result;
}

double dot_product(vector* v1, vector* v2) {
    if (v1->size != v2->size) {
        fprintf(stderr, "Error: dot product requires equal sizes (%d vs %d)\n", v1->size, v2->size);
        return 0.0;
    }
    double sum = 0.0;
    for (int i = 0; i < v1->size; i++) {
        sum += v1->data[i] * v2->data[i];
    }
    return sum;
}

double vector_norm(vector* v) {
    return sqrt(dot_product(v, v));
}