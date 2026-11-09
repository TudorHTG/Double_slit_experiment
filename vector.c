#include "vector.h"
#include <stdio.h>
#include <stdlib.h>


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