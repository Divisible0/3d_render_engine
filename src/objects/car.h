#pragma once
#include "config.h"
#include "objects/object.h"

struct Car : Object {
    float rotationSpeed = 30.0f;
    Car();
    void update(float dt) override;
};
