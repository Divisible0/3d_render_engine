#include "cli/cli.h"
#include <iostream>
#include <cstdio>
#include <string>

void Cli::run() {

    std::string line;
    while (std::getline(std::cin, line)) {
        float x;
        float y;
        float z;

        float r;
        float g;
        float b;

        if (std::sscanf(line.c_str(), "camPos(%f, %f, %f)", &x, &y, &z) == 3) {
            *cameraPos = glm::vec3(x, y, z);
        }

        if (std::sscanf(line.c_str(), "camFront(%f, %f, %f)", &x, &y, &z) == 3) {
            *cameraFront = glm::vec3(x, y, z);
        }

        if (std::sscanf(line.c_str(), "lightPos(%f, %f, %f)", &x, &y, &z) == 3) {
            *lightPos = glm::vec3(x, y, z);
        } 

        if (std::sscanf(line.c_str(), "lightColor(%f, %f, %f)", &r, &g, &b) == 3) {
            *lightColor = glm::vec3(r, g, b);
        }
    }
}