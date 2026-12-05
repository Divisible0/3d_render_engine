#pragma once
#include "config.h"
#include "objects/object.h"

struct OakTree : Object {
    float rotationSpeed = 25.0f;
    OakTree();
    void update(float dt) override;
};