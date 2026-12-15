#include "unity.h"
#include "matrix.h"
#include <math.h>

void test_matrix_create_and_access(void) {
    TEST_ASSERT_NULL(create_matrix(0, 3));
    TEST_ASSERT_NULL(create_matrix(2, -1));
    TEST_ASSERT_EQUAL_INT(-1, get_matrix_rows(NULL));
    TEST_ASSERT_EQUAL_INT(-1, get_matrix_cols(NULL));

    matrix* m = create_matrix(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    TEST_ASSERT_EQUAL_INT(2, get_matrix_rows(m));
    TEST_ASSERT_EQUAL_INT(3, get_matrix_cols(m));

    set_matrix_at(m, 1, 2, 7.5);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 7.5, get_matrix_at(m, 1, 2));

    // invalid sets and gets
    set_matrix_at(m, 5, 0, 1.0);
    set_matrix_at(m, 1, 2, INFINITY);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 7.5, get_matrix_at(m, 1, 2));

    TEST_ASSERT_TRUE(isnan(get_matrix_at(m, -1, 0)));
    TEST_ASSERT_TRUE(isnan(get_matrix_at(m, 0, 3)));
    TEST_ASSERT_TRUE(isnan(get_matrix_at(NULL, 0, 0)));

    destroy_matrix(m);
    destroy_matrix(NULL);
}

void test_matrix_add_and_scale(void) {
    matrix* a = create_matrix(2, 2);
    matrix* b = create_matrix(2, 2);
    matrix* wrong_size = create_matrix(2, 3);

    set_matrix_at(a, 0, 0, 1.0);
    set_matrix_at(a, 1, 1, 2.0);
    set_matrix_at(b, 0, 0, 3.0);
    set_matrix_at(b, 1, 1, 4.0);

    matrix* sum = add_matrices(a, b);
    TEST_ASSERT_NOT_NULL(sum);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 4.0, get_matrix_at(sum, 0, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 6.0, get_matrix_at(sum, 1, 1));
    TEST_ASSERT_NULL(add_matrices(a, wrong_size));
    TEST_ASSERT_NULL(add_matrices(NULL, b));

    matrix* scaled = scale_matrix(a, 3.0);
    TEST_ASSERT_NOT_NULL(scaled);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 3.0, get_matrix_at(scaled, 0, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 6.0, get_matrix_at(scaled, 1, 1));
    TEST_ASSERT_NULL(scale_matrix(a, NAN));
    TEST_ASSERT_NULL(scale_matrix(NULL, 3.0));

    destroy_matrix(a);
    destroy_matrix(b);
    destroy_matrix(wrong_size);
    destroy_matrix(sum);
    destroy_matrix(scaled);
}

void test_matrix_multiply(void) {
    // 2x2 matrix * 2x1 vector
    matrix* m = create_matrix(2, 2);
    set_matrix_at(m, 0, 0, 1.0);
    set_matrix_at(m, 0, 1, 2.0);
    set_matrix_at(m, 1, 0, 3.0);
    set_matrix_at(m, 1, 1, 4.0);

    double v_vals[] = {2.0, 1.0};
    vector* v = create_vector_from_array(2, v_vals);
    vector* bad_v = create_vector(3);

    vector* mv = multiply_matrix_vector(m, v);
    TEST_ASSERT_NOT_NULL(mv);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 4.0, get_vector_at(mv, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 10.0, get_vector_at(mv, 1));
    TEST_ASSERT_NULL(multiply_matrix_vector(m, bad_v));
    TEST_ASSERT_NULL(multiply_matrix_vector(NULL, v));

    // 2x2 matrix * 2x2 matrix
    matrix* prod = multiply_matrices(m, m);
    TEST_ASSERT_NOT_NULL(prod);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 7.0, get_matrix_at(prod, 0, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 10.0, get_matrix_at(prod, 0, 1));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 15.0, get_matrix_at(prod, 1, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 22.0, get_matrix_at(prod, 1, 1));

    matrix* bad_m = create_matrix(3, 2);
    TEST_ASSERT_NULL(multiply_matrices(m, bad_m));
    TEST_ASSERT_NULL(multiply_matrices(NULL, m));

    destroy_matrix(m);
    destroy_matrix(prod);
    destroy_matrix(bad_m);
    destroy_vector(v);
    destroy_vector(bad_v);
    destroy_vector(mv);
}

void run_matrix_tests(void) {
    RUN_TEST(test_matrix_create_and_access);
    RUN_TEST(test_matrix_add_and_scale);
    RUN_TEST(test_matrix_multiply);
}