#pragma once
#include "engine/object.h"

struct SLS : Object {
    float rotationSpeed = 10.0f;
    SLS();
    void update(float dt) override;
};