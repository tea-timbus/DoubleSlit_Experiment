# Double-Slit Experiment

A desktop simulation of the double-slit experiment, written in C. It will show that light
behaves both as a wave and as a stream of particles. The full assignment is in
[ProblemStatement.md](ProblemStatement.md).

**Status:** in progress. The physics is finished and tested. The window shows the pattern for
the default settings; the controls come next.

## What you need

- a C compiler
- CMake 3.25 or newer
- git
- gcovr, only if you want to create the coverage report again

The test framework (Unity) and the graphics library (raylib) are downloaded automatically
during the build.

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

## Build and run

```bash
git clone https://github.com/tea-timbus/DoubleSlit_Experiment.git
cd DoubleSlit_Experiment
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/gui/double_slit
```

A window opens with the pattern of green light through two slits. The first build takes a
little longer, because CMake downloads and builds raylib.

## Run the tests

```bash
ctest --test-dir build --output-on-failure
```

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
| `maths/` | our own maths library: complex numbers, vectors, matrices, the wave solver, random numbers |
| `services/` | the physics: settings and their checks, the pattern on the screen, the particle hits |
| `gui/` | the window the user sees |
| `tests/` | the tests: `maths/`, `services/` and `integration/` (several layers together) |
| `cmake/` | build settings: compiler warnings and memory checks |
| `scripts/` | the coverage script |

The layers only depend on each other in one direction: gui → services → maths.
