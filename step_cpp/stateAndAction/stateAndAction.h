#ifndef STATE_H
#define STATE_H

#include <box2d/box2d.h>
#include <vector>

struct FreeBoxState {
    b2Vec2 centerPosition;
    b2Vec2 velocity;
    double angularVelocity;
    double angle;
    double edgeLength;
    double density;
    double friction;
    double restitution;
};

struct ControlledCircleState {
    b2Vec2 centerPosition;
    double radius;
};

struct State {
    FreeBoxState free_box_state;
    ControlledCircleState controlled_circle_state;
};

using Trajectory = std::vector<State>;

struct StepResult {
    State next_state;
    double reward;
    bool done;
    Trajectory frames;
};

struct Action {
    int horizontal_step; // -2, -1, 0, 1, 2
    int vertical_step;   // -2, -1, 0, 1, 2
};

// ---------------------------------------------------------------------------
// Factory helpers for a canonical initial state
FreeBoxState makeInitialFreeBoxState();
ControlledCircleState makeInitialControlledCircleState();
State makeInitialState();

#endif