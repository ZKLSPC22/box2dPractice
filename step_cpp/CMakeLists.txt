cmake_minimum_required(VERSION 3.14)
project(step_cpp_bindings LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Compiler settings
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Dependencies
find_package(box2d CONFIG REQUIRED)           # provides box2d::box2d

# Vendored pybind11 (built as sub-directory)
add_subdirectory(pybind11)                    # provides pybind11_add_module

# ---------------------------------------------------------------------------
# Sources that make up the Python extension
set(STEP_CPP_SOURCES
    bindings.cpp          # pybind11 bindings
    step.cpp
    env/env.cpp
    controlledCircle/controlledCircle.cpp
    freeBox/freeBox.cpp
    stateAndAction/stateAndAction.cpp
)

# ---------------------------------------------------------------------------
# Build Python extension module
pybind11_add_module(step_cpp_bindings ${STEP_CPP_SOURCES})

# Include paths visible to consumers/install tree
#   BUILD_INTERFACE : during normal build
#   INSTALL_INTERFACE: when this project is installed
# Note: we expose only the current source dir because headers live here.
target_include_directories(step_cpp_bindings
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)

# Link against Box2D.  pybind11 linkage is handled automatically
# by pybind11_add_module.
target_link_libraries(step_cpp_bindings
    PRIVATE box2d::box2d
    PRIVATE pybind11::headers
)

# ---------------------------------------------------------------------------
# Optional: install step_cpp_bindings so that `pip install .` style
# packaging can pick it up from the build tree
install(TARGETS step_cpp_bindings DESTINATION .)


