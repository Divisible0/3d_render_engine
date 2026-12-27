#include <memory>
#include "engine/engine.h"
#include "objects/sls.h"

int main() {
    Engine engine;
    engine.addObject(std::make_unique<SLS>());
    engine.run();
    return 0;
}
