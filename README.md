# Double-Slit Experiment

A desktop simulation of the double-slit experiment, written in C. It will show that light
behaves both as a wave and as a stream of particles. The full assignment is in
[ProblemStatement.md](ProblemStatement.md).

**Status:** in progress. The project builds, runs and is tested, but the simulation and
the window are not there yet.

## What you need

- a C compiler
- CMake 3.25 or newer
- git
- gcovr, only if you want to create the coverage report again

The test framework (Unity) is downloaded automatically during the build.

**macOS** (with [Homebrew](https://brew.sh))

```bash
xcode-select --install
brew install cmake gcovr
```

If the first command says the tools are already installed, that is fine.

**Linux** (Ubuntu or Debian)

```bash
sudo apt install build-essential cmake git gcovr
```

## Build and run

```bash
git clone https://github.com/tea-timbus/DoubleSlit_Experiment.git
cd DoubleSlit_Experiment
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/gui/double_slit
```

For now, the program prints its name and stops.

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

## How the code is organised

| Folder | What it contains |
|---|---|
| `maths/` | our own maths library, which uses nothing else in the project |
| `gui/` | the program the user sees |
| `tests/` | the tests |
| `cmake/` | build settings: compiler warnings and memory checks |
| `scripts/` | the coverage script |

A third layer, `services/`, will hold the physics. The layers only depend on each other in
one direction: gui → services → maths.
