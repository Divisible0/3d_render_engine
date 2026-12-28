/* --- This was made by Claude --- */

#include "engine/simulation.h"
#include "engine/config.h"
#include <filesystem>
#include <map>
#include <stdexcept>
#include <variant>

struct Setting {
    std::variant<std::string*, float*, glm::vec3*> variable;
    bool required = false;
    std::string place = ""; // where it was set, empty if it wasn't
};

// Fills the variable of a setting, throws if it needs another kind of value
static void assign(const ConfigSetting& read, Setting& setting) {
    std::visit([&](auto* variable) {
        auto value = std::get_if<std::decay_t<decltype(*variable)>>(&read.value);
        if (value) {
            *variable = *value;
            return;
        }
        const char* kinds[] = {"\"text\"", "a number", "(x, y, z)"}; // same order as in the variant
        throw std::runtime_error(read.place + read.name + " has to be " + kinds[setting.variable.index()]);
    }, setting.variable);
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

        {"particles.spacing", {&particles.spacing, true}},
        {"particles.layerSpacing", {&particles.layerSpacing, true}},
        {"particles.margin", {&particles.margin, true}},
    };

    for (const ConfigSetting& read : readConfig(path)) {
        auto setting = settings.find(read.name);
        if (setting == settings.end()) throw std::runtime_error(read.place + "unknown setting " + read.name);
        if (!setting->second.place.empty()) throw std::runtime_error(read.place + read.name + " is set twice");
        assign(read, setting->second);
        setting->second.place = read.place;
    }

    for (const auto& [name, setting] : settings) {
        if (setting.required && setting.place.empty()) throw std::runtime_error(path + ": " + name + " is missing");
    }

    // Values the simulation can't work with
    auto check = [&](bool valid, const std::string& name, const std::string& rule) {
        if (!valid) throw std::runtime_error(settings.at(name).place + name + " " + rule);
    };
    check(!model.file.empty(), "model.file", "can't be empty");
    check(model.scale > 0.0f, "model.scale", "has to be above 0");
    check(air.pull >= 0.0f, "air.pull", "can't be below 0");
    check(particles.spacing > 0.0f, "particles.spacing", "has to be above 0");
    check(particles.layerSpacing > 0.0f, "particles.layerSpacing", "has to be above 0");
    check(particles.margin >= 0.0f, "particles.margin", "can't be below 0");

    // The model is searched from the folder of the simulation file, a full path stays as it is
    model.file = (std::filesystem::path(path).parent_path() / model.file).lexically_normal().string();

    return simulation;
}
