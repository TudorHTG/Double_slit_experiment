# Double-Slit Experiment Simulation

A C99 simulation and live 2D visualization of the double-slit wave interference experiment, built with custom dynamic **Vector** and **Matrix** data structures and rendered with **raylib**.

![Simulation Preview](docs/images/default.png)

## Quick Start (Download & Run)

### Option 1: CLion (Easiest)
1. Click the green **Code** button at the top of this GitHub page and choose **Download ZIP** (or run `git clone <your-repo-url>`).
2. Unzip the folder and open it in **CLion** (**File → Open**, pick the folder that contains `CMakeLists.txt`).
3. If the project wizard pops up, leave the default bundled **MinGW** toolchain selected and click **OK**.
4. Wait about 1 minute for the **CMake** tab at the bottom to download `raylib` 5.5 automatically and print `[Finished]`.
5. Pick a target from the run dropdown at the top right and click **Run**:
   * **`double_slit_experiment`** — opens the graphical simulation window.
   * **`run_tests`** — runs all 9 Unity unit and integration tests.

### Option 2: Command Line
```bash
git clone <https://github.com/TudorHTG/Double_slit_experiment.git>
cd Double_slit_experiment
cmake -B build
cmake --build build
```

Then run the program and the tests:

* **Windows (PowerShell):**
  ```powershell
  .\build\double_slit_experiment.exe
  .\build\run_tests.exe
  ```
* **Linux / macOS:**
  ```bash
  ./build/double_slit_experiment
  ./build/run_tests
  ```

*(On Windows, if CMake does not pick MinGW automatically, run `cmake -B build -G "MinGW Makefiles"` instead.)*

### Prerequisites
* A **C99 compiler** (GCC / MinGW, bundled with CLion on Windows)
* **CMake 3.20+**
* **Internet connection** on the first build only (CMake downloads `raylib` 5.5 automatically via `FetchContent` — no manual library installation needed)
* *(Linux only)* Standard X11 and OpenGL development headers are typically needed to compile `raylib`.

## Controls

| Key | Action |
|-----|--------|
| `UP` / `DOWN` | Increase / decrease wavelength (by `0.5`, down to `2.0`) |
| `RIGHT` / `LEFT` | Increase / decrease slit distance (by `2.0`, down to `2.0`) |
| `SPACE` | Pause / resume the animation |
| `R` | Reset to default settings (`wavelength = 8.0`, `slit_distance = 24.0`, `time = 0.0`) |
| `ESC` or Close (`X`) | Exit and free all allocated memory |

For step-by-step instructions and screenshots of each state, see the **[User Manual](docs/USER_MANUAL.md)**.

## Features
* Custom dynamically allocated `vector` and `matrix` ADTs with input validation (`NULL` checks, dimension/bounds checks, `NaN`/`Inf` checks, and `malloc`/`calloc` failure checks).
* 2-source wave superposition across an `80 x 100` grid over time.
* Live detector screen on the right showing intensity (`amplitude^2`) bars from `0` to `4`.
* Interactive keyboard controls checked against `validator.c` before any parameter is changed.
* Unity unit and integration test suite with a saved `gcov` code coverage report.

## How the Physics Works (Short Version)
The `80 x 100` matrix represents a flat tank of water seen from above, with two yellow slits on the left wall (`col = 0`) sending out circular ripples. For every cell `(r, c)`, the simulation calculates the distance to Slit 1 (`d1`) and Slit 2 (`d2`) using the Pythagorean theorem and adds both waves together:

```text
wave = sin(k * d1 - omega * t) + sin(k * d2 - omega * t)
```

* `k = 2 * PI / wavelength` controls how tightly spaced the ripples are.
* `omega = k * speed` controls how fast the ripples move outward.
* Increasing `t` by `dt` each frame animates the wave motion.
* Values stay between `-2` and `+2`. Where two peaks meet, they reinforce each other (bright cyan); where a peak meets a trough, they cancel out (dark blue).
* The right-side gold panel plots `amplitude * amplitude` from the last column of the matrix to show the alternating bright and dark interference bands.

## Project Structure (3-Tier Architecture)

```text
Double_slit_experiment/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── USER_MANUAL.md            # Step-by-step guide with screenshots
│   ├── images/                   # Screenshots for README and user manual
│   └── coverage/
│       └── coverage_report.txt   # Saved gcov line-coverage report
├── src/
│   ├── domain/                   # Tier 1: Vector and Matrix ADTs (no I/O)
│   │   ├── vector.h
│   │   ├── vector.c
│   │   ├── matrix.h
│   │   └── matrix.c
│   ├── service/                  # Tier 2: Validation and wave simulation
│   │   ├── validator.h
│   │   ├── validator.c
│   │   ├── simulation.h
│   │   └── simulation.c
│   └── ui/                       # Tier 3: raylib window, drawing, input
│       ├── gui.h
│       ├── gui.c
│       └── main.c
└── tests/
    ├── unity/                    # Unity C test framework (3 source files)
    │   ├── unity.c
    │   ├── unity.h
    │   └── unity_internals.h
    ├── unit/                     # Unit tests for domain ADTs
    │   ├── test_main.c
    │   ├── test_vector.c
    │   └── test_matrix.c
    └── integration/              # Integration tests across service + domain
        └── test_integration.c
```

## Testing & Code Coverage

Unit tests (`test_vector.c`, `test_matrix.c`) and integration tests (`test_integration.c`) use **Unity** (9 tests total: 3 vector, 3 matrix, 3 integration). On GCC/MinGW, `run_tests` compiles with `--coverage` so line coverage can be measured with `gcov`.

Latest report saved in **[docs/coverage/coverage_report.txt](docs/coverage/coverage_report.txt)**:

| File | Lines Executed | Total Lines |
|------|----------------|-------------|
| `src/domain/vector.c` | 86.14% | 101 |
| `src/domain/matrix.c` | 92.39% | 92 |
| `src/service/validator.c` | 100.00% | 24 |
| `src/service/simulation.c` | 92.06% | 63 |
| **Total** | **90.71%** | **280** |

To regenerate the report on Windows PowerShell after running `run_tests` (using the same GCC/MinGW compiler that CLion used):
```powershell
$gcc = (Select-String "^CMAKE_C_COMPILER:" cmake-build-debug/CMakeCache.txt).Line.Split("=", 2)[1]
$gcov = Join-Path (Split-Path$gcc) "gcov.exe"
& $gcov -n `
  cmake-build-debug/CMakeFiles/run_tests.dir/src/domain/vector.c.gcda `
  cmake-build-debug/CMakeFiles/run_tests.dir/src/domain/matrix.c.gcda `
  cmake-build-debug/CMakeFiles/run_tests.dir/src/service/validator.c.gcda `
  cmake-build-debug/CMakeFiles/run_tests.dir/src/service/simulation.c.gcda `
  | Out-File -Encoding utf8 docs/coverage/coverage_report.txt
```

## Module & Function Documentation

### Domain Layer (`src/domain/`)
Contains pure data structures and math operations with no `<stdio.h>` or graphics dependencies. Invalid inputs return `NULL` (pointers), `NAN` (doubles), `-1` (sizes), or do nothing safely (`void` setters/destructors).

* **`vector.h` / `vector.c`** — Dynamically allocated 1D vector (`int size`, `double* data`).
  * `create_vector(size)`, `create_vector_from_array(size, values)`, `destroy_vector(v)` — allocate (zero-initialized or copied from an array) and safely free memory (`v->data` before `v`).
  * `get_vector_size(v)`, `get_vector_at(v, index)`, `set_vector_at(v, index, value)` — bounds- and `isfinite`-checked accessors.
  * `add_vectors(v1, v2)`, `scale_vector(v, scalar)`, `dot_product(v1, v2)`, `vector_norm(v)` — vector arithmetic operations.
* **`matrix.h` / `matrix.c`** — Dynamically allocated 2D matrix stored in flat row-major order (`int rows`, `int cols`, `double* data`).
  * `create_matrix(rows, cols)`, `destroy_matrix(m)` — allocate zero-initialized storage and safely free memory.
  * `get_matrix_rows(m)`, `get_matrix_cols(m)`, `get_matrix_at(m, row, col)`, `set_matrix_at(m, row, col, value)` — validated accessors.
  * `add_matrices(a, b)`, `scale_matrix(m, scalar)`, `multiply_matrix_vector(m, v)`, `multiply_matrices(a, b)` — matrix arithmetic operations.

### Service Layer (`src/service/`)
Handles parameter validation and the double-slit wave simulation using the domain ADTs.

* **`validator.h` / `validator.c`** — Defines `SimParams` (`rows`, `cols`, `wavelength`, `slit_distance`, `speed`, `dt`) and validation helpers:
  * `is_valid_grid_size(rows, cols)` — requires `10` to `500` for both dimensions.
  * `is_valid_wavelength(wavelength)` — requires finite value in `(0.0, 100.0]`.
  * `is_valid_slit_distance(slit_distance, rows)` — requires finite value in `(0.0, rows)`.
  * `is_valid_speed(speed)` — requires finite value in `(0.0, 100.0]`.
  * `is_valid_time_step(dt)` — requires finite value in `(0.0, 1.0]`.
  * `is_valid_params(const SimParams* p)` — checks `p != NULL` and all five rules above.
* **`simulation.h` / `simulation.c`** — Defines `Simulation` (`SimParams params`, `matrix* grid`, `double time`):
  * `create_simulation(params)` — validates `params`, allocates `Simulation` and `grid`, and computes the initial wave frame (`time = 0.0`).
  * `destroy_simulation(sim)` — frees `sim->grid` and then `sim` (safe with `NULL`).
  * `compute_wave_frame(sim)` — fills `sim->grid` with the superposition of the two slit waves at `sim->time`.
  * `step_simulation(sim)` — advances `sim->time` by `sim->params.dt` and calls `compute_wave_frame`.
  * `get_screen_intensity(sim)` — returns a newly allocated `vector*` containing `amplitude * amplitude` for the rightmost column of `sim->grid`.

### UI Layer (`src/ui/`)
Handles window creation, rendering, and keyboard input using `raylib`.

* **`gui.h` / `gui.c`** — `run_gui()` initializes the default simulation (`80 x 100`, wavelength `8.0`, slit distance `24.0`, speed `12.0`, `dt = 0.05`), maps wave values from `[-2, 2]` to a blue/cyan color gradient, draws the slit barrier, wave grid, and gold intensity bars, and updates parameters safely when keys are pressed.
* **`main.c`** — Entry point calling `run_gui()`.

## Troubleshooting
* **First CMake reload takes a minute or fails:** CMake downloads `raylib` 5.5 via `FetchContent` the first time. Check your internet connection and reload `CMakeLists.txt` again.
* **Windows blocks the `.exe`:** Windows Smart App Control or antivirus software sometimes blocks newly compiled unsigned MinGW executables. Add the project folder as an antivirus exclusion, or temporarily turn off Smart App Control in **Windows Security → App & browser control**.
* **Wrong `gcov` version error on Windows:** If running plain `gcov` prints a version mismatch error, another GCC version is earlier in your `PATH`. Use the PowerShell snippet above so `gcov.exe` matches CLion's bundled MinGW compiler.