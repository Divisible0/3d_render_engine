/* --- This was made by Claude --- */

#pragma once
#include <string>
#include <variant>
#include <vector>
#include <glm/glm.hpp>

// Reads the text of an .aero_sim file: blocks in curly brackets with settings inside.
// It only knows how the text is written, not which settings exist.

struct ConfigSetting {
    std::string name; // with the blocks around it, such as air.velocity
    std::variant<std::string, float, glm::vec3> value;
    std::string place; // file and line, for messages
};

// Throws std::runtime_error with the line if the text is wrong
std::vector<ConfigSetting> readConfig(const std::string& path);
