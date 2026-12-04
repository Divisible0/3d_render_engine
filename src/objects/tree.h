#pragma once
#include "config.h"
#include "objects/object.h"

struct Tree : Object {
    float rotationSpeed = 50.0f;
    Tree();
    void update (float dt) override;
};