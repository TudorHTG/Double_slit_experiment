#include "gui.h"
#include "raylib.h"
#include "simulation.h"
#include "validator.h"
#include <stdio.h>


static Color wave_to_color(double value) {
    double norm = (value + 2.0) / 4.0;
    if (norm < 0.0) norm = 0.0;
    if (norm > 1.0) norm = 1.0;

    unsigned char r = (unsigned char)(norm * norm * 180.0);
    unsigned char g = (unsigned char)(norm * 220.0);
    unsigned char b = (unsigned char)(40.0 + norm * 215.0);
    return (Color){ r, g, b, 255 };
}

void run_gui(void) {
    SimParams default_params = { 80, 100, 8.0, 24.0, 12.0, 0.05 };
    Simulation* sim = create_simulation(default_params);
    if (sim == NULL) {
        printf("Error: could not create simulation.\n");
        return;
    }

    int cell_size = 6;
    int grid_x = 30;
    int grid_y = 60;
    int grid_w = sim->params.cols * cell_size;
    int grid_h = sim->params.rows * cell_size;

    int screen_x = grid_x + grid_w + 25;
    int screen_w = 210;

    int win_w = screen_x + screen_w + 30;
    int win_h = grid_y + grid_h + 60;

    InitWindow(win_w, win_h, "Double-Slit Experiment Simulation");
    SetTargetFPS(60);

    bool paused = false;

    while (!WindowShouldClose()) {
        // Pause / Resume
        if (IsKeyPressed(KEY_SPACE)) {
            paused = !paused;
        }


        if (IsKeyPressed(KEY_R)) {
            sim->params = default_params;
            sim->time = 0.0;
            compute_wave_frame(sim);
        }


        if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP)) {
            double next = sim->params.wavelength + 0.5;
            if (is_valid_wavelength(next)) {
                sim->params.wavelength = next;
                compute_wave_frame(sim);
            }
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN)) {
            double next = sim->params.wavelength - 0.5;
            if (next >= 2.0 && is_valid_wavelength(next)) {
                sim->params.wavelength = next;
                compute_wave_frame(sim);
            }
        }


        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
            double next = sim->params.slit_distance + 2.0;
            if (is_valid_slit_distance(next, sim->params.rows)) {
                sim->params.slit_distance = next;
                compute_wave_frame(sim);
            }
        }
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
            double next = sim->params.slit_distance - 2.0;
            if (next >= 2.0 && is_valid_slit_distance(next, sim->params.rows)) {
                sim->params.slit_distance = next;
                compute_wave_frame(sim);
            }
        }

        if (!paused) {
            step_simulation(sim);
        }

        BeginDrawing();
        ClearBackground((Color){ 18, 22, 30, 255 });

        DrawText("Double-Slit Wave Interference", grid_x, 15, 22, RAYWHITE);
        DrawText(
            TextFormat("Wavelength: %.1f   Slit Distance: %.1f   Time: %.2f%s",
                       sim->params.wavelength,
                       sim->params.slit_distance,
                       sim->time,
                       paused ? "   [PAUSED]" : ""),
            grid_x, 40, 16, LIGHTGRAY
        );

        // Draw the 2D wave grid
        for (int r = 0; r < sim->params.rows; r++) {
            for (int c = 0; c < sim->params.cols; c++) {
                double val = get_matrix_at(sim->grid, r, c);
                DrawRectangle(
                    grid_x + c * cell_size,
                    grid_y + r * cell_size,
                    cell_size,
                    cell_size,
                    wave_to_color(val)
                );
            }
        }
        DrawRectangleLines(grid_x, grid_y, grid_w, grid_h, GRAY);


        double center = (sim->params.rows - 1) / 2.0;
        int slit1_y = grid_y + (int)((center - sim->params.slit_distance / 2.0) * cell_size);
        int slit2_y = grid_y + (int)((center + sim->params.slit_distance / 2.0) * cell_size);

        DrawRectangle(grid_x - 8, grid_y, 6, grid_h, DARKGRAY);
        DrawRectangle(grid_x - 8, slit1_y - 3, 8, 8, YELLOW);
        DrawRectangle(grid_x - 8, slit2_y - 3, 8, 8, YELLOW);


        DrawText("Screen Intensity", screen_x, 38, 16, GOLD);
        DrawRectangle(screen_x, grid_y, screen_w, grid_h, (Color){ 10, 12, 18, 255 });

        vector* intensity = get_screen_intensity(sim);
        if (intensity != NULL) {
            for (int r = 0; r < sim->params.rows; r++) {
                double val = get_vector_at(intensity, r);
                int bar_w = (int)((val / 4.0) * (screen_w - 10));
                DrawRectangle(
                    screen_x + 4,
                    grid_y + r * cell_size,
                    bar_w,
                    cell_size,
                    GOLD
                );
            }
            destroy_vector(intensity);
        }
        DrawRectangleLines(screen_x, grid_y, screen_w, grid_h, GRAY);


        DrawText(
            "UP/DOWN: Wavelength  |  LEFT/RIGHT: Slit Distance  |  SPACE: Pause  |  R: Reset",
            grid_x, grid_y + grid_h + 20, 16, LIGHTGRAY
        );

        EndDrawing();
    }

    CloseWindow();
    destroy_simulation(sim);
}