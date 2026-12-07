#include "vector.h"
#include <stdio.h>
int main() {
    double a[] = {3.0, 4.0};
    double b[] = {1.0, 2.0};
    double values[] = {1.0, 2.0, 3.0};
    vector *v = create_vector_from_array(3, values);

    print_vector(v);
    destroy_vector(v);

    vector* v1 = create_vector_from_array(2, a);
    vector* v2 = create_vector_from_array(2, b);

    printf("v1 = ");
    print_vector(v1);
    printf("v2 = ");
    print_vector(v2);

    // 1. Test adunare: (3,4) + (1,2) = (4,6)
    vector* sum = add_vectors(v1, v2);
    printf("v1 + v2 = ");
    print_vector(sum);

    // 2. Test inmultire cu scalar: 2.5 * (1,2) = (2.5, 5.0)
    vector* scaled = scale_vector(v2, 2.5);
    printf("2.5 * v2 = ");
    print_vector(scaled);

    // 3. Test produs scalar: 3*1 + 4*2 = 11.00
    printf("v1 . v2 = %.2f\n", dot_product(v1, v2));

    // 4. Test norma euclidiana: sqrt(3^2 + 4^2) = 5.00
    printf("||v1|| = %.2f\n", vector_norm(v1));

    // 5. Test bounds checking (trebuie sa afiseze eroare, nu sa crape)
    printf("Testing out-of-bounds access:\n");
    get_vector_at(v1, 10);

    // Eliberam TOT ce a fost alocat pe Heap (inclusiv sum si scaled!)
    destroy_vector(v1);
    destroy_vector(v2);
    destroy_vector(sum);
    destroy_vector(scaled);

    return 0;
}




