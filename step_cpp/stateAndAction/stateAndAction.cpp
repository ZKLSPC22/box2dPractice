#include "stateAndAction.h"

FreeBoxState makeInitialFreeBoxState() {
    return FreeBoxState{
        .centerPosition = b2Vec2(0.0f, 0.0f),
        .velocity       = b2Vec2(0.0f, 0.0f),
        .angularVelocity = 0.0,
        .angle           = 0.0,
        .edgeLength      = 1.0,
        .density         = 0.5,
        .friction        = 0.5,
        .restitution     = 0.8,
    };
}

ControlledCircleState makeInitialControlledCircleState() {
    return ControlledCircleState{
        .centerPosition = b2Vec2(-1.5f, 1.5f),
        .radius = 0.4,
    };
}

State makeInitialState() {
    State s{};
    s.free_box_state          = makeInitialFreeBoxState();
    s.controlled_circle_state = makeInitialControlledCircleState();
    return s;
}
