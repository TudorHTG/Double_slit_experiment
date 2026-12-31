# Double-Slit Experiment Simulation

A C99 simulation and real-time 2D visualization of the double-slit wave interference experiment, built with custom dynamic linear algebra structures (`vector` and `matrix`), strict input validation, automated Unity tests, and a `raylib` graphical interface.

## How It Works

The simulation models a 2D wave tank (`80 x 100` grid) where two slits along the left barrier act as circular wave sources. At every cell `(r, c)` and time `t`, the program calculates the distances `d1` and `d2` from both slits and adds their wave heights together:

```text
wave(r, c, t) = sin(k * d1 - omega * t) + sin(k * d2 - omega * t)
```

* Where two wave peaks meet, they reinforce each other (**constructive interference**, bright cyan).
* Where a peak meets a trough, they cancel out (**destructive interference**, dark bands).
* The right-side panel plots the resulting **screen intensity** (`amplitude * amplitude`, from `0` to `4`) along the far edge of the tank.

## Controls

| Key | Action | Range / Behavior |
| :--- | :--- | :--- |
| `UP` / `DOWN` | Increase / decrease wavelength | Step `0.5`, range `2.0` – `100.0` |
| `RIGHT` / `LEFT` | Increase / decrease slit distance | Step `2.0`, range `2.0` – `< 80.0` |
| `SPACE` | Pause / resume animation | Parameters can still be adjusted while paused |
| `R` | Reset simulation | Restores `wavelength = 8.0`, `slit_distance = 24.0`, `time = 0.0` |
| `ESC` or Close | Exit application | Closes the window and frees all allocated memory |

For screenshots and a walkthrough of every screen element, see the [User Manual](docs/USER_MANUAL.md).

---

## Project Architecture

The project follows a **3-tier architecture** with clear separation of responsibilities:

* **Domain Layer (`src/domain/`):** Dynamic `vector` and `matrix` ADTs with memory management and bounds/NaN validation. Contains no console or graphics I/O.
* **Service Layer (`src/service/`):** Simulation parameter validation (`validator`) and 2D double-slit wave physics (`simulation`).
* **Presentation / UI Layer (`src/ui/`):** Interactive `raylib` window rendering the 2D wave heatmap, slit markers, screen intensity bars, and keyboard controls.

```text
Double_slit_experiment/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── USER_MANUAL.md
│   ├── coverage/
│   │   └── coverage_report.txt
│   └── images/
├── src/
│   ├── domain/
│   │   ├── matrix.c
│   │   ├── matrix.h
│   │   ├── vector.c
│   │   └── vector.h
│   ├── service/
│   │   ├── simulation.c
│   │   ├── simulation.h
│   │   ├── validator.c
│   │   └── validator.h
│   └── ui/
│       ├── gui.c
│       ├── gui.h
│       └── main.c
└── tests/
    ├── unity/
    │   ├── unity.c
    │   ├── unity.h
    │   └── unity_internals.h
    ├── unit/
    │   ├── test_main.c
    │   ├── test_matrix.c
    │   └── test_vector.c
    └── integration/
        └── test_simulation.c
```

---

## Quick Start (Download & Run)

### Option 1: CLion (Easiest — No Extra Installs Needed)
1. Click the green **Code** button on GitHub and choose **Download ZIP** (or run `git clone https://github.com/TudorHTG/Double_slit_experiment.git`).
2. Unzip the folder and open it in **CLion** (**File → Open**, select the folder containing `CMakeLists.txt`).
3. If prompted for a toolchain, keep the default bundled **MinGW** / system compiler and click **OK**.
4. Wait ~1 minute on the first load for CMake to download `raylib` 5.5 automatically via `FetchContent` and print `[Finished]`.
5. Choose a target from the top-right dropdown and click **Run**:
   * **`double_slit_experiment`** — launches the graphical simulation.
   * **`run_tests`** — runs all 9 Unity unit and integration tests.

---

### Option 2: Command Line (Windows, Linux, macOS)

#### Step 1: Install Prerequisites (Skip if already installed)
You need **Git**, **CMake 3.20+**, a **C99 compiler**, and an **internet connection** on the first build (CMake downloads `raylib` 5.5 automatically).

* **Windows (PowerShell):**
  ```powershell
  winget install Git.Git
  winget install Kitware.CMake
  winget install BrechtSanders.WinLibs.POSIX.UCRT
  ```
  *Close and reopen PowerShell after installing so `cmake` and `gcc` are recognized.*

* **Ubuntu / Debian Linux:**
  ```bash
  sudo apt update
  sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
  ```

* **macOS:**
  ```bash
  xcode-select --install
  brew install cmake
  ```

#### Step 2: Clone, Build, and Run

* **Windows (PowerShell with MinGW/GCC):**
  ```powershell
  git clone https://github.com/TudorHTG/Double_slit_experiment.git
  cd Double_slit_experiment
  cmake -B build -G "MinGW Makefiles"
  cmake --build build
  .\build\double_slit_experiment.exe
  .\build\run_tests.exe
  ```
  *(If you use Visual Studio / MSVC instead of MinGW, run `cmake -B build` and `cmake --build build`, then run `.\build\Debug\double_slit_experiment.exe` and `.\build\Debug\run_tests.exe`.)*

* **Linux / macOS:**
  ```bash
  git clone https://github.com/TudorHTG/Double_slit_experiment.git
  cd Double_slit_experiment
  cmake -B build
  cmake --build build
  ./build/double_slit_experiment
  ./build/run_tests
  ```

---

## Testing & Code Coverage

The project uses the **Unity** C testing framework (included in `tests/unity/`, no external setup required) with two test suites compiled into the `run_tests` target:

* **Unit Tests (`tests/unit/`):** Verify creation, bounds/NULL/NaN validation, arithmetic operations, and memory cleanup for `vector` and `matrix`.
* **Integration Tests (`tests/integration/test_simulation.c`):** Verify `validator`, `vector`, `matrix`, and `simulation` working together — including invalid parameter rejection, wave amplitude bounds `[-2, 2]`, symmetry across the center axis, time stepping, and screen intensity calculation.

Running `run_tests` produces:

```text
9 Tests 0 Failures 0 Ignored
OK
```

The latest `gcov` line coverage report is saved in [`docs/coverage/coverage_report.txt`](docs/coverage/coverage_report.txt).

---

## Key Modules & Functions

* **`vector` (`src/domain/vector.h`):** `create_vector`, `create_vector_from_array`, `destroy_vector`, `get_vector_size`, `get_vector_at`, `set_vector_at`, `add_vectors`, `scale_vector`, `dot_product`, `vector_norm`.
* **`matrix` (`src/domain/matrix.h`):** `create_matrix`, `destroy_matrix`, `get_matrix_rows`, `get_matrix_cols`, `get_matrix_at`, `set_matrix_at`, `add_matrices`, `scale_matrix`, `multiply_matrix_vector`, `multiply_matrices`.
* **`validator` (`src/service/validator.h`):** `is_valid_grid_size`, `is_valid_wavelength`, `is_valid_slit_distance`, `is_valid_speed`, `is_valid_time_step`, `is_valid_params`.
* **`simulation` (`src/service/simulation.h`):** `create_simulation`, `destroy_simulation`, `compute_wave_frame`, `step_simulation`, `get_screen_intensity`.
* **`gui` (`src/ui/gui.h`):** `run_gui` (manages the `raylib` window, user input validation, and frame rendering).

---

## Troubleshooting

* **`cmake` is not recognized on Windows:** CLion keeps its own copy of CMake private instead of adding it to Windows `PATH`. Either open the project in CLion (**Option 1**) or install standalone CMake using the `winget` commands in **Option 2** and reopen your terminal.
* **First build takes ~1 minute:** On the first configure, CMake downloads and compiles `raylib` 5.5 via `FetchContent`. Ensure you have an active internet connection for the first build; subsequent builds are fast.
* **Windows antivirus or Smart App Control blocks `.exe`:** Newly compiled MinGW executables are occasionally flagged as unrecognized. Add the project folder to your antivirus exclusions or temporarily disable Smart App Control while building.
