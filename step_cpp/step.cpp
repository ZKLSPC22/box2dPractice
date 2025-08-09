#include <box2d/box2d.h>
#include "env/env.h"
#include "controlledCircle/controlledCircle.h"
#include "freeBox/freeBox.h"
#include "stateAndAction/stateAndAction.h"
#include <memory>
#include <cmath>


static std::unique_ptr<FreeBox> free_box;
static std::unique_ptr<ControlledCircle> controlled_circle;
// No global default states needed; factories live in stateAndAction.cpp

State extractStateFromWorld(b2World* /*world*/) {
    State s{};

    // FreeBox
    if (free_box) {
        b2Body* b = free_box->getBody();
        s.free_box_state.centerPosition = b->GetPosition();
        s.free_box_state.velocity       = b->GetLinearVelocity();
        s.free_box_state.angularVelocity = b->GetAngularVelocity();
        s.free_box_state.angle          = b->GetAngle();
        s.free_box_state.edgeLength     = free_box->getEdgeLength();
    }

    // Controlled Circle
    if (controlled_circle) {
        b2Body* c = controlled_circle->getBody();
        s.controlled_circle_state.centerPosition = c->GetPosition();
        s.controlled_circle_state.radius = controlled_circle->getRadius();
    }
    return s;
};

Env createEnvFromState(const State& state) {
    // Build a fresh Box2D world pre-loaded with the objects described in `state`.
    Env env;

    // Create the physics objects inside that world and update the global handles
    free_box = std::make_unique<FreeBox>(env.getWorld(), state.free_box_state);
    controlled_circle = std::make_unique<ControlledCircle>(env.getWorld(), state.controlled_circle_state);


    return env; // caller receives an Env ready for simulation
}

// This method is working fine
b2Vec2 computeDestination(Action action, b2Vec2 current_position) {
    float x_current = current_position.x;
    float y_current = current_position.y;

    float x_corrected = std::round(2 * x_current) / 2;
    float y_corrected = std::round(2 * y_current) / 2;

    float x_new = x_corrected + action.horizontal_step;
    float y_new = y_corrected + action.vertical_step;

    if (x_new < -1.5f) {
        x_new = -1.5f;
    }
    if (x_new > 1.5f) {
        x_new = 1.5f;
    }
    if (y_new < -1.5f) {
        y_new = -1.5f;
    }
    if (y_new > 1.5f) {
        y_new = 1.5f;
    }
    return b2Vec2(x_new, y_new);
}

// TODO: Review AI generated code
StepResult step(State next_state, Action action, bool record = false) {


    // --- smooth accelerate-then-decelerate control --------------------------
    constexpr int    kSubSteps = 60;             // physics steps per env step (1 second)
    constexpr float  dt        = 1.0f / kSubSteps; // sub-time step size
    constexpr float  kp        = 15.0f;           // position gain
    constexpr float  kd        = 5.0f;            // velocity damping gain
    
    Env env = createEnvFromState(next_state);
    
    Trajectory frames;
    frames.reserve(kSubSteps);
    b2Body* body = controlled_circle->getBody();
    b2Vec2 dest  = computeDestination(action, body->GetPosition());

    // run internal simulation
    for (int i = 0; i < kSubSteps; ++i) {
        b2Vec2 posErr  = dest - body->GetPosition();
        b2Vec2 velErr  = -body->GetLinearVelocity();

        // PD force:  F = m (kp*pos + kd*vel)
        b2Vec2 force = body->GetMass() * (kp * posErr + kd * velErr);
        body->ApplyForceToCenter(force, true);

        env.getWorld()->Step(dt, 8, 3);

        if (record) {
            frames.push_back(extractStateFromWorld(env.getWorld()));
        }
    }

    // snap to rest to avoid residual jitter
    body->SetLinearVelocity(b2Vec2(0.0f, 0.0f));

    double reward = 0.0;
    bool done = false;

    State current = extractStateFromWorld(env.getWorld());

    return StepResult{ .next_state = current, .reward = reward, .done = done, .frames = std::move(frames) };
}
