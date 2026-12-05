#include "objects/car.h"
#include "engine/objloader.h"

Car::Car() : Object(loadObject("assets/obj/car/car.obj")) {
    setPosition(1.0f, 0.0f, 0.0f);
}

void Car::update(float dt) {
    rotate(0.0f, rotationSpeed * dt, 0.0f);
}