#include "vector.h"

int main(void) {
    double values[] = {1.0, 2.0, 3.0};
    vector *v = create_vector_from_array(3, values);

    print_vector(v);
    destroy_vector(v);

    return 0;
}
