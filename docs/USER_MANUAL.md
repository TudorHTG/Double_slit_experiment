# User Manual — Double-Slit Experiment Simulation

This guide walks through how to launch and use the simulation window, what each part of the screen shows, and what each keyboard control does.

## 1. Starting the Application

1. Open the project in **CLion** (or build it from the terminal using the instructions in `README.md`).
2. Wait for CMake to finish loading.
3. In the top toolbar, select the **`double_slit_experiment`** run configuration and click **Run**.

A window titled **Double-Slit Experiment Simulation** will open.

## 2. Understanding the Window

![Default simulation screen](images/default.png)

* **Top bar:** Shows the current **Wavelength**, **Slit Distance**, **Time**, and `[PAUSED]` when paused.
* **Left edge (yellow markers):** The barrier wall with the two open slits sending out circular waves.
* **Center grid (2D wave tank):** Shows the combined height of the two waves across an 80 x 100 matrix. Values range from `-2` (dark blue) to `+2` (bright cyan).
* **Right panel (Screen Intensity):** Shows gold horizontal bars for the intensity hitting the right edge of the tank (`amplitude * amplitude`, from `0` to `4`). Bright bars line up with where the two waves reinforce each other; dark gaps show where they cancel out.
* **Bottom bar:** Lists all available keyboard controls.

### How the Physics Works (Short Version)
Think of the tank as water seen from above and the two yellow slits as two spots where pebbles keep dropping in. Each slit sends out circular ripples. At every cell, the program adds both wave heights together:
* When two peaks meet, they add up (constructive interference, bright area).
* When a peak meets a trough, they cancel out (destructive interference, dark band).

## 3. Controls

### Change Wavelength (`UP` / `DOWN`)
* Press **`UP`** (or hold it) to increase the wavelength by `0.5` (ripples spread further apart).
* Press **`DOWN`** (or hold it) to decrease the wavelength by `0.5` (ripples pack closer together).
* Allowed range in the app UI: `2.0` to `100.0` (validated by `is_valid_wavelength`).

![Adjusted wavelength](images/distance_wavelenght.png)

### Change Slit Distance (`RIGHT` / `LEFT`)
* Press **`RIGHT`** (or hold it) to move the two slits further apart by `2.0`.
* Press **`LEFT`** (or hold it) to move the two slits closer together by `2.0`.
* Allowed range in the app UI: `2.0` up to just under the grid height (`80`), validated by `is_valid_slit_distance`.

![Adjusted slit distance](images/slit_distance.png)

### Pause / Resume (`SPACE`)
* Press **`SPACE`** to freeze the waves at the current time step so you can inspect the ripples and screen intensity bars. `[PAUSED]` appears in the top bar.
* Press **`SPACE`** again to continue the animation. You can still change wavelength and slit distance while paused.



### Reset (`R`)
* Press **`R`** at any time to restore the default settings (`wavelength = 8.0`, `slit_distance = 24.0`, `time = 0.0`).

### Exit (`ESC` or Close Button)
* Press **`ESC`** or click the window's `X` button to close the program and free all allocated memory.

## 4. Troubleshooting

* **First CMake reload is slow:** The first build downloads `raylib` 5.5 automatically via CMake `FetchContent`. Make sure you have an internet connection the first time.
* **Windows blocks the `.exe`:** Antivirus software or Windows Smart App Control sometimes flags newly compiled MinGW executables. Add your project folder as an antivirus exclusion, or temporarily turn off Smart App Control while building.
* **Controls stop changing past a limit:** This is expected—the validator rejects values outside the safe range so the simulation cannot break or crash.