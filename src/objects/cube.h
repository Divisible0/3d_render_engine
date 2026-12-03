#pragma once
#include "config.h"
#include "objects/object.h"

struct Cube : Object {
    float rotationSpeed = 50.0f;
    Cube();
    void update (float dt) override;
};