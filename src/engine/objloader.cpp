#include "engine/objloader.h"

std::vector<float> loadObject(const std::string& path) {
    std::ifstream file(ROOT_DIR + path);

    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<float> vertices;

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
        else if (type == "f") {
            for (int i = 0; i < 3; i++) {
                std::string corner;
                stream >> corner;

                int positionIndex = std::stoi(corner) - 1;
                int normalIndex = std::stoi(corner.substr(corner.rfind('/') + 1)) - 1;

                glm::vec3 p = positions[positionIndex];
                glm::vec3 n = normals[normalIndex];

                vertices.insert(vertices.end(), {p.x, p.y, p.z, 1.0f, 1.0f, 1.0f, 1.0f, n.x, n.y, n.z});
            }
        }
    }

    return vertices;
}
