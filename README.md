# Double-Slit Experiment

A desktop simulation of the double-slit experiment, written in C. It shows that light and
electrons behave both as waves and as particles. The full assignment is in
[ProblemStatement.md](ProblemStatement.md).

![The app](docs/images/many-particles.png)

## Features

- **Particles that build up a pattern:** single dots land on the screen one by one, and slowly
  draw the stripes of the wave. The yellow wave curve is drawn above them to compare.
- **Light or electrons:** choose the wavelength of light, or the voltage that speeds up the
  electrons. The app works out the wavelength of the electrons from the voltage.
- **Every setting has a control:** slit width, distance between the slits, distance to the
  screen, 1 to 5 slits, speed, pause and restart.
- **Detector at the slits:** finds out which slit each particle went through, and the fine
  stripes disappear.
- **3D ripple tank:** water waves go through the slits and cross behind the wall. It is
  computed by our own wave equation solver. Turn it with the mouse and zoom with the wheel.
- **Every setting is checked:** a setting that makes no sense gets a red message, and the
  picture keeps the last good settings. The app never crashes because of a setting.
- **Help inside the app:** the Help button explains every control.

The step-by-step [user manual](docs/USER_MANUAL.md) shows how to use all of it, with pictures.

## What you need

- a C compiler
- CMake 3.25 or newer
- git
- gcovr, only if you want to create the coverage report again

The test framework (Unity) and the graphics library (raylib, with raygui) are downloaded
automatically during the build, so you do not install them yourself.

**macOS** (with [Homebrew](https://brew.sh))

```bash
xcode-select --install
brew install cmake gcovr
```

If the first command says the tools are already installed, that is fine.

**Linux** (Ubuntu or Debian)

```bash
sudo apt install build-essential cmake git gcovr
sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
```

The second line installs what raylib needs to open a window on Linux.

The app was written and tested on macOS. The code only uses standard C and raylib, so it
should also build on Linux, but this was not tested. Windows was not tested either.

## Build and run

```bash
git clone https://github.com/tea-timbus/DoubleSlit_Experiment.git
cd DoubleSlit_Experiment
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/gui/double_slit
```

The first build takes a few minutes, because CMake downloads and builds raylib. Then a window
opens, and particles start to land on the screen. See the [user manual](docs/USER_MANUAL.md)
for what to do next.

## Run the tests

```bash
ctest --test-dir build --output-on-failure
```

There are 15 test programs. To run only one group, add `-L maths`, `-L services` or
`-L integration`.

## Coverage report

The latest report is in [reports/coverage](reports/coverage). Open `index.html` in a browser
to see which lines were tested. To create it again:

```bash
bash scripts/coverage.sh
```

The report covers `maths/` and `services/`. The `gui/` folder is left out on purpose: it only
draws and reads the controls, and tests cannot click buttons. All the physics and all the
checks of the user's input are in `services/`, so they are tested.

## How the code is organised

| Folder | What it contains |
|---|---|
| `maths/` | our own maths library: complex numbers, vectors, matrices, the wave equation solver, random numbers |
| `services/` | the physics: settings and their checks, the pattern on the screen, the particle hits, the ripple tank |
| `gui/` | the window the user sees: the control panel, the 3D view and the help panel |
| `tests/` | the tests: `maths/`, `services/` and `integration/` (several layers together) |
| `docs/` | the user manual and its screenshots |
| `reports/` | the coverage report |
| `cmake/` | build settings: compiler warnings and memory checks |
| `scripts/` | the coverage script |

The layers only depend on each other in one direction: gui → services → maths. The maths
library knows nothing about physics, and the physics knows nothing about the window.
