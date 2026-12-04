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

        if (std::sscanf(line.c_str(), "camPos(%f, %f, %f)", &x, &y, &z) == 3) {
            *cameraPos = glm::vec3(x, y, z);
        } else {
            std::cout << "Invalid Arguments" << std::endl;
        }

        
    }

}