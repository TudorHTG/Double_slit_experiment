#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    int size;
    double* data;
} vector;


vector* create_vector(int _size);
vector* create_vector_from_array(int _size, double _values[]);
void destroy_vector(vector* v);


int get_vector_size(vector* v);
double get_vector_at(vector* v, int index);
void set_vector_at(vector* v, int index, double value);
void print_vector(vector* v);

#endif