#ifndef CONTROLLED_CIRCLE_H
#define CONTROLLED_CIRCLE_H

#include <box2d/box2d.h>
#include "../stateAndAction/stateAndAction.h"

class ControlledCircle {
    public:
        ControlledCircle(b2World* world, const b2Vec2& centerPosition, double radius);
        ControlledCircle(b2World* world, const ControlledCircleState& state);
        ~ControlledCircle();

        // Access the underlying body for applying forces or getting state
        b2Body* getBody() { return body; }
        double  getRadius() const { return radius; }

    private:
        b2Body* body;
        double radius;
};

#endif