#include "engine/engine.h"
#include "engine/simulation.h"

int main(int argc, char** argv) {
    Engine engine(loadSimulation(argc > 1 ? argv[1] : ROOT_DIR "simulations/sls.txt"));
    engine.run();
    return 0;
}
