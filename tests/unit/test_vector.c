#include "unity.h"
#include "vector.h"
#include <math.h>

void test_vector_create_and_access(void) {
    TEST_ASSERT_NULL(create_vector(0));
    TEST_ASSERT_NULL(create_vector(-3));
    TEST_ASSERT_EQUAL_INT(-1, get_vector_size(NULL));

    vector* v = create_vector(3);
    TEST_ASSERT_NOT_NULL(v);
    TEST_ASSERT_EQUAL_INT(3, get_vector_size(v));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 0.0, get_vector_at(v, 0));

    set_vector_at(v, 1, 5.5);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 5.5, get_vector_at(v, 1));

    // invalid sets should be ignored
    set_vector_at(v, -1, 9.0);
    set_vector_at(v, 5, 9.0);
    set_vector_at(v, 1, NAN);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 5.5, get_vector_at(v, 1));

    // invalid gets should return NAN
    TEST_ASSERT_TRUE(isnan(get_vector_at(v, -1)));
    TEST_ASSERT_TRUE(isnan(get_vector_at(v, 3)));
    TEST_ASSERT_TRUE(isnan(get_vector_at(NULL, 0)));

    destroy_vector(v);
    destroy_vector(NULL);
}

void test_vector_from_array(void) {
    double vals[] = {1.0, 2.0, 3.0};
    vector* v = create_vector_from_array(3, vals);
    TEST_ASSERT_NOT_NULL(v);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 2.0, get_vector_at(v, 1));
    destroy_vector(v);

    double bad_vals[] = {1.0, NAN, 3.0};
    TEST_ASSERT_NULL(create_vector_from_array(3, bad_vals));
    TEST_ASSERT_NULL(create_vector_from_array(3, NULL));
    TEST_ASSERT_NULL(create_vector_from_array(0, vals));
}

void test_vector_math(void) {
    double a_vals[] = {3.0, 4.0};
    double b_vals[] = {1.0, 2.0};
    vector* a = create_vector_from_array(2, a_vals);
    vector* b = create_vector_from_array(2, b_vals);
    vector* c = create_vector(3);

    // add
    vector* sum = add_vectors(a, b);
    TEST_ASSERT_NOT_NULL(sum);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 4.0, get_vector_at(sum, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 6.0, get_vector_at(sum, 1));
    TEST_ASSERT_NULL(add_vectors(a, c));
    TEST_ASSERT_NULL(add_vectors(NULL, b));

    // scale
    vector* scaled = scale_vector(a, 2.0);
    TEST_ASSERT_NOT_NULL(scaled);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 6.0, get_vector_at(scaled, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 8.0, get_vector_at(scaled, 1));
    TEST_ASSERT_NULL(scale_vector(a, NAN));
    TEST_ASSERT_NULL(scale_vector(NULL, 2.0));

    // dot product and norm
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 11.0, dot_product(a, b));
    TEST_ASSERT_TRUE(isnan(dot_product(a, c)));
    TEST_ASSERT_TRUE(isnan(dot_product(NULL, b)));

    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 5.0, vector_norm(a));
    TEST_ASSERT_TRUE(isnan(vector_norm(NULL)));

    destroy_vector(a);
    destroy_vector(b);
    destroy_vector(c);
    destroy_vector(sum);
    destroy_vector(scaled);
}

void run_vector_tests(void) {
    RUN_TEST(test_vector_create_and_access);
    RUN_TEST(test_vector_from_array);
    RUN_TEST(test_vector_math);
}