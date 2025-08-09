#include <pybind11/include/pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <box2d/box2d.h>

#include "env/env.h"
#include "stateAndAction/stateAndAction.h"
// forward declaration of the high-level step function defined in step.cpp
StepResult step(State next_state, Action action, bool record = false);   

namespace py = pybind11;

// Helper: expose b2Vec2 as a lightweight Python class with x / y attributes.
static void bind_b2vec2(py::module_ &m)
{
    py::class_<b2Vec2>(m, "Vec2")
        .def(py::init<float, float>(),
            py::arg("x") = 0.f,
            py::arg("y") = 0.f)
        .def_readwrite("x", &b2Vec2::x)
        .def_readwrite("y", &b2Vec2::y)
        .def("__repr__", [](const b2Vec2 &v){
            return "Vec2(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ")";
        });
}

static void bind_states(py::module_ &m)
{
    py::class_<FreeBoxState>(m, "FreeBoxState")
        .def(py::init<>())
        .def_readwrite("centerPosition", &FreeBoxState::centerPosition)
        .def_readwrite("velocity",       &FreeBoxState::velocity)
        .def_readwrite("angularVelocity",&FreeBoxState::angularVelocity)
        .def_readwrite("angle",          &FreeBoxState::angle)
        .def_readwrite("edgeLength",     &FreeBoxState::edgeLength)
        .def_readwrite("density",        &FreeBoxState::density)
        .def_readwrite("friction",       &FreeBoxState::friction)
        .def_readwrite("restitution",    &FreeBoxState::restitution);

    py::class_<ControlledCircleState>(m, "ControlledCircleState")
        .def(py::init<>())
        .def_readwrite("centerPosition", &ControlledCircleState::centerPosition)
        .def_readwrite("radius",         &ControlledCircleState::radius);

    py::class_<State>(m, "State")
        .def(py::init<>())
        .def_readwrite("free_box_state",         &State::free_box_state)
        .def_readwrite("controlled_circle_state",&State::controlled_circle_state);

    py::class_<StepResult>(m, "StepResult")
        .def_readonly("next_state",  &StepResult::next_state)
        .def_readonly("reward", &StepResult::reward)
        .def_readonly("done",   &StepResult::done)
        .def_readonly("frames", &StepResult::frames);
}

static void bind_action(py::module_ &m)
{
    py::class_<Action>(m, "Action")
        .def(py::init<int, int>(), py::arg("horizontal_step") = 0, py::arg("vertical_step") = 0)
        .def_readwrite("horizontal_step", &Action::horizontal_step)
        .def_readwrite("vertical_step",   &Action::vertical_step);
}

static void bind_env(py::module_ &m)
{
    py::class_<Env>(m, "Env")
        .def(py::init<>());
}

PYBIND11_MODULE(step_cpp_bindings, m)
{
    m.doc() = "Python bindings for Box2D toy environment";

    bind_b2vec2(m);
    bind_states(m);
    bind_action(m);
    bind_env(m);

    // factory helper for Python to get default initial state
    m.def("initial_state", &makeInitialState, "Return default initial State");

    // Also expose free function directly
    m.def("step",
        &step,
        py::arg("state"),
        py::arg("action"),
        py::arg("record") = false,
        "Advance environment and return StepResult");
}
