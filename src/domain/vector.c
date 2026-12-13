#include "vector.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

static bool is_valid_vector(const vector* v) {
    if (v == NULL || v->data == NULL || v->size <= 0) {
        return false;
    }

    for (int i = 0; i < v->size; i++) {
        if (!isfinite(v->data[i])) {
            return false;
        }
    }
    return true;
}

static bool is_valid_index(const vector* v, int index) {
    return is_valid_vector(v) && index >= 0 && index < v->size;
}

vector* create_vector(int _size) {
    if (_size <= 0) {
        return NULL;
    }

    vector* v = (vector*)malloc(sizeof(vector));
    if (v == NULL) {
        return NULL;
    }

    v->data = (double*)calloc((size_t)_size, sizeof(double));
    if (v->data == NULL) {
        free(v);
        return NULL;
    }

    v->size = _size;
    return v;
}

vector* create_vector_from_array(int _size, double _values[]) {
    if (_size <= 0 || _values == NULL) {
        return NULL;
    }

    for (int i = 0; i < _size; i++) {
        if (!isfinite(_values[i])) {
            return NULL;
        }
    }

    vector* v = create_vector(_size);
    if (v == NULL) {
        return NULL;
    }

    for (int i = 0; i < _size; i++) {
        v->data[i] = _values[i];
    }
    return v;
}

void destroy_vector(vector* v) {
    if (v != NULL) {
        free(v->data);
        v->data = NULL;
        v->size = 0;
        free(v);
    }
}

int get_vector_size(vector* v) {
    if (!is_valid_vector(v)) {
        return -1;
    }
    return v->size;
}

double get_vector_at(vector* v, int index) {
    if (!is_valid_index(v, index)) {
        return NAN;
    }
    return v->data[index];
}

void set_vector_at(vector* v, int index, double value) {
    if (!is_valid_index(v, index) || !isfinite(value)) {
        return;
    }
    v->data[index] = value;
}

vector* add_vectors(vector* v1, vector* v2) {
    if (!is_valid_vector(v1) || !is_valid_vector(v2)) {
        return NULL;
    }
    if (v1->size != v2->size) {
        return NULL;
    }

    vector* result = create_vector(v1->size);
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < v1->size; i++) {
        double value = v1->data[i] + v2->data[i];
        if (!isfinite(value)) {
            destroy_vector(result);
            return NULL;
        }
        result->data[i] = value;
    }
    return result;
}

vector* scale_vector(vector* v, double scalar) {
    if (!is_valid_vector(v) || !isfinite(scalar)) {
        return NULL;
    }

    vector* result = create_vector(v->size);
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < v->size; i++) {
        double value = v->data[i] * scalar;
        if (!isfinite(value)) {
            destroy_vector(result);
            return NULL;
        }
        result->data[i] = value;
    }
    return result;
}

double dot_product(vector* v1, vector* v2) {
    if (!is_valid_vector(v1) || !is_valid_vector(v2)) {
        return NAN;
    }
    if (v1->size != v2->size) {
        return NAN;
    }

    double sum = 0.0;
    for (int i = 0; i < v1->size; i++) {
        double product = v1->data[i] * v2->data[i];
        if (!isfinite(product)) {
            return NAN;
        }
        sum += product;
        if (!isfinite(sum)) {
            return NAN;
        }
    }
    return sum;
}

double vector_norm(vector* v) {
    if (!is_valid_vector(v)) {
        return NAN;
    }

    double dot = dot_product(v, v);
    if (!isfinite(dot) || dot < 0.0) {
        return NAN;
    }
    return sqrt(dot);
}
