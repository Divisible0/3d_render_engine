/* --- This was made by Claude --- */

#include "engine/objloader.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <glm/glm.hpp>

static std::unordered_map<std::string, glm::vec3> loadMaterials(const std::string& path) {
    std::ifstream file(ROOT_DIR + path);
    if (!file) {
        std::cout << "Could not open file: " << ROOT_DIR + path << std::endl;
        exit(EXIT_FAILURE);
    }

    std::unordered_map<std::string, glm::vec3> materials;
    std::string name;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string type;
        stream >> type;

        if (type == "newmtl") {
            stream >> name;
        }
        else if (type == "Kd") {
            glm::vec3 color;
            stream >> color.r >> color.g >> color.b;
            materials[name] = color;
        }
    }

    return materials;
}

std::vector<float> loadObject(const std::string& path) {
    std::ifstream file(ROOT_DIR + path);
    if (!file) {
        std::cout << "Could not open file: " << ROOT_DIR + path << std::endl;
        exit(EXIT_FAILURE);
    }
    std::string folder = path.substr(0, path.rfind('/') + 1);

    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<float> vertices;

    std::unordered_map<std::string, glm::vec3> materials;
    glm::vec3 color = glm::vec3(1.0f);

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string type;
        stream >> type;

        if (type == "v") {
            glm::vec3 p;
            stream >> p.x >> p.y >> p.z;
            positions.push_back(p);
        }
        else if (type == "vn") {
            glm::vec3 n;
            stream >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (type == "mtllib") {
            std::string name;
            stream >> name;
            materials = loadMaterials(folder + name);
        }
        else if (type == "usemtl") {
            std::string name;
            stream >> name;
            color = materials[name];
        }
        else if (type == "f") {
            for (int i = 0; i < 3; i++) {
                std::string corner;
                stream >> corner;

                int positionIndex = std::stoi(corner) - 1;
                int normalIndex = std::stoi(corner.substr(corner.rfind('/') + 1)) - 1;

                glm::vec3 p = positions[positionIndex];
                glm::vec3 n = normals[normalIndex];

                vertices.insert(vertices.end(), {p.x, p.y, p.z, color.r, color.g, color.b, 1.0f, n.x, n.y, n.z});
            }
        }
    }

    if (vertices.empty()) {
        std::cout << "No triangles in file: " << ROOT_DIR + path << std::endl;
        exit(EXIT_FAILURE);
    }
    return vertices;
}
