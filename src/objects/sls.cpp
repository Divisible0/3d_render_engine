#include "objects/sls.h"
#include "engine/objloader.h"

SLS::SLS() : Object(loadObject("assets/obj/sls/sls.obj")) {
    setPosition(0.0f, 0.0f, 0.0f);
    setScale(0.5f, 0.5f, 0.5f);
}

void SLS::update(float dt) {
    // rotate(0.0f, rotationSpeed * dt, 0.0f);
}