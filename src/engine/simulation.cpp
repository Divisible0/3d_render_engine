/* --- This was made by Claude --- */

#include "engine/simulation.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <variant>

struct Setting {
    std::variant<std::string*, float*, glm::vec3*> value;
    bool required = false;
    bool found = false;
};

static void fail(const std::string& message) {
    std::cout << message << std::endl;
    exit(EXIT_FAILURE);
}

static std::string trim(const std::string& text) {
    size_t first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

// Fills the variable of a setting, false if the text doesn't fit
static bool read(const std::string& text, Setting& setting) {
    if (auto file = std::get_if<std::string*>(&setting.value)) {
        **file = text;
        return !text.empty();
    }

    std::istringstream stream(text);
    if (auto number = std::get_if<float*>(&setting.value)) stream >> **number;
    if (auto vector = std::get_if<glm::vec3*>(&setting.value)) stream >> (*vector)->x >> (*vector)->y >> (*vector)->z;
    return stream && (stream >> std::ws).eof();
}

Simulation loadSimulation(const std::string& path) {
    Simulation simulation;
    auto& [model, air, particles] = simulation;

    // Every value a simulation file can contain, true if it has to be there
    std::map<std::string, Setting> settings = {
        {"model.file", {&model.file, true}},
        {"model.position", {&model.position}},
        {"model.rotation", {&model.rotation}},
        {"model.turning", {&model.turning}},
        {"model.scale", {&model.scale}},

        {"air.velocity", {&air.velocity, true}},
        {"air.acceleration", {&air.acceleration}},
        {"air.pull", {&air.pull}},

        {"particles.startHeight", {&particles.startHeight, true}},
        {"particles.halfWidth", {&particles.halfWidth, true}},
        {"particles.halfDepth", {&particles.halfDepth, true}},
        {"particles.spacing", {&particles.spacing, true}},
        {"particles.layerSpacing", {&particles.layerSpacing, true}},
    };

    std::ifstream file(path);
    if (!file) fail("Could not open file: " + path);

    std::string section;
    std::string line;
    for (int number = 1; std::getline(file, line); number++) {
        std::string place = path + ", line " + std::to_string(number) + ": ";
        line = trim(line.substr(0, line.find('#')));
        if (line.empty()) continue;

        if (line.front() == '[' && line.back() == ']') {
            section = trim(line.substr(1, line.size() - 2));
            continue;
        }

        size_t equals = line.find('=');
        if (equals == std::string::npos) fail(place + "expected \"name = value\"");

        std::string name = section + "." + trim(line.substr(0, equals));
        auto setting = settings.find(name);
        if (setting == settings.end()) fail(place + "unknown setting " + name);
        if (setting->second.found) fail(place + name + " is set twice");
        if (!read(trim(line.substr(equals + 1)), setting->second)) fail(place + "wrong value for " + name);
        setting->second.found = true;
    }

    for (const auto& [name, setting] : settings) {
        if (setting.required && !setting.found) fail(path + ": " + name + " is missing");
    }

    // Values the simulation can't work with
    if (model.scale <= 0.0f) fail(path + ": model.scale has to be above 0");
    if (air.pull < 0.0f) fail(path + ": air.pull can't be below 0");
    if (particles.spacing <= 0.0f) fail(path + ": particles.spacing has to be above 0");
    if (particles.layerSpacing <= 0.0f) fail(path + ": particles.layerSpacing has to be above 0");

    return simulation;
}
