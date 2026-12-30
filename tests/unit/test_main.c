#include "unity.h"

void run_vector_tests(void);
void run_matrix_tests(void);
void run_simulation_tests(void);

void setUp(void) {}
void tearDown(void) {}

int main(void) {
    UNITY_BEGIN();
    run_vector_tests();
    run_matrix_tests();
    run_simulation_tests();
    return UNITY_END();
}