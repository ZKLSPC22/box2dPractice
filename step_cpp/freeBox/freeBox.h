#ifndef FREE_BOX_H
#define FREE_BOX_H

#include <box2d/box2d.h>
#include "../stateAndAction/stateAndAction.h"

class FreeBox {
    public:
        FreeBox(b2World* world, const b2Vec2& centerPosition, const b2Vec2& velority, double angula_velocity, double angle, double edge_length, double density, double friction, double restitution);

        FreeBox(b2World* world, const FreeBoxState& state);
        ~FreeBox();

        b2Body* getBody() { return body; }
        double  getEdgeLength() const { return edgeLength; }

    private:
        b2Body* body;
        double edgeLength;
        double density;
        double friction;
        double restitution;
};

#endif