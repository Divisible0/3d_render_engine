#include "objects/oak_tree.h"
#include "engine/objloader.h"

OakTree::OakTree() : Object(loadObject("assets/obj/oak/oak.obj")) {
    setPosition(0.0f, -1.0f, 0.0f);
    setScale(0.5f, 0.5f, 0.5f);
}

void OakTree::update(float dt) {
    rotate(0.0f, rotationSpeed * dt, 0.0f);
}