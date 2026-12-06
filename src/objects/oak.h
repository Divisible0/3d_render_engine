#pragma once
#include "engine/object.h"

struct Oak : Object {
    float rotationSpeed = 25.0f;
    Oak();
    void update(float dt) override;
};