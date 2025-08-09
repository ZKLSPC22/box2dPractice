## Box2D Practice – Python + C++ (pybind11)

### Overview
Small Box2D toy environment where a controlled circle moves inside a square box. The physics and data structures are in C++ and exposed to Python via pybind11; Python runs a simple demo and visualization.

### Repository layout
- `python/`: demo and helper code
  - `main.py`: runs a step, records frames, and plots the trajectory
  - `env.py`: minimal Python wrapper example
- `step_cpp/`: C++ sources and build files
  - `CMakeLists.txt`: builds the `step_cpp_bindings` Python extension
  - `bindings.cpp`: pybind11 bindings
  - `step.cpp`: simulation step, PD controller, frame recording
  - `env/`, `freeBox/`, `controlledCircle/`, `stateAndAction/`: core C++ types and helpers
  - `pybind11/`: vendored pybind11
- `run.sh`: configure, build, and run the Python demo
- `pyrightconfig.json`: adds the compiled extension path for editor type checking

### Requirements
- CMake ≥ 3.14, C++17 compiler
- Box2D CMake package available to CMake (e.g., via system packages or vcpkg)
- Python 3 with `numpy` and `matplotlib`

Install Python deps (example):
```bash
python3 -m pip install -U numpy matplotlib
```

### Quickstart
```bash
chmod +x ./run.sh
./run.sh
```
This will:
1) configure and build the C++ extension in `step_cpp/build/`, then 2) run `python/main.py` to plot the circle and box trajectory.

### Manual build and run
```bash
cmake -S step_cpp -B step_cpp/build -DCMAKE_BUILD_TYPE=Release
cmake --build step_cpp/build -j"$(nproc)"
python3 python/main.py
```

If CMake cannot find Box2D, make sure a Box2D CMake package is visible (e.g., install via your package manager, or integrate vcpkg and pass `-DCMAKE_TOOLCHAIN_FILE=...`).

### Python API at a glance
Module: `step_cpp_bindings`
- `initial_state() -> State`
- `step(state: State, action: Action, record: bool = False) -> StepResult`
- Classes: `Env`, `State`, `FreeBoxState`, `ControlledCircleState`, `Action`

The demo constructs `Action(horizontal_step, vertical_step)`, advances the simulation, and optionally records intermediate frames for plotting.

### Notes
- The compiled module lives in `step_cpp/build/`; `pyrightconfig.json` points the editor there.
- `run.sh` sets up and builds from the repo root; re-run it after C++ changes.


