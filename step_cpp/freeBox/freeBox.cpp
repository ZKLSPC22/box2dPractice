#include "freeBox.h"
#include <box2d/box2d.h>

FreeBox::FreeBox(b2World* world, const b2Vec2& centerPosition, const b2Vec2& velocity, double angula_velocity, double angle, double edge_length, double density, double friction, double restitution) :
    body(nullptr),
    edgeLength(edge_length),
    density(density),
    friction(friction),
    restitution(restitution)
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(centerPosition.x, centerPosition.y);
    bodyDef.linearVelocity.Set(velocity.x, velocity.y);
    bodyDef.angularVelocity = angula_velocity;
    bodyDef.angle = angle;
    bodyDef.bullet = true; // Enable CCD for robust collisions with small/fast shapes

    body = world->CreateBody(&bodyDef);

    b2PolygonShape boxShape;
    boxShape.SetAsBox(edgeLength / 2.0f, edgeLength / 2.0f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &boxShape;
    fixtureDef.density = density;
    fixtureDef.friction = friction;
    fixtureDef.restitution = restitution;
    fixtureDef.isSensor = false; // Ensure it collides

    body->CreateFixture(&fixtureDef);
}

FreeBox::FreeBox(b2World* world, const FreeBoxState& state) :
    FreeBox(world, state.centerPosition, state.velocity, state.angularVelocity, state.angle, state.edgeLength, state.density, state.friction, state.restitution) {}

FreeBox::~FreeBox() {}
