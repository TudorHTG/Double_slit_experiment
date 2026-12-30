
#include "unity.h"
#include "simulation.h"
#include <math.h>

void test_simulation_create_and_invalid_params(void) {
    TEST_ASSERT_FALSE(is_valid_params(NULL));
    SimParams bad_grid = {5, 30, 5.0, 2.0, 1.0, 0.1};
    SimParams bad_wave = {21, 30, -5.0, 6.0, 1.0, 0.1};
    SimParams bad_slits = {21, 30, 5.0, 25.0, 1.0, 0.1};
    SimParams bad_speed = {21, 30, 5.0, 6.0, 0.0, 0.1};
    SimParams bad_dt = {21, 30, 5.0, 6.0, 1.0, 5.0};
    SimParams nan_wave = {21, 30, NAN, 6.0, 1.0, 0.1};

    TEST_ASSERT_NULL(create_simulation(bad_grid));
    TEST_ASSERT_NULL(create_simulation(bad_wave));
    TEST_ASSERT_NULL(create_simulation(bad_slits));
    TEST_ASSERT_NULL(create_simulation(bad_speed));
    TEST_ASSERT_NULL(create_simulation(bad_dt));
    TEST_ASSERT_NULL(create_simulation(nan_wave));

    SimParams valid = {21, 30, 5.0, 6.0, 1.0, 0.1};
    Simulation* sim = create_simulation(valid);
    TEST_ASSERT_NOT_NULL(sim);
    TEST_ASSERT_NOT_NULL(sim->grid);
    TEST_ASSERT_EQUAL_INT(21, get_matrix_rows(sim->grid));
    TEST_ASSERT_EQUAL_INT(30, get_matrix_cols(sim->grid));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 0.0, sim->time);

    destroy_simulation(sim);
    destroy_simulation(NULL);
}

void test_simulation_wave_values_and_symmetry(void) {
    TEST_ASSERT_FALSE(compute_wave_frame(NULL));

    SimParams params = {21, 30, 5.0, 6.0, 1.0, 0.1};
    Simulation* sim = create_simulation(params);
    TEST_ASSERT_NOT_NULL(sim);

    // sin + sin must stay between -2 and 2
    for (int r = 0; r < params.rows; r++) {
        for (int c = 0; c < params.cols; c++) {
            double val = get_matrix_at(sim->grid, r, c);
            TEST_ASSERT_TRUE(isfinite(val));
            TEST_ASSERT_TRUE(val >= -2.0001 && val <= 2.0001);
        }
    }


    for (int r = 0; r < params.rows / 2; r++) {
        double top = get_matrix_at(sim->grid, r, params.cols - 1);
        double bottom = get_matrix_at(sim->grid, params.rows - 1 - r, params.cols - 1);
        TEST_ASSERT_DOUBLE_WITHIN(0.0001, top, bottom);
    }


    sim->time = NAN;
    TEST_ASSERT_FALSE(compute_wave_frame(sim));

    destroy_simulation(sim);
}

void test_simulation_step_and_screen_intensity(void) {
    TEST_ASSERT_FALSE(step_simulation(NULL));
    TEST_ASSERT_NULL(get_screen_intensity(NULL));

    SimParams params = {21, 30, 5.0, 6.0, 1.0, 0.1};
    Simulation* sim = create_simulation(params);
    TEST_ASSERT_NOT_NULL(sim);

    double before = get_matrix_at(sim->grid, 10, 29);

    TEST_ASSERT_TRUE(step_simulation(sim));
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 0.1, sim->time);

    double after = get_matrix_at(sim->grid, 10, 29);
    TEST_ASSERT_TRUE(fabs(after - before) > 0.0001);

    vector* screen = get_screen_intensity(sim);
    TEST_ASSERT_NOT_NULL(screen);
    TEST_ASSERT_EQUAL_INT(params.rows, get_vector_size(screen));

    for (int r = 0; r < params.rows; r++) {
        double amp = get_matrix_at(sim->grid, r, params.cols - 1);
        double intensity = get_vector_at(screen, r);
        TEST_ASSERT_TRUE(intensity >= 0.0 && intensity <= 4.0001);
        TEST_ASSERT_DOUBLE_WITHIN(0.0001, amp * amp, intensity);
    }

    destroy_vector(screen);
    destroy_simulation(sim);
}

void run_simulation_tests(void) {
    RUN_TEST(test_simulation_create_and_invalid_params);
    RUN_TEST(test_simulation_wave_values_and_symmetry);
    RUN_TEST(test_simulation_step_and_screen_intensity);
}
