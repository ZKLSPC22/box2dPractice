#ifndef ENV_H
#define ENV_H

#include <box2d/box2d.h>


class Env {
    public:
        Env();
        ~Env();
        b2World* getWorld() { return &world; }

    private:
        b2World world;
};


#endif