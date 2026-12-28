#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include "engine/engine.h"
#include "engine/simulation.h"

int main(int argc, char** argv) {

    std::string file = argc > 1 ? argv[1] : ROOT_DIR "simulations/sls.aero_sim";

    try {
        Simulation simulation = loadSimulation(file);
        Engine engine;
        engine.load(simulation);
        engine.run();
    }
    catch (const std::exception& error) {
        std::cout << error.what() << std::endl;
        return EXIT_FAILURE;
    }
    return 0;
}
