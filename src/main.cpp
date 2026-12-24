#include <memory>
#include "engine/engine.h"
#include "objects/sls.h"

int main() {
    Engine engine;
    engine.objects.push_back(std::make_unique<SLS>());
    engine.run();
    return 0;
}
