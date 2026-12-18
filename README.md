# Double Slit Experiment

A C99 project for exploring the double-slit experiment. Source code is split
into domain, service, and UI layers. Unit and integration test directories are
available under `tests/`.

## Prerequisites

- CMake 3.20 or newer
- A C99-compatible C compiler (for example, MSVC Build Tools, MinGW-w64, or GCC/Clang)

## Build

Configure and build with CMake:

```sh
cmake -S . -B build
cmake --build build --config Release
```

Run the executable:

```powershell
.\build\double_slit_experiment.exe
```

For multi-configuration generators on Windows, run
`.\build\Release\double_slit_experiment.exe`. On Linux or macOS, run
`./build/double_slit_experiment`.
