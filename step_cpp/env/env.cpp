#include "env.h"
#include <box2d/box2d.h>

Env::Env() : world(b2Vec2(0.0f, -10.0f)) {
    // Create walls
    const float height = 4.0f, width = 4.0f, thickness = 0.1f;
    
    b2PolygonShape vWallShape, hWallShape;
    vWallShape.SetAsBox(thickness / 2.0f, height / 2.0f);
    hWallShape.SetAsBox(width / 2.0f + thickness / 2.0f, thickness / 2.0f);

    b2BodyDef topDef, bottomDef, leftDef, rightDef;
    topDef.position.Set(0.0f, height / 2.0f + thickness / 2.0f);
    bottomDef.position.Set(0.0f, -height / 2.0f - thickness / 2.0f);
    leftDef.position.Set(-width / 2.0f - thickness / 2.0f, 0.0f);
    rightDef.position.Set(width / 2.0f + thickness / 2.0f, 0.0f);

    b2Body* topBody = world.CreateBody(&topDef);
    b2Body* bottomBody = world.CreateBody(&bottomDef);
    b2Body* leftBody = world.CreateBody(&leftDef);
    b2Body* rightBody = world.CreateBody(&rightDef);

    topBody->CreateFixture(&hWallShape, 0.0f);
    bottomBody->CreateFixture(&hWallShape, 0.0f);
    leftBody->CreateFixture(&vWallShape, 0.0f);
    rightBody->CreateFixture(&vWallShape, 0.0f);
}

Env::~Env() {}
