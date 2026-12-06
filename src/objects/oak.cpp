#include "objects/oak.h"
#include "engine/objloader.h"

Oak::Oak() : Object(loadObject("assets/obj/oak/oak.obj")) {
    setPosition(0.0f, 0.0f, 0.0f);
    setScale(0.5f, 0.5f, 0.5f);
}

void Oak::update(float dt) {
    rotate(0.0f, rotationSpeed * dt, 0.0f);
}