#include "controlledCircle.h"
#include <box2d/box2d.h>

ControlledCircle::ControlledCircle(b2World* world, const b2Vec2& centerPosition, double radius) :
    body(nullptr),
    radius(radius)
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(centerPosition.x, centerPosition.y);
    bodyDef.gravityScale = 0.0f; // Controlled circle should not be affected by gravity
    bodyDef.bullet = true;       // Enable CCD to avoid tunneling through small/fast contacts
    body = world->CreateBody(&bodyDef);

    b2CircleShape circleShape;
    circleShape.m_radius = static_cast<float>(radius);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &circleShape;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.3f;
    fixtureDef.restitution = 0.5f;
    fixtureDef.isSensor = false; // Ensure it participates in collisions
    body->CreateFixture(&fixtureDef);
}

ControlledCircle::ControlledCircle(b2World* world, const ControlledCircleState& s) : ControlledCircle(world, s.centerPosition, s.radius) {}

ControlledCircle::~ControlledCircle()
{
    body = nullptr;
}
